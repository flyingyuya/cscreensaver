/**
 * @file module_manager.c
 * @brief module manager implementation - registration, finding and switching of modules
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-03
 * 
 */

#include "module_manager.h"
#include <stdio.h>
#include <string.h>

/* 模块注册表项 */
typedef struct {
    const char* name;
    VisualModule* module;
} ModuleEntry;

/* 模块管理器的全局状态 */
typedef struct {
    ModuleEntry entries[10];   // 最多支持 10 个模块
    int count;                 // 当前注册的模块数
    int current_index;         // 当前激活的模块索引
} ModuleManagerState;

/* 全局模块管理器实例 */
static ModuleManagerState g_manager = {0};

void module_manager_init(void) {
    g_manager.count = 0;
    g_manager.current_index = 0;
    printf("[INFO] Module manager initialized\n");
}

bool module_manager_register(const char* name, VisualModule* module) {
    if (!name || !module) {
        fprintf(stderr, "[ERROR] Invalid module registration: name or module is NULL\n");
        return false;
    }

    if (g_manager.count >= 10) {
        fprintf(stderr, "[ERROR] Module capacity exceeded (max 10)\n");
        return false;
    }

    /* 检查是否已注册同名模块 */
    for (int i = 0; i < g_manager.count; i++) {
        if (strcmp(g_manager.entries[i].name, name) == 0) {
            fprintf(stderr, "[ERROR] Module already registered: %s\n", name);
            return false;
        }
    }

    /* 注册新模块 */
    g_manager.entries[g_manager.count].name = name;
    g_manager.entries[g_manager.count].module = module;
    g_manager.count++;

    printf("[INFO] Module registered: %s (index %d)\n", name, g_manager.count - 1);
    return true;
}

VisualModule* module_manager_get(const char* name) {
    if (!name) {
        fprintf(stderr, "[ERROR] Module name is NULL\n");
        return NULL;
    }

    /* 线性查找 */
    for (int i = 0; i < g_manager.count; i++) {
        if (strcmp(g_manager.entries[i].name, name) == 0) {
            g_manager.current_index = i;
            return g_manager.entries[i].module;
        }
    }

    fprintf(stderr, "[WARN] Module not found: %s\n", name);
    return NULL;
}

VisualModule* module_manager_next(void) {
    if (g_manager.count == 0) {
        fprintf(stderr, "[ERROR] No modules registered\n");
        return NULL;
    }

    /* 循环切换到下一个模块 */
    g_manager.current_index = (g_manager.current_index + 1) % g_manager.count;
    
    const char* current_name = g_manager.entries[g_manager.current_index].name;
    printf("[INFO] Switched to module: %s (index %d/%d)\n", 
           current_name, g_manager.current_index + 1, g_manager.count);

    return g_manager.entries[g_manager.current_index].module;
}

void module_manager_list(void) {
    printf("\n========== Registered Modules ==========\n");
    for (int i = 0; i < g_manager.count; i++) {
        const char* marker = (i == g_manager.current_index) ? " <-- Current" : "";
        printf("[%d] %s%s\n", i, g_manager.entries[i].name, marker);
    }
    printf("========================================\n\n");
}

const char* module_manager_current_name(void) {
    if (g_manager.current_index >= 0 && g_manager.current_index < g_manager.count) {
        return g_manager.entries[g_manager.current_index].name;
    }
    return "Unknown";
}

void module_manager_cleanup(void) {
    g_manager.count = 0;
    g_manager.current_index = 0;
    printf("[INFO] Module manager cleaned up\n");
}
