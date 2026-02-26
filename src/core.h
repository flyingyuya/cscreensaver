/**
 * @file core.h
 * @brief Core layer header file
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-03
 */

#ifndef CORE_H
#define CORE_H

#include <SDL3/SDL.h>
#include "config.h"

/**
 * @brief 视觉模块接口 - 标准的模块接口定义
 * 
 * 任何视觉效果都必须实现这个接口，以便被核心层加载和管理。
 */
typedef struct {
    const char* name;                           // 模块名称
    void (*init)(const AppConfig* app_cfg);      // 初始化：加载资源、申请内存
    void (*update)(double delta_time);          // 更新：物理计算、状态变化
    void (*render)(SDL_Renderer* renderer);     // 渲染：绘制指令
    void (*cleanup)(void);                      // 清理：释放所有资源
    void (*handle_event)(SDL_Event* event);     // 事件处理：响应输入
} VisualModule;


/**
 * @brief 初始化 SDL 和创建窗口
 * @param config 窗口配置
 * @return SDL_Window* 窗口指针，失败返回 NULL
 */
SDL_Window* core_init_window(const WindowConfig* config);

/**
 * @brief 初始化渲染器
 * @param window SDL 窗口
 * @return SDL_Renderer* 渲染器指针，失败返回 NULL
 */
SDL_Renderer* core_init_renderer(SDL_Window* window);

/**
 * @brief 运行主循环
 * 主循环负责处理事件、更新模块状态、渲染画面，并控制帧率。
 * 
 * @param window SDL 窗口
 * @param renderer SDL 渲染器
 * @param module_ptr 指向模块指针的指针
 * @param app_config 应用程序配置
 * @param effects 渲染效果配置
 */
void core_run_mainloop(SDL_Window* window, SDL_Renderer* renderer, VisualModule** module_ptr, const AppConfig* app_config, const void* effects);

/**
 * @brief 清理渲染器
 * @param renderer 要清理的渲染器
 */
void core_cleanup_renderer(SDL_Renderer* renderer);

/**
 * @brief 清理窗口
 * @param window 要清理的窗口
 */
void core_cleanup_window(SDL_Window* window);

/**
 * @brief 清理 SDL
 */
void core_cleanup_sdl(void);

#endif // CORE_H
