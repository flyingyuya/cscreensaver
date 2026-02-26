/**
 * @file niri_integration.h
 * @brief Header files for niri_integration.c
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-04
 * 
 */

#ifndef NIRI_INTEGRATION_H
#define NIRI_INTEGRATION_H

#include <stdbool.h>

/**
 * @brief 检测是否运行在 Niri 窗口管理器下
 * 
 * 通过 XDG_CURRENT_DESKTOP 和其他环境变量进行检测
 * 
 * @return true 运行在 Niri 下
 * @return false 运行在其他环境
 */
bool niri_is_available(void);

/**
 * @brief 获取 Niri 版本信息
 * 
 * @return const char* Niri 版本字符串，或 NULL 如果不可用
 */
const char* niri_get_version(void);

/**
 * @brief 为 Niri 初始化屏保
 * 
 * 配置：
 * - 禁用工作区导航快捷键
 * - 设置全屏覆盖层
 * - 禁用屏幕截图和录制
 * 
 * @return true 初始化成功
 * @return false 初始化失败
 */
bool niri_setup_screensaver(void);

/**
 * @brief 清理 Niri 相关资源
 */
void niri_cleanup(void);

#endif // NIRI_INTEGRATION_H
