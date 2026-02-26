/**
 * @file main.c
 * @brief main program
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-01
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <SDL3/SDL.h>
#include "core.h"
#include "config.h"
#include "module_manager.h"
#include "modules/meteor.h"
#include "modules/matrix_rain.h"
#include "wayland_integration.h"
#include "niri_integration.h"

/**
 * @brief 查找配置文件
 * 
 * @param cmd_path 命令行指定的路径（可为 NULL）
 * @return 找到的配置文件路径，失败返回 NULL
 */
static const char* find_config_file(const char* cmd_path) {
    static char path_buffer[512];
    const char* home = getenv("HOME");
    const char* xdg_config = getenv("XDG_CONFIG_HOME");
    
    /* 优先使用命令行指定的路径 */
    if (cmd_path) {
        FILE* f = fopen(cmd_path, "r");
        if (f) {
            fclose(f);
            printf("[INFO] Using config from command line: %s\n", cmd_path);
            return cmd_path;
        } else {
            printf("[WARN] Config file not found: %s\n", cmd_path);
            printf("[INFO] Trying default search paths...\n");
        }
    }
    
    /* 尝试 $HOME/.config/cscreensaver/config.toml */
    if (home) {
        snprintf(path_buffer, sizeof(path_buffer), "%s/.config/cscreensaver/config.toml", home);
        FILE* f = fopen(path_buffer, "r");
        if (f) {
            fclose(f);
            printf("[INFO] Found config: %s\n", path_buffer);
            return path_buffer;
        }
    }
    
    /* 尝试 $XDG_CONFIG_HOME/cscreensaver/config.toml */
    if (xdg_config) {
        snprintf(path_buffer, sizeof(path_buffer), "%s/cscreensaver/config.toml", xdg_config);
        FILE* f = fopen(path_buffer, "r");
        if (f) {
            fclose(f);
            printf("[INFO] Found config: %s\n", path_buffer);
            return path_buffer;
        }
    }
    
    /* 尝试当前目录 ./config.toml */
    const char* local_path = "config.toml";
    FILE* f = fopen(local_path, "r");
    if (f) {
        fclose(f);
        printf("[INFO] Found config in current directory: %s\n", local_path);
        return local_path;
    }
    
    /* 未找到任何配置文件 */
    printf("[ERROR] No config file found in search paths:\n");
    if (cmd_path) {
        printf("  - %s (command line)\n", cmd_path);
    }
    if (home) {
        printf("  - %s/.config/cscreensaver/config.toml\n", home);
    }
    if (xdg_config) {
        printf("  - %s/cscreensaver/config.toml\n", xdg_config);
    }
    printf("  - ./config.toml\n");
    
    return NULL;
}

/**
 * @brief 解析命令行参数
 * 
 * 
 * @param argc 参数个数
 * @param argv 参数数组
 * @param window_config 输出参数：窗口配置的指针
 */
static void parse_args(int argc, char* argv[], WindowConfig* window_config) {

    /* 遍历参数 */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--fullscreen") == 0) {
            window_config->fullscreen = true;
            printf("[INFO] Command line: force fullscreen mode\n");
        }
        else if (strcmp(argv[i], "--windowed") == 0) {
            window_config->fullscreen = false;
            printf("[INFO] Command line: force windowed mode\n");
        }
        else if (strcmp(argv[i], "--config") == 0) {
            // 跳过 --config 参数及其值（提前处理）
            if (i + 1 < argc) {
                i++;
            }
        }
        else {
            printf("[WARN] Unknown argument: %s\n", argv[i]);
        }
    }
}

/**
 * @brief 主函数
 * 
 */
