/**
 * @file modules/meteor.c
 * @brief Meteor shower visual module
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-02
 * 
 */

#include "meteor.h"
#include "../config.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

/* 模块参数（默认值，会被配置覆盖） */
#define DEFAULT_STAR_NUM 100
#define DEFAULT_METEOR_NUM 12
#define WINDOW_WIDTH 2560
#define WINDOW_HEIGHT 1440
#define STAR_SIZE 5
#define METEOR_THICKNESS 3

/* 模块的全局状态（静态变量，模块内私有） */
static Star stars[200];     // 最多 200 颗星星
static Meteor meteors[50];  // 最多 50 个流星
static int window_width = WINDOW_WIDTH;
static int window_height = WINDOW_HEIGHT;
static int star_count = DEFAULT_STAR_NUM;
static int meteor_count = DEFAULT_METEOR_NUM;
static float speed_factor = 1.0f;

/**
 * @brief 初始化函数
 * 
 * @param config 配置数据
 */
static void meteor_init(const AppConfig* app_cfg) {
    if (app_cfg) {
        window_height = app_cfg->window.height;
        window_width = app_cfg->window.width;
        meteor_count = app_cfg->meteor_shower.meteor_count;
        star_count = app_cfg->meteor_shower.star_count;
        speed_factor = app_cfg->meteor_shower.speed_factor;
        
        printf("[INFO] Meteor module configuration: meteors=%d, stars=%d, speed=%.2f\n", 
               meteor_count, star_count, speed_factor);
    } else {
        printf("[WARN] Meteor module not provided configuration, using defaults\n");
    }

    /* 初始化星星 */
    for (int i = 0; i < star_count; i++) {
        stars[i].x = (float)(rand() % window_width);
        stars[i].y = (float)(rand() % window_height);
        stars[i].brightness = rand() % 155 + 100; // 100-255 之间
    }

    /* 初始化流星 */
    for (int i = 0; i < meteor_count; i++) {
        meteors[i].x = (float)(rand() % window_width);
        meteors[i].y = (float)(rand() % window_height - window_height);
        meteors[i].speed = (float)(rand() % 5 + 5) * speed_factor; // 应用速度因子
        meteors[i].length = rand() % 60 + 30; // 30-90 之间
    }

    SDL_Log("[INFO] Meteor module initialized (stars: %d, meteors: %d)", star_count, meteor_count);
}

/**
 * @brief 更新函数
 * 
 * @param delta_time 自上一帧以来的时间（秒）
 */
static void meteor_update(double delta_time) {
    (void)delta_time; // 暂不使用

    for (int i = 0; i < meteor_count; i++) {
        /* 更新流星位置 */
        meteors[i].x += meteors[i].speed;
        meteors[i].y += meteors[i].speed;

        /* 流星超出屏幕后，重置位置 */
        if (meteors[i].x > window_width || meteors[i].y > window_height) {
            meteors[i].x = (float)(rand() % window_width);
            meteors[i].y = -50.0f;
        }
    }
}

/**
 * @brief 渲染函数
 * 
 * @param renderer SDL 渲染器，用于绘制
 */
static void meteor_render(SDL_Renderer* renderer) {
    /* 绘制星星 */
    for (int i = 0; i < star_count; i++) {
        SDL_SetRenderDrawColor(
            renderer,
            stars[i].brightness,
            stars[i].brightness,
            stars[i].brightness,
            255
        );
        SDL_FRect star_rect = {
            stars[i].x - (STAR_SIZE / 2.0f),
            stars[i].y - (STAR_SIZE / 2.0f),
            (float)STAR_SIZE,
            (float)STAR_SIZE
        };
        SDL_RenderFillRect(renderer, &star_rect);
    }

    /* 绘制流星 */
    for (int i = 0; i < meteor_count; i++) {
        SDL_SetRenderDrawColor(renderer, 200, 200, 255, 255);  /* 淡蓝色 */
        int half = METEOR_THICKNESS / 2;
        for (int t = -half; t <= half; t++) {
            float offset_x = (float)t;
            float offset_y = (float)-t;
            SDL_RenderLine(
                renderer,
                meteors[i].x + offset_x,
                meteors[i].y + offset_y,
                meteors[i].x - meteors[i].length + offset_x,
                meteors[i].y - meteors[i].length + offset_y
            );
        }
    }
}

/**
 * @brief 清理函数
 * 
 */
static void meteor_cleanup(void) {
    /* 当前没有需要清理的资源 */
    SDL_Log("[INFO] Meteor module cleaned");
}

/**
 * @brief 事件处理函数
 * 
 * @param event SDL 事件指针
 */
static void meteor_handle_event(SDL_Event* event) {
    if (!event) return;

    switch (event->type) {
        case SDL_EVENT_MOUSE_MOTION:
            /* 可以根据鼠标位置改变流星方向 */
            break;
        case SDL_EVENT_KEY_DOWN:
            /* 可以根据按键改变参数 */
            break;
        default:
            break;
    }
}

/**
 * @brief 导出 VisualModule 接口
 * 
 */
static VisualModule meteor_module = {
    .name = "Meteor Shower",
    .init = meteor_init,
    .update = meteor_update,
    .render = meteor_render,
    .cleanup = meteor_cleanup,
    .handle_event = meteor_handle_event,
};

VisualModule* meteor_get_module(void) {
    return &meteor_module;
}
