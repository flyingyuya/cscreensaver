/**
 * @file wayland_layer_shell.c
 * @brief SDL3 Wayland Layer-Shell
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-10
 */

#include "wayland_layer_shell.h"
#include <stdio.h>

#ifdef USE_WLR_LAYER_SHELL
/* 真实的 layer-shell 实现 */

#include <wayland-client.h>
#include "wlr-layer-shell-unstable-v1-client-protocol.h"
#include <string.h>

/* 全局状态 */
static struct {
    bool initialized;
    struct wl_display *display;
    struct wl_registry *registry;
    struct wl_compositor *compositor;
    struct wl_surface *surface;
    struct zwlr_layer_shell_v1 *layer_shell;
    struct zwlr_layer_surface_v1 *layer_surface;
    struct wl_output *output;
    uint32_t configured_width;
    uint32_t configured_height;
    bool configured;
} g_layer_state = {0};

/* Registry 监听器 - 用于绑定全局对象 */
static void registry_handle_global(void *data, struct wl_registry *registry,
                                   uint32_t name, const char *interface,
                                   uint32_t version) {
    (void)data;
    
    if (strcmp(interface, zwlr_layer_shell_v1_interface.name) == 0) {
        g_layer_state.layer_shell = wl_registry_bind(
            registry, name, &zwlr_layer_shell_v1_interface, 1);
        SDL_Log("[SUCCESS] ✓ Found and bound zwlr_layer_shell_v1");
    } else if (strcmp(interface, wl_output_interface.name) == 0) {
        if (!g_layer_state.output) {
            g_layer_state.output = wl_registry_bind(
                registry, name, &wl_output_interface, 1);
            SDL_Log("[INFO] Bound wl_output");
        }
    }
}

static void registry_handle_global_remove(void *data, struct wl_registry *registry,
                                          uint32_t name) {
    (void)data;
    (void)registry;
    (void)name;
}

static const struct wl_registry_listener registry_listener = {
    .global = registry_handle_global,
    .global_remove = registry_handle_global_remove,
};

/* Layer Surface 监听器 - 处理 configure 事件 */
static void layer_surface_handle_configure(void *data,
                                           struct zwlr_layer_surface_v1 *surface,
                                           uint32_t serial, uint32_t width,
                                           uint32_t height) {
    (void)data;
    
    g_layer_state.configured_width = width;
    g_layer_state.configured_height = height;
    g_layer_state.configured = true;
    
    SDL_Log("[INFO] Layer surface configured: %ux%u", width, height);
    
    /* 确认 configure */
    zwlr_layer_surface_v1_ack_configure(surface, serial);
}

static void layer_surface_handle_closed(void *data,
                                        struct zwlr_layer_surface_v1 *surface) {
    (void)data;
    (void)surface;
    SDL_Log("[WARN] Layer surface closed by compositor");
}

static const struct zwlr_layer_surface_v1_listener layer_surface_listener = {
    .configure = layer_surface_handle_configure,
    .closed = layer_surface_handle_closed,
};

/**
 * 初始化真实的 Layer-Shell
 */
