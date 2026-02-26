/**
 * @file modules/meteor.h
 * @brief Header files for meteor.c
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-02
 * 
 */

#ifndef METEOR_H
#define METEOR_H

#include "../core.h"

/**
 * @brief 星星结构体
 */
typedef struct {
    float x, y;           // 位置坐标
    int brightness;       // 亮度 (0-255)
} Star;

/**
 * @brief 流星结构体
 */
typedef struct {
    float x, y;           // 位置坐标
    float speed;          // 移动速度
    int length;           // 流星尾巴长度
} Meteor;

/**
 * @brief 获取流星模块的 VisualModule 接口实现
 * @return VisualModule* 指向模块接口的指针
 * 
 * 示例：
 *   VisualModule* module = meteor_get_module();
 *   MeteorModuleConfig cfg = {12, 100, 1.0f};
 *   module->init(&cfg);
 *   module->render(renderer);
 */
VisualModule* meteor_get_module(void);

#endif // METEOR_H
