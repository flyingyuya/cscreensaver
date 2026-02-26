/**
 * @file renderer.c
 * @brief advanced rendering effects implementation
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-03
 * 
 */

#include "renderer.h"
#include <stdio.h>
#include <math.h>

RenderEffectConfig renderer_create_default_config(void) {
    RenderEffectConfig cfg = {
        .enable_motion_blur = true,
        .blur_alpha = 30,          /* 拖影强度：30 (范围 1-255) */
        .enable_bloom = true
    };
    return cfg;
}

void renderer_clear(SDL_Renderer* renderer, const RenderEffectConfig* config, int width, int height) {
    if (!config->enable_motion_blur) {
        /* 标准清屏：完全黑色 */
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
    } else {
        /* 动态模糊清屏：半透明黑色矩形 */
        SDL_FRect blur_rect = {0, 0, (float)width, (float)height};
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, (Uint8)config->blur_alpha);
        SDL_RenderFillRect(renderer, &blur_rect);
    }
}

void renderer_draw_bloom_line(SDL_Renderer* renderer, const RenderEffectConfig* config,
                              float x1, float y1, float x2, float y2, Uint8 r, Uint8 g, Uint8 b) {
    if (!config->enable_bloom) {
        /* 禁用发光：直接绘制 */
        SDL_SetRenderDrawColor(renderer, r, g, b, 255);
        SDL_RenderLine(renderer, x1, y1, x2, y2);
    } else {
        /* 启用发光：绘制多层 */
        
        /* 第 1 层：较淡的外层（背光） */
        Uint8 r_dim = (Uint8)(r * 0.5);
        Uint8 g_dim = (Uint8)(g * 0.5);
        Uint8 b_dim = (Uint8)(b * 0.5);
        SDL_SetRenderDrawColor(renderer, r_dim, g_dim, b_dim, 80);
        SDL_RenderLine(renderer, x1, y1, x2, y2);
        
        /* 第 2 层：主线（亮色） */
        SDL_SetRenderDrawColor(renderer, r, g, b, 255);
        SDL_RenderLine(renderer, x1, y1, x2, y2);
        
        /* 第 3 层：高光（更亮） */
        Uint8 r_bright = (Uint8)((255 - r) > 100 ? r + 30 : 255);
        Uint8 g_bright = (Uint8)((255 - g) > 100 ? g + 30 : 255);
        Uint8 b_bright = (Uint8)((255 - b) > 100 ? b + 30 : 255);
        SDL_SetRenderDrawColor(renderer, r_bright, g_bright, b_bright, 150);
        SDL_RenderLine(renderer, x1, y1, x2, y2);
    }
}

void renderer_draw_bloom_point(SDL_Renderer* renderer, const RenderEffectConfig* config,
                               float x, float y, Uint8 r, Uint8 g, Uint8 b) {
    if (!config->enable_bloom) {
        /* 禁用发光：直接绘制点 */
        SDL_SetRenderDrawColor(renderer, r, g, b, 255);
        SDL_RenderPoint(renderer, x, y);
    } else {
        /* 启用发光：绘制多个点，形成晕圈 */
        
        /* 外圈（较淡） */
        Uint8 r_dim = (Uint8)(r * 0.6);
        Uint8 g_dim = (Uint8)(g * 0.6);
        Uint8 b_dim = (Uint8)(b * 0.6);
        SDL_SetRenderDrawColor(renderer, r_dim, g_dim, b_dim, 100);
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx == 0 && dy == 0) continue;
                SDL_RenderPoint(renderer, x + dx, y + dy);
            }
        }
        
        /* 中圈 */
        SDL_SetRenderDrawColor(renderer, r, g, b, 200);
        SDL_RenderPoint(renderer, x, y);
        SDL_RenderPoint(renderer, x + 1, y);
        SDL_RenderPoint(renderer, x - 1, y);
        SDL_RenderPoint(renderer, x, y + 1);
        SDL_RenderPoint(renderer, x, y - 1);
        
        /* 中心（最亮） */
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderPoint(renderer, x, y);
    }
}