bool wayland_layer_shell_init(SDL_Window* window) {
    if (!window) {
        SDL_Log("[ERROR] Invalid window parameter");
        return false;
    }
    
    SDL_Log("[INFO] ═══════════════════════════════════════════════════");
    SDL_Log("[INFO] Wayland Layer-Shell TRUE IMPLEMENTATION");
    SDL_Log("[INFO] (Using wlr-layer-shell-unstable-v1 protocol)");
    SDL_Log("[INFO] ═══════════════════════════════════════════════════");
    
    /* 1. 从 SDL3 获取 Wayland display */
    g_layer_state.display = (struct wl_display*)SDL_GetPointerProperty(
        SDL_GetWindowProperties(window),
        SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER,
        NULL
    );
    
    if (!g_layer_state.display) {
        SDL_Log("[ERROR] Failed to get Wayland display from SDL");
        SDL_Log("[ERROR] Are you running on Wayland?");
        return false;
    }
    SDL_Log("[SUCCESS] ✓ Got Wayland display from SDL");
    
    /* 2. 从 SDL3 获取 Wayland surface */
    g_layer_state.surface = (struct wl_surface*)SDL_GetPointerProperty(
        SDL_GetWindowProperties(window),
        SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER,
        NULL
    );
    
    if (!g_layer_state.surface) {
        SDL_Log("[ERROR] Failed to get Wayland surface from SDL");
        return false;
    }
    SDL_Log("[SUCCESS] ✓ Got Wayland surface from SDL");
    
    /* 3. 获取 registry 并绑定全局对象 */
    g_layer_state.registry = wl_display_get_registry(g_layer_state.display);
    wl_registry_add_listener(g_layer_state.registry, &registry_listener, NULL);
    
    /* 等待 registry 事件 */
    wl_display_roundtrip(g_layer_state.display);
    
    if (!g_layer_state.layer_shell) {
        SDL_Log("[ERROR] zwlr_layer_shell_v1 not available");
        SDL_Log("[ERROR] Your compositor may not support layer-shell");
        return false;
    }
    
    /* 4. 创建 layer surface */
    g_layer_state.layer_surface = zwlr_layer_shell_v1_get_layer_surface(
        g_layer_state.layer_shell,
        g_layer_state.surface,
        g_layer_state.output,  /* 可以为NULL，让compositor选择 */
        ZWLR_LAYER_SHELL_V1_LAYER_OVERLAY,  /* 最顶层 */
        "screensaver"  /* namespace */
    );
    
    if (!g_layer_state.layer_surface) {
        SDL_Log("[ERROR] Failed to create layer surface");
        return false;
    }
    SDL_Log("[SUCCESS] ✓ Created layer surface (layer: OVERLAY)");
    
    /* 5. 添加 layer surface 监听器 */
    zwlr_layer_surface_v1_add_listener(g_layer_state.layer_surface,
                                       &layer_surface_listener, NULL);
    
    /* 6. 配置 layer surface（锁屏级别配置）*/
    /* 设置大小为 0x0（配合 anchor 表示填满整个屏幕） */
    zwlr_layer_surface_v1_set_size(g_layer_state.layer_surface, 0, 0);
    SDL_Log("[SUCCESS] ✓ Set size (0x0 = auto-fill)");
    
    /* 占据整个屏幕所有四个边缘 */
    zwlr_layer_surface_v1_set_anchor(g_layer_state.layer_surface,
        ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP |
        ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM |
        ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT |
        ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT);
    SDL_Log("[SUCCESS] ✓ Set anchor (all edges)");
    
    /* exclusive_zone = -1: 延伸到所有 anchored 边缘，不被其他 surface 推挤 */
    zwlr_layer_surface_v1_set_exclusive_zone(g_layer_state.layer_surface, -1);
    SDL_Log("[SUCCESS] ✓ Set exclusive zone (-1 = extend to edges)");
    
    /* margin 设置为 0（无边距） */
    zwlr_layer_surface_v1_set_margin(g_layer_state.layer_surface, 0, 0, 0, 0);
    SDL_Log("[SUCCESS] ✓ Set margin (0, 0, 0, 0)");
    
    /* 请求排他性键盘焦点（确保能捕获ESC等按键） */
    zwlr_layer_surface_v1_set_keyboard_interactivity(g_layer_state.layer_surface,
        ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_EXCLUSIVE);
    SDL_Log("[SUCCESS] ✓ Set keyboard interactivity (EXCLUSIVE)");
    
    /* 7. 提交 surface（触发 configure 事件） */
    wl_surface_commit(g_layer_state.surface);
    
    /* 等待 configure 事件 */
    while (!g_layer_state.configured) {
        if (wl_display_dispatch(g_layer_state.display) == -1) {
            SDL_Log("[ERROR] Failed to dispatch Wayland events");
            return false;
        }
    }
    
    g_layer_state.initialized = true;
    
    SDL_Log("[INFO] ═══════════════════════════════════════════════════");
    SDL_Log("[SUCCESS] ✓ Layer-shell configured:");
    SDL_Log("[INFO]   • Protocol: wlr-layer-shell-unstable-v1");
    SDL_Log("[INFO]   • Layer: OVERLAY (topmost)");
    SDL_Log("[INFO]   • Exclusive zone: -1 (fullscreen)");
    SDL_Log("[INFO]   • Keyboard: EXCLUSIVE");
    SDL_Log("[INFO]   • Size: %ux%u", g_layer_state.configured_width,
            g_layer_state.configured_height);
    SDL_Log("[INFO] ═══════════════════════════════════════════════════");
    SDL_Log("[SUCCESS] ✓ TRUE layer-shell is now ACTIVE!");
    SDL_Log("[SUCCESS] Surface will be above ALL windows and panels!");
    
    return true;
}

