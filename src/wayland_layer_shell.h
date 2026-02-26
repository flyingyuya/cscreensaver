/**
 * @file wayland_layer_shell.h
 * @brief Header files for wayland_layer_shell.c
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-10
 * 
 */

#ifndef WAYLAND_LAYER_SHELL_H
#define WAYLAND_LAYER_SHELL_H

#include <stdbool.h>
#include <SDL3/SDL.h>

/**
 * @brief 初始化 layer-shell 并创建 layer surface
 * @param window SDL 窗口
 * @return true 成功，false 失败
 */
bool wayland_layer_shell_init(SDL_Window* window);

/**
 * @brief 配置 layer surface 属性
 * @param exclusive_zone 独占区域大小（-1 = 全屏）
 * @param layer 层级（0=background, 1=bottom, 2=top, 3=overlay）
 */
void wayland_layer_shell_configure(int exclusive_zone, int layer);

/**
 * @brief 清理 layer-shell 资源
 */
void wayland_layer_shell_cleanup(void);

/**
 * @brief 检查 layer-shell 是否可用
 */
bool wayland_layer_shell_is_available(void);

#endif /* WAYLAND_LAYER_SHELL_H */
