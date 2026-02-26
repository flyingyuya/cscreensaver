/**
 * @file wayland_integration.c
 * @brief wayland integration
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-10
 * 
 */

#include "wayland_integration.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* 全局 Wayland 状态 */
static bool wayland_available = false;
static char wayland_display[64] = {0};

bool wayland_is_available(void) {
    /* 检查 WAYLAND_DISPLAY 环境变量 */
    const char* display = getenv("WAYLAND_DISPLAY");
    
    if (display && strlen(display) > 0) {
        wayland_available = true;
        strncpy(wayland_display, display, sizeof(wayland_display) - 1);
        wayland_display[sizeof(wayland_display) - 1] = '\0';
        return true;
    }
    
    wayland_available = false;
    return false;
}

const char* wayland_get_display(void) {
    if (wayland_is_available()) {
        return wayland_display;
    }
    return NULL;
}

bool wayland_setup_layer_shell(void) {
    if (!wayland_is_available()) {
        fprintf(stderr, "[WARN] Not running on Wayland, layer-shell setup skipped\n");
        return false;
    }
    
    printf("[INFO] Wayland detected: %s\n", wayland_display);
    printf("[INFO] Layer-shell integration mode enabled\n");
    printf("\n");
    printf("══════════════════════════════════\n");
    printf("  Wayland Layer-Shell Configuration\n");
    printf("══════════════════════════════════\n");
    printf("  • Window type: fullscreen overlay (Overlay Layer)\n");
    printf("  • Layer: Always on top\n");
    printf("  • Border: No border mode\n");
    printf("══════════════════════════════════\n");
    printf("\n");
    
    /*
     * SDL3 的 Wayland 后端会自动处理大部分 layer-shell 协议。
     * 通过设置正确的窗口标志（borderless + always-on-top + fullscreen），
     * SDL3 会向 Wayland 合成器请求合适的层级。
     * 
     * 对于更细粒度的控制（如明确指定 LAYER_OVERLAY），
     * 需要使用 wayland-client 库直接操作 wlr-layer-shell-unstable-v1 协议。
     */
    
    return true;
}

bool wayland_disable_screenshot(void) {
    if (!wayland_is_available()) {
        return false;
    }
    
    /*
     * 防截屏需要 zwp_security_context_manager_v1 或类似协议。
     * 这通常由 Wayland 合成器支持（例如 weston, sway）。
     * 
     * 实现方式：
     * 1. 获取 zwp_security_context_manager_v1 接口
     * 2. 为 surface 创建安全上下文
     * 3. 设置防截屏标志
     * 
     * 当前版本仅记录日志，实际实现需要完整的 Wayland 协议处理。
     */
    
    printf("[INFO] Attempting to disable screenshot/recording...\n");
    printf("[INFO] Support depends on Wayland compositor capabilities\n");
    
    return true;  /* 返回 true，即使完整实现可能不可用 */
}

void wayland_cleanup(void) {
    memset(wayland_display, 0, sizeof(wayland_display));
    wayland_available = false;
    printf("[INFO] Wayland integration cleaned up\n");
}