/**
 * 配置 layer surface（运行时调整）
 */
void wayland_layer_shell_configure(int exclusive_zone, int layer) {
    if (!g_layer_state.initialized || !g_layer_state.layer_surface) {
        SDL_Log("[WARN] Layer-shell not initialized");
        return;
    }
    
    SDL_Log("[INFO] Reconfiguring layer surface...");
    
    /* 设置 exclusive zone */
    zwlr_layer_surface_v1_set_exclusive_zone(g_layer_state.layer_surface, exclusive_zone);
    
    /* 设置 layer（需要 layer-shell v2+） */
    if (zwlr_layer_surface_v1_get_version(g_layer_state.layer_surface) >= 2) {
        zwlr_layer_surface_v1_set_layer(g_layer_state.layer_surface, layer);
    }
    
    /* 提交更改 */
    wl_surface_commit(g_layer_state.surface);
    wl_display_flush(g_layer_state.display);
    
    SDL_Log("[INFO] Layer surface reconfigured (zone: %d, layer: %d)",
            exclusive_zone, layer);
}

/**
 * 清理 layer-shell
 */
void wayland_layer_shell_cleanup(void) {
    if (!g_layer_state.initialized) {
        return;
    }
    
    if (g_layer_state.layer_surface) {
        zwlr_layer_surface_v1_destroy(g_layer_state.layer_surface);
        g_layer_state.layer_surface = NULL;
    }
    
    if (g_layer_state.layer_shell) {
        zwlr_layer_shell_v1_destroy(g_layer_state.layer_shell);
        g_layer_state.layer_shell = NULL;
    }
    
    if (g_layer_state.output) {
        wl_output_release(g_layer_state.output);
        g_layer_state.output = NULL;
    }
    
    if (g_layer_state.registry) {
        wl_registry_destroy(g_layer_state.registry);
        g_layer_state.registry = NULL;
    }
    
    /* 注意：不要销毁 display 和 surface，它们由 SDL 管理 */
    
    g_layer_state.initialized = false;
    SDL_Log("[INFO] Layer-shell cleaned up");
}

/**
 * 检查是否可用
 */
bool wayland_layer_shell_is_available(void) {
    return g_layer_state.initialized && g_layer_state.layer_surface != NULL;
}

#else
/* 回退实现 - 如果没有编译 layer-shell 支持 */

bool wayland_layer_shell_init(SDL_Window* window) {
    (void)window;
    SDL_Log("[WARN] Layer-shell not compiled in (USE_WLR_LAYER_SHELL not defined)");
    SDL_Log("[WARN] Using SDL fullscreen mode instead");
    return false;
}

void wayland_layer_shell_configure(int exclusive_zone, int layer) {
    (void)exclusive_zone;
    (void)layer;
}

void wayland_layer_shell_cleanup(void) {
}

bool wayland_layer_shell_is_available(void) {
    return false;
}

#endif /* USE_WLR_LAYER_SHELL */
