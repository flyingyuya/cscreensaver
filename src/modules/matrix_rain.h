/**
 * @file modules/matrix_rain.h
 * @brief Header files for matrix_rain.c
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-02
 * 
 * 绿色字符竖直下落效果，模拟黑客帝国中的数字雨
 */

#ifndef MATRIX_RAIN_H
#define MATRIX_RAIN_H

#include "../core.h"


/* 如果有 SDL_ttf 就使用真实字体 */
#ifdef USE_SDL_TTF
#include <SDL3_ttf/SDL_ttf.h>
#endif

/**
 * @brief 单个网格单元格
 */
typedef struct {
    char ch;           // 字符
    bool is_head;      // 是否是列的头部字符
} MatrixCell;

/**
 * @brief 列的状态
 */
typedef struct {
    int length;        // 当前列的字符数
    int max_length;    // 列的最大长度
    int spaces;        // 到下一次开始的空格等待数
    int update_freq;   // 更新频率（1-3，值越大更新越慢）
} ColumnState;

/**
 * @brief 获取黑客帝国雨模块的 VisualModule 接口实现
 * @return VisualModule* 模块指针
 */
VisualModule* matrix_rain_get_module(void);

#endif // MATRIX_RAIN_H
