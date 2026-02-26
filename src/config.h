/**
 * @file config.h
 * @brief Header file config.c - provides definitions of all configuration structures 
 * and declarations of configuration loading functions
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-02
 * 
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

/**
 * @brief 窗口配置
 */
typedef struct {
    int width;              // 窗口宽度
    int height;             // 窗口高度
    bool fullscreen;        // 是否全屏
    char title[256];        // 窗口标题（设置为数组，避免野指针）
} WindowConfig;

/**
 * @brief 视觉效果配置
 */
typedef struct {
    char active_module[64];  // 激活的模块名称（设置为数组，避免野指针）
} VisualConfig;

/**
 * @brief 流星雨模块配置
 */
typedef struct {
    int meteor_count;       // 流星数量
    int star_count;         // 星星数量
    float speed_factor;     // 速度因子
} MeteorConfig;

/**
 * @brief 黑客帝国雨模块配置
 */
typedef struct {
    int line_count;             // 雨线数量
    float fall_speed;           // 下落速度
    float spawn_probability;    // 生成概率 (0.0-1.0)
} MatrixRainConfig;

/**
 * @brief 渲染效果配置
 */
typedef struct {
    bool enable_motion_blur;   // 启用动态模糊
    int blur_alpha;            // 模糊强度 (1-255)
    bool enable_bloom;         // 启用发光效果
} RenderEffectConfig;

/**
 * @brief 总配置结构体
 * 
 * 这个结构体包含了应用程序所有的可配置参数。
 * 每个子结构体对应 config.toml 中的一个 section。
 */
typedef struct {
    WindowConfig window;           // 窗口配置
    VisualConfig visual;           // 视觉效果配置
    MeteorConfig meteor_shower;    // 流星雨模块配置
    MatrixRainConfig matrix_rain;  // 黑客帝国雨模块配置
    RenderEffectConfig effects;    // 渲染效果配置
} AppConfig;

/**
 * @brief 从文件加载配置
 * 
 * @param filepath 配置文件路径（例如 "config.toml"）
 * @param config 输出参数：加载的配置数据
 * @return true 加载成功
 * @return false 加载失败
 */
bool config_load(const char* filepath, AppConfig* config);

/**
 * @brief 打印配置信息（调试用）
 * 
 * @param config 要打印的配置
 */
void config_print(const AppConfig* config);

/**
 * @brief 释放配置资源（如果有动态分配）
 * 
 * @param config 要清理的配置
 */
void config_cleanup(AppConfig* config);

#endif // CONFIG_H
