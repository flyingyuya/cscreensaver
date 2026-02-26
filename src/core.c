/**
 * @file core.c
 * @brief core layer: 
 * - window management
 * - event loop
 * - life-cycle management
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-03
 */

#include "core.h"
#include "renderer.h"
#include "module_manager.h"
#include "modules/matrix_rain.h"
#include "wayland_integration.h"
#include "wayland_layer_shell.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>


SDL_Window* core_init_window(const WindowConfig* config) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("[ERROR] SDL initialization failed: %s", SDL_GetError());
        return NULL;
    }

    /* 检查是否在 Wayland 环境 */
    bool is_wayland = wayland_is_available();
    
    SDL_Window* window = NULL;
    
    if (is_wayland) {
        SDL_Log("[INFO] Creating Wayland layer-shell window...");
        
        /* 创建窗口属性 */
        SDL_PropertiesID props = SDL_CreateProperties();
        
        /* 基本属性 */
        SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, config->title);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, config->width);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, config->height);
        
        /* Wayland 特殊属性：使用自定义 surface role */
        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_WAYLAND_SURFACE_ROLE_CUSTOM_BOOLEAN, true);
        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_WAYLAND_CREATE_EGL_WINDOW_BOOLEAN, true);
        
        /* 窗口标志：无边框、无装饰、不可调整大小 */
        SDL_WindowFlags flags = SDL_WINDOW_BORDERLESS;
        if (config->fullscreen) {
            flags |= SDL_WINDOW_FULLSCREEN;
        }
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_FLAGS_NUMBER, flags);
        
        /* 创建窗口 */
        window = SDL_CreateWindowWithProperties(props);
        SDL_DestroyProperties(props);
        
        if (window) {
            SDL_Log("[SUCCESS] ✓ Created Wayland custom surface window");
            SDL_Log("[INFO] Note: Full layer-shell requires compositor support");
            
            /* 确保窗口无装饰 */
            SDL_SetWindowBordered(window, false);
            
            /* 初始化 layer-shell 协议 */
            if (wayland_layer_shell_init(window)) {
                SDL_Log("[SUCCESS] ✓ Wayland layer-shell fully initialized");
                SDL_Log("[INFO] Layer-shell controls positioning - skipping SDL window config");
                /* layer-shell 控制窗口位置和大小，不要用 SDL 覆盖 */
            } else {
                SDL_Log("[WARN] Layer-shell initialization failed, using fallback mode");
                
                /* Fallback：使用 SDL 窗口管理 */
                SDL_SetWindowPosition(window, 0, 0);
                SDL_SetWindowMouseGrab(window, true);
                SDL_SetWindowKeyboardGrab(window, true);
                
                if (config->fullscreen) {
                    SDL_SetWindowFullscreen(window, true);
                }
            }
        }
    } else {
        /* 非 Wayland 环境：使用标准窗口创建 */
        SDL_WindowFlags flags = 0;
        if (config->fullscreen) {
            flags |= SDL_WINDOW_FULLSCREEN;
        }
        
        window = SDL_CreateWindow(
            config->title,
            config->width,
            config->height,
            flags
        );
    }

    if (!window) {
        SDL_Log("[ERROR] Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return NULL;
    }

    SDL_Log("[INFO] Window created: %dx%d (Fullscreen: %s)", 
            config->width, config->height, 
            config->fullscreen ? "yes" : "no");

    return window;
}

