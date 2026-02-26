/**
 * @file config.c
 * @brief Configuration file reading - Responsible for TOML file parsing and configuration loading
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-02
 * 
 * Core mission:
 * 1. Open the config.toml file
 * 2. Use tomlc17 library to parse TOML format
 * 3. Extract configuration values from each section
 * 4. Fill in the AppConfig structure
 * 5. Close the file and clean the parser
 */

#include "config.h"
#include "tomlc17.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief 默认配置设置
 * 
 * 这些默认值将在以下情况下使用：
 * - 配置文件不存在
 * - 配置文件中缺少某些项
 * 
 * @param config 要初始化的配置结构体
 */
static void _config_set_defaults(AppConfig* config) {
    /* 窗口默认值 */
    config->window.width = 1920;
    config->window.height = 1080;
    config->window.fullscreen = true;
    strncpy(config->window.title, "cscreensaver", sizeof(config->window.title) - 1);
    config->window.title[sizeof(config->window.title) - 1] = '\0';

    /* 视觉效果默认值 */
    strncpy(config->visual.active_module, "meteor_shower", sizeof(config->visual.active_module) - 1);
    config->visual.active_module[sizeof(config->visual.active_module) - 1] = '\0';

    /* 流星雨模块默认值 */
    config->meteor_shower.meteor_count = 12;
    config->meteor_shower.star_count = 100;
    config->meteor_shower.speed_factor = 1.0f;

    /* 黑客帝国雨模块默认值 */
    config->matrix_rain.line_count = 30;
    config->matrix_rain.fall_speed = 5.0f;
    config->matrix_rain.spawn_probability = 0.3f;

    /* 渲染效果默认值 */
    config->effects.enable_motion_blur = true;
    config->effects.blur_alpha = 30;
    config->effects.enable_bloom = true;
}

/**
 * @brief 从 TOML 表中提取整数值
 * 
 * @param table TOML 表指针
 * @param key 键名
 * @param default_val 默认值（如果 key 不存在）
 * @return 提取的整数值或默认值
 */
static int64_t _config_get_int(toml_datum_t table, const char* key, int64_t default_val) {
    if (table.type != TOML_TABLE) return default_val;

    toml_datum_t datum = toml_get(table, key);
    return datum.type == TOML_INT64 ? datum.u.int64 : default_val;
}

/**
 * @brief 从 TOML 表中提取浮点数值
 * 
 * @param table TOML 表指针
 * @param key 键名
 * @param default_val 默认值（如果 key 不存在）
 * @return 提取的浮点数值或默认值
 */
static double _config_get_double(toml_datum_t table, const char* key, double default_val) {
    if (table.type != TOML_TABLE) return default_val;

    toml_datum_t datum = toml_get(table, key);
    return datum.type == TOML_FP64 ? datum.u.fp64 : default_val;
}

/**
 * @brief 从 TOML 表中提取布尔值
 * 
 * @param table TOML 表指针
 * @param key 键名
 * @param default_val 默认值（如果 key 不存在）
 * @return 提取的布尔值或默认值
 */
static bool _config_get_bool(toml_datum_t table, const char* key, bool default_val) {
    if (table.type != TOML_TABLE) return default_val;

    toml_datum_t datum = toml_get(table, key);
    return datum.type == TOML_BOOLEAN ? datum.u.boolean : default_val;
}

/**
 * @brief 从 TOML 表中提取字符串值并复制到缓冲区
 * 
 * 重要：直接复制字符串到目标缓冲区，避免野指针问题
 * 
 * @param table TOML 表
 * @param key 键名
 * @param dest_buffer 目标缓冲区（必须足够大）
 * @param dest_size 缓冲区大小
 * @param default_val 默认值
 */
static void _config_get_string(toml_datum_t table, const char* key, char* dest_buffer, size_t dest_size, const char* default_val) {
    if (table.type != TOML_TABLE || !dest_buffer || dest_size == 0) {
        if (default_val && dest_buffer) {
            strncpy(dest_buffer, default_val, dest_size - 1);
            dest_buffer[dest_size - 1] = '\0';
        }
        return;
    }

    toml_datum_t datum = toml_get(table, key);
    if (datum.type == TOML_STRING && datum.u.s) {
        /* 复制字符串到目标缓冲区 */
        strncpy(dest_buffer, datum.u.s, dest_size - 1);
        dest_buffer[dest_size - 1] = '\0';
    } else if (default_val) {
        strncpy(dest_buffer, default_val, dest_size - 1);
        dest_buffer[dest_size - 1] = '\0';
    }
}

