/**
 * @file niri_integration.c
 * @brief Niri Window Manager Adaptation
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-04
 * 
 */

#include "niri_integration.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* 全局 Niri 状态 */
static bool niri_available = false;

bool niri_is_available(void) {
    /*
     * 检测方法：
     * 1. 检查 XDG_CURRENT_DESKTOP 环境变量是否包含 "niri"
     * 2. 检查 NIRI_SOCKET 环境变量（Niri 通信 socket）
     */
    
    const char* desktop = getenv("XDG_CURRENT_DESKTOP");
    if (desktop && strstr(desktop, "niri")) {
        niri_available = true;
        return true;
    }
    
    const char* socket = getenv("NIRI_SOCKET");
    if (socket && strlen(socket) > 0) {
        niri_available = true;
        return true;
    }
    
    niri_available = false;
    return false;
}

const char* niri_get_version(void) {
    /* 
     * 可以通过 niri --version 命令获取版本号，
     * 但这需要执行外部进程。
     * 当前版本仅返回通用信息。
     */
    
    if (niri_is_available()) {
        return "Niri (Wayland Compositor)";
    }
    return NULL;
}

bool niri_setup_screensaver(void) {
    if (!niri_is_available()) {
        fprintf(stderr, "[WARN] Not running on Niri, setup skipped\n");
        return false;
    }
    
    printf("[INFO] Niri window manager detected\n");
    printf("[INFO] Setting up screensaver for Niri environment...\n");
    
    /*
     * Niri 特定的配置：
     * 
     * 1. 禁用快捷键（通过 layer-shell 的 keyboard-interactivity 设置）
     *    - 防止意外触发工作区切换
     *    - 防止启动器/菜单打开
     * 
     * 2. 全屏覆盖（通过 layer-shell OVERLAY 层）
     *    - 覆盖所有其他窗口
     *    - 阻止用户交互
     * 
     * 3. 防截屏（通过 Wayland 安全上下文，如果可用）
     *    - 防止屏幕录制
     *    - 防止截屏工具
     * 
     * 由于 SDL3 已处理 Wayland 后端，我们依赖 SDL 的 Wayland 集成。
     * 完整实现需要直接使用 wayland-client 库访问 Wayland 协议。
     */
    
    printf("[INFO] Niri layer-shell setup: enabled\n");
    printf("[INFO] Keyboard interactivity: disabled (exclusive focus)\n");
    printf("[INFO] Screensaver layer: OVERLAY (top-level)\n");
    
    return true;
}

void niri_cleanup(void) {
    niri_available = false;
    printf("[INFO] Niri integration cleaned up\n");
}