SDL_Renderer* core_init_renderer(SDL_Window* window) {
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    
    if (!renderer) {
        SDL_Log("[ERROR] Renderer creation failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return NULL;
    }

    SDL_Log("[INFO] Renderer created");
    return renderer;
}

void core_run_mainloop(SDL_Window* window, SDL_Renderer* renderer, VisualModule** module_ptr, const AppConfig* app_config, const void* effects) {
    if (!module_ptr || !*module_ptr) {
        SDL_Log("[ERROR] Invalid module pointer");
        return;
    }

    bool running = true;
    SDL_Event event;
    Uint32 last_time = SDL_GetTicks();
    VisualModule* module = *module_ptr;
    const RenderEffectConfig* effect_config = (const RenderEffectConfig*)effects;
    
    int window_width, window_height;
    SDL_GetWindowSize(window, &window_width, &window_height);
    
    /* 鼠标交互状态 */
    bool mouse_pressed = false;
    float mouse_press_x = 0, mouse_press_y = 0;
    float view_offset_y = 0;  /* 视图向上偏移的像素数 */
    float drag_distance = 0;   /* 总拖动距离 */
    
    SDL_Log("[INFO] Entering main loop (module: %s)\n", module->name);

    while (running) {
        /* 事件处理循环 */
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;
                    
                case SDL_EVENT_KEY_DOWN:
                    /* ESC 退出 */
                    if (event.key.key == SDLK_ESCAPE) {
                        running = false;
                    }
                    /* Tab 键切换模块 */
                    else if (event.key.key == SDLK_TAB) {
                        if (app_config) {
                            /* 清理当前模块 */
                            if (module->cleanup) {
                                module->cleanup();
                            }
                            
                            /* 获取下一个模块 */
                            VisualModule* next_module = module_manager_next();
                            if (next_module && next_module != module) {
                                module = next_module;
                                *module_ptr = module;
                                SDL_Log("[INFO] Switched to module: %s", module->name);
                                
                                /* 初始化新模块 */
                                if (module->init) {
                                    module->init(app_config);
                                }
                            } else {
                                SDL_Log("[WARN] No other module available");
                            }
                        }
                    }
                    /* 任何其他按键：退出屏保 */
                    else {
                        //SDL_Log("[INFO] Other key pressed, exiting screensaver");
                        //running = false;
                    }
                    break;
                    
                /* 鼠标按下 */
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        mouse_pressed = true;
                        mouse_press_x = event.button.x;
                        mouse_press_y = event.button.y;
                        drag_distance = 0;
                        SDL_Log("[DEBUG] Mouse pressed at (%.0f, %.0f)", mouse_press_x, mouse_press_y);
                    }
                    break;
                    
                /* 鼠标移动 */
                case SDL_EVENT_MOUSE_MOTION:
                    if (mouse_pressed) {
                        float dy = mouse_press_y - event.motion.y;  /* 正值 = 向上移动 */
                        drag_distance = dy;
                        
                        /* 计算视图偏移（最大为窗口高度） */
                        view_offset_y = dy;
                        if (view_offset_y > window_height) {
                            view_offset_y = window_height;
                        }
                        
                        // float drag_percent = (drag_distance / window_height) * 100.0f;
                        // if (drag_percent > 10.0f) {  /* 只在拖动超过10%时打印日志 */
                        //     SDL_Log("[DEBUG] Dragging: %.1f%% (%.0f pixels)", drag_percent, drag_distance);
                        // }
                    }
                    break;
                    
                /* 鼠标释放 */
                case SDL_EVENT_MOUSE_BUTTON_UP:
                    if (event.button.button == SDL_BUTTON_LEFT && mouse_pressed) {
                        mouse_pressed = false;
                        
                        /* 计算拖动百分比 */
                        float drag_percent = (drag_distance / window_height) * 100.0f;
                        SDL_Log("[INFO] Mouse released. Drag distance: %.1f%% (%.0f pixels)", 
                                drag_percent, drag_distance);
                        
                        /* 如果拖动超过 50%，退出屏保 */
                        if (drag_percent > 50.0f) {
                            SDL_Log("[INFO] Drag exceeded 50%%, exiting screensaver");
                            running = false;
                        }
                        
                        /* 否则，视图回弹（重置偏移） */
                        view_offset_y = 0;
                    }
                    break;
                    
                default:
                    /* 其他事件交给模块处理 */
                    if (module->handle_event) {
                        module->handle_event(&event);
                    }
                    break;
            }
        }

        /* 计算 delta_time（两帧之间的时间间隔，单位秒） */
        Uint32 current_time = SDL_GetTicks();
        double delta_time = (current_time - last_time) / 1000.0;
        last_time = current_time;

        /* 调用模块的 update 方法 */
        if (module->update) {
            module->update(delta_time);
        }

        /* 清屏 */
        if (effect_config) {
            renderer_clear(renderer, effect_config, window_width, window_height);
        } else {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
        }

        /* 调用模块的 render 方法（绘制） */
        if (module->render) {
            module->render(renderer);
        }
        
        /* 如果鼠标被按下，显示拖动进度指示器 */
        if (mouse_pressed && view_offset_y > 0) {
            /* 绘制上方的黑色遮罩（表示已滑动的区域） */
            float progress = view_offset_y / window_height;
            if (progress > 1.0f) progress = 1.0f;
            
            int mask_height = (int)(window_height * progress);
            SDL_FRect mask_rect = {
                0, 0,
                (float)window_width,
                (float)mask_height
            };
            
            /* 绘制半透明的黑色遮罩，表示拖动进度 */
            Uint8 alpha = (Uint8)(100 * progress);  /* 0-100 的透明度 */
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, alpha);
            SDL_RenderFillRect(renderer, &mask_rect);
            
            /* 绘制进度百分比文本（如果拖动超过10%） */
            if (progress > 0.1f) {
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                /* 在屏幕中央绘制一条白线表示 50% 的位置 */
                if (progress < 0.5f) {
                    SDL_RenderLine(renderer, 0, window_height / 2, window_width, window_height / 2);
                }
            }
        }

        /* 呈现渲染结果到屏幕 */
        SDL_RenderPresent(renderer);

        /* 控制帧率 (~60 FPS) */
        SDL_Delay(16);
    }

    SDL_Log("\n[INFO] Exit main loop");
}

void core_cleanup_renderer(SDL_Renderer* renderer) {
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        SDL_Log("[INFO] Renderer destroyed");
    }
}

void core_cleanup_window(SDL_Window* window) {
    if (window) {
        SDL_DestroyWindow(window);
        SDL_Log("[INFO] Window destroyed");
    }
}

void core_cleanup_sdl(void) {
    SDL_Quit();
    SDL_Log("[INFO] SDL has been cleanup");
}