bool config_load(const char* filepath, AppConfig* config) {
    if (!config) {
        fprintf(stderr, "[ERROR] config_load: The config pointer is NULL.\n");
        return false;
    }

    /* 设置默认值 */
    _config_set_defaults(config);
    printf("[INFO] Configuration defaults are set\n");

    /* 打开配置文件 */
    FILE* fp = fopen(filepath, "r");
    if (!fp) {
        fprintf(stderr, "[WARN] Configuration file does not exist: %s (use default)\n", filepath);
        return true;  /* 返回 true，因为有默认值 */
    }
    printf("[INFO] Configuration file opened: %s\n", filepath);

    /* 使用 tomlc17 解析文件 */
    toml_result_t result = toml_parse_file(fp);
    fclose(fp);

    if (!result.ok) {
        fprintf(stderr, "[ERROR] TOML parse failure: %s\n", result.errmsg);
        return false;
    }
    printf("[INFO] TOML file parsed\n");

    /* 提取 [window] section */
    toml_datum_t window_tbl = toml_get(result.toptab, "window");
    if (window_tbl.type == TOML_TABLE) {
        config->window.width = (int)_config_get_int(window_tbl, "width", config->window.width);
        config->window.height = (int)_config_get_int(window_tbl, "height", config->window.height);
        config->window.fullscreen = _config_get_bool(window_tbl, "fullscreen", config->window.fullscreen);
        _config_get_string(window_tbl, "title", config->window.title, sizeof(config->window.title), "C-Visualizer-Engine");
        printf("[INFO] [window] Configuration loaded\n");
    }

    /* 提取 [visual] section */
    toml_datum_t visual_tbl = toml_get(result.toptab, "visual");
    if (visual_tbl.type == TOML_TABLE) {
        _config_get_string(visual_tbl, "active_module", config->visual.active_module, sizeof(config->visual.active_module), "meteor_shower");
        printf("[INFO] [visual] Configuration loaded\n");
    }

    /* 提取 [meteor_shower] section */
    toml_datum_t meteor_tbl = toml_get(result.toptab, "meteor_shower");
    if (meteor_tbl.type == TOML_TABLE) {
        config->meteor_shower.meteor_count = (int)_config_get_int(meteor_tbl, "meteor_count", config->meteor_shower.meteor_count);
        config->meteor_shower.star_count = (int)_config_get_int(meteor_tbl, "star_count", config->meteor_shower.star_count);
        config->meteor_shower.speed_factor = (float)_config_get_double(meteor_tbl, "speed_factor", config->meteor_shower.speed_factor);
        printf("[INFO] [meteor_shower] Configuration loaded\n");
    }

    /* 提取 [matrix_rain] section */
    toml_datum_t matrix_rain_tbl = toml_get(result.toptab, "matrix_rain");
    if (matrix_rain_tbl.type == TOML_TABLE) {
        config->matrix_rain.line_count = (int)_config_get_int(matrix_rain_tbl, "line_count", config->matrix_rain.line_count);
        config->matrix_rain.fall_speed = (float)_config_get_double(matrix_rain_tbl, "fall_speed", config->matrix_rain.fall_speed);
        config->matrix_rain.spawn_probability = (float)_config_get_double(matrix_rain_tbl, "spawn_probability", config->matrix_rain.spawn_probability);
        printf("[INFO] [matrix_rain] Configuration loaded\n");
    }

    /* 提取 [effects] section */
    toml_datum_t effects_tbl = toml_get(result.toptab, "effects");
    if (effects_tbl.type == TOML_TABLE) {
        config->effects.enable_motion_blur = _config_get_bool(effects_tbl, "enable_motion_blur", config->effects.enable_motion_blur);
        config->effects.blur_alpha = (int)_config_get_int(effects_tbl, "blur_alpha", config->effects.blur_alpha);
        config->effects.enable_bloom = _config_get_bool(effects_tbl, "enable_bloom", config->effects.enable_bloom);
        printf("[INFO] [effects] Configuration loaded\n");
    }

    /* 清理 TOML 解析器 */
    toml_free(result);

    return true;
}

void config_print(const AppConfig* config) {
    if (!config) return;

    printf("\n========== Current Config ==========\n");
    printf("[window]\n");
    printf("  width = %d\n", config->window.width);
    printf("  height = %d\n", config->window.height);
    printf("  fullscreen = %s\n", config->window.fullscreen ? "true" : "false");
    printf("  title = %s\n", config->window.title);

    printf("\n[visual]\n");
    printf("  active_module = %s\n", config->visual.active_module);

    printf("\n[meteor_shower]\n");
    printf("  meteor_count = %d\n", config->meteor_shower.meteor_count);
    printf("  star_count = %d\n", config->meteor_shower.star_count);
    printf("  speed_factor = %.2f\n", config->meteor_shower.speed_factor);

    printf("\n[matrix_rain]\n");
    printf("  line_count = %d\n", config->matrix_rain.line_count);
    printf("  fall_speed = %.2f\n", config->matrix_rain.fall_speed);
    printf("  spawn_probability = %.2f\n", config->matrix_rain.spawn_probability);

    printf("\n[effects]\n");
    printf("  enable_motion_blur = %s\n", config->effects.enable_motion_blur ? "true" : "false");
    printf("  blur_alpha = %d\n", config->effects.blur_alpha);
    printf("  enable_bloom = %s\n", config->effects.enable_bloom ? "true" : "false");
    printf("====================================\n\n");
}

void config_cleanup(AppConfig* config) {
    if (!config) return;
    /* 当前配置都是静态分配，无需特殊清理 */
}