int main(int argc, char* argv[]) {
    printf("========================================\n");
    printf("  cscreensaver v1.0\n");
    printf("========================================\n\n");

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Usage: %s [options]\n", argv[0]);
            printf("Options:\n");
            printf("  --fullscreen       Fullscreen mode\n");
            printf("  --windowed         Windowed mode\n");
            printf("  --config FILE      Specify config file path\n");
            printf("  -h, --help         Show this help message\n");
            printf("\n");
            printf("Config file search order (if not specified with --config):\n");
            printf("  1. $HOME/.config/cscreensaver/config.toml\n");
            printf("  2. $XDG_CONFIG_HOME/cscreensaver/config.toml\n");
            printf("  3. ./config.toml (current directory, for testing)\n");
            return 0;
        }
    }

    /* 设置随机种子 */
    srand((unsigned int)time(NULL));
    
    WindowConfig window_config = {0};
    const char* cmd_config_path = NULL;

    // 首先提取命令行指定的配置文件路径
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--config") == 0 && i + 1 < argc) {
            cmd_config_path = argv[++i];
            break;
        }
    }
    
    /* 查找配置文件（按优先级搜索） */
    const char* config_path = find_config_file(cmd_config_path);
    if (!config_path) {
        fprintf(stderr, "[ERROR] No valid config file found\n");
        fprintf(stderr, "[HINT] Create config file at: ~/.config/cscreensaver/config.toml\n");
        fprintf(stderr, "[HINT] Or specify path with: --config /path/to/config.toml\n");
        return -1;
    }
    printf("\n");

    /* 加载配置文件 */
    AppConfig app_config;
    if (!config_load(config_path, &app_config)) {
        fprintf(stderr, "[ERROR] Failed to load config from: %s\n", config_path);
        return -1;
    }
    printf("\n");

    /* 解析命令行参数（窗口配置可被命令行参数覆盖） */
    window_config = app_config.window;
    parse_args(argc, argv, &window_config);
    printf("\n");

    /* 打印最终配置信息 */
    config_print(&app_config);

    /* 检测并初始化 Wayland 支持 */
    printf("\n");
    if (wayland_is_available()) {
        printf("[INFO] Wayland environment detected: %s\n", wayland_get_display());
        if (wayland_setup_layer_shell()) {
            printf("[INFO] Layer-shell integration enabled\n");
        }
        wayland_disable_screenshot();
        
        /* 检测并初始化 Niri 特定支持 */
        printf("\n");
        if (niri_is_available()) {
            printf("[INFO] Niri window manager detected\n");
            niri_setup_screensaver();
        } else {
            printf("[INFO] Other Wayland compositor detected\n");
        }
    } else {
        printf("[INFO] Running on non-Wayland display (X11 or other)\n");
    }
    printf("\n");

    /* 初始化模块管理器 */
    module_manager_init();
    module_manager_register("meteor_shower", meteor_get_module());
    module_manager_register("matrix_rain", matrix_rain_get_module());
    module_manager_list();

    /* 初始化 SDL 和窗口 */
    SDL_Window* window = core_init_window(&window_config);
    if (!window) {
        fprintf(stderr, "[ERROR] Failed to initialize window\n");
        config_cleanup(&app_config);
        module_manager_cleanup();
        return -1;
    }

    /* 初始化渲染器 */
    SDL_Renderer* renderer = core_init_renderer(window);
    if (!renderer) {
        fprintf(stderr, "[ERROR] Failed to initialize renderer\n");
        core_cleanup_window(window);
        config_cleanup(&app_config);
        module_manager_cleanup();
        return -1;
    }

    /* 从模块管理器获取指定模块 */
    VisualModule* module = module_manager_get(app_config.visual.active_module);
    if (!module) {
        fprintf(stderr, "[ERROR] Failed to get module: %s\n", app_config.visual.active_module);
        core_cleanup_renderer(renderer);
        core_cleanup_window(window);
        config_cleanup(&app_config);
        module_manager_cleanup();
        return -1;
    }
    printf("[INFO] Loaded module: %s\n\n", module->name);

    /* 初始化模块 */
    if (module->init) {
        module->init(&app_config);
    }

    /* 运行 main loop */
    core_run_mainloop(window, renderer, &module, &app_config, &app_config.effects);

    /* 清理资源 */
    if (module->cleanup) {
        module->cleanup();
    }
    core_cleanup_renderer(renderer);
    core_cleanup_window(window);
    core_cleanup_sdl();
    config_cleanup(&app_config);
    module_manager_cleanup();
    wayland_cleanup();
    niri_cleanup();

    printf("\n========================================\n");
    printf("  Program exited normally\n");
    printf("========================================\n");

    return 0;
}
