/**
 * @file module_manager.h
 * @brief Header file for module_manager.c
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-03
 * 
 */

#ifndef MODULE_MANAGER_H
#define MODULE_MANAGER_H

#include "core.h"

/**
 * @brief 初始化模块管理器
 * 
 * 必须在使用其他函数前调用此函数
 */
void module_manager_init(void);

/**
 * @brief 注册一个模块
 * 
 * @param name 模块名称（例如 "meteor_shower"）
 * @param module 模块指针（由 xxx_get_module() 返回）
 * @return true 注册成功，false 注册失败（超过最大模块数）
 */
bool module_manager_register(const char* name, VisualModule* module);

/**
 * @brief 按名称获取模块
 * 
 * @param name 模块名称
 * @return VisualModule* 模块指针，未找到返回 NULL
 */
VisualModule* module_manager_get(const char* name);

/**
 * @brief 获取下一个模块
 * 
 * @return VisualModule* 下一个模块指针
 */
VisualModule* module_manager_next(void);

/**
 * @brief 列出所有注册的模块
 * 
 * 用于调试和帮助信息
 */
void module_manager_list(void);

/**
 * @brief 获取当前模块的名称
 * 
 * @return const char* 当前活跃的模块名称
 */
const char* module_manager_current_name(void);

/**
 * @brief 清理模块管理器资源
 */
void module_manager_cleanup(void);

#endif // MODULE_MANAGER_H
