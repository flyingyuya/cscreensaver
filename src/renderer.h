/**
 * @file renderer.h
 * @brief Header files for renderer.c
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-03
 * 
 */

#ifndef RENDERER_H
#define RENDERER_H

#include <SDL3/SDL.h>
#include <stdbool.h>
#include "config.h"

/**
 * @brief 创建默认的渲染效果配置
 * 
 * @return RenderEffectConfig 默认配置
 */
RenderEffectConfig renderer_create_default_config(void);

/**
 * @brief 清屏（支持动态模糊）
 * 
 * 工作原理：
 * - 如果 enable_motion_blur = true：
 *   使用半透明黑色矩形覆盖屏幕，产生拖影效果
 * - 否则：
 *   使用标准清屏（完全黑色）
 * 
 * @param renderer SDL 渲染器
 * @param config 渲染效果配置
 * @param width 屏幕宽度
 * @param height 屏幕高度
 */
void renderer_clear(SDL_Renderer* renderer, const RenderEffectConfig* config, int width, int height);

/**
 * @brief 绘制带发光效果的直线
 * 
 * 工作原理：
 * - 如果 enable_bloom = true：
 *   绘制两条线：亮色主线 + 暗色副线，产生发光感
 * - 否则：
 *   正常绘制
 * 
 * @param renderer SDL 渲染器
 * @param config 渲染效果配置
 * @param x1 起点 X 坐标
 * @param y1 起点 Y 坐标
 * @param x2 终点 X 坐标
 * @param y2 终点 Y 坐标
 * @param r 红色分量 (0-255)
 * @param g 绿色分量 (0-255)
 * @param b 蓝色分量 (0-255)
 */
void renderer_draw_bloom_line(SDL_Renderer* renderer, const RenderEffectConfig* config,
                              float x1, float y1, float x2, float y2, Uint8 r, Uint8 g, Uint8 b);

/**
 * @brief 绘制带发光效果的点
 * 
 * @param renderer SDL 渲染器
 * @param config 渲染效果配置
 * @param x X 坐标
 * @param y Y 坐标
 * @param r 红色分量 (0-255)
 * @param g 绿色分量 (0-255)
 * @param b 蓝色分量 (0-255)
 */
void renderer_draw_bloom_point(SDL_Renderer* renderer, const RenderEffectConfig* config,
                               float x, float y, Uint8 r, Uint8 g, Uint8 b);

#endif // RENDERER_H
