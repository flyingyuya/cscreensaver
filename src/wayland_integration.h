/**
 * @file wayland_integration.h
 * @brief Header files for wayland_integration.c
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-10
 * 
 */

#ifndef WAYLAND_INTEGRATION_H
#define WAYLAND_INTEGRATION_H

#include <stdbool.h>

/**
 * @brief 检测是否运行在 Wayland 环境
 * 
 * @return true 运行在 Wayland 下
 * @return false 运行在 X11 或其他环境
 */
bool wayland_is_available(void);

/**
 * @brief 获取 Wayland 显示名称
 * 
 * @return const char* Wayland 显示名称（例如 "wayland-0"）
 *         或 NULL 如果不在 Wayland 环境
 */
const char* wayland_get_display(void);

/**
 * @brief 初始化 Wayland layer-shell 支持
 * 
 * 这个函数应在创建 SDL 窗口后调用，使用 layer-shell
 * 协议将窗口设置为全屏覆盖层
 * 
 * @return true 初始化成功
 * @return false 初始化失败或不在 Wayland 环境
 */
bool wayland_setup_layer_shell(void);

/**
 * @brief 禁用截屏和录制
 * 
 * 某些 Wayland 合成器支持防截屏协议，此函数尝试启用它
 * 
 * @return true 成功禁用
 * @return false 不支持或失败
 */
bool wayland_disable_screenshot(void);

/**
 * @brief 清理 Wayland 资源
 */
void wayland_cleanup(void);

#endif // WAYLAND_INTEGRATION_H
