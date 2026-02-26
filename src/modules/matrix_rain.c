/**
 * @file modules/matrix_rain.c
 * @brief Matrix Rain visual module
 * @author Fei binyu (flyingyuya@163.com)
 * @date 2026-02-02
 * 
 * Green characters falling vertically to simulate the digital rain in the Matrix (refer to the cmatrix project).
 */

#include "matrix_rain.h"
#include "../config.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


/* 模块全局状态 */
static MatrixCell** matrix = NULL;     // 字符网格 matrix[row][col]
static ColumnState* columns = NULL;    // 每列的状态
static int grid_rows = 0;              // 网格行数
static int grid_cols = 0;              // 网格列数
static int update_counter = 0;         // 全局更新计数器
static int window_width = 1920;
static int window_height = 1080;
static bool initialized = false;

/* 字符渲染参数 */
static float char_width = 20.0f;   // 字符宽度（像素）
static float char_height = 28.0f;  // 字符高度（像素）

/* SDL_ttf 字体渲染 */
#ifdef USE_SDL_TTF
static TTF_Font* matrix_font = NULL;
static bool use_ttf = false;
#endif

/* 随机字符库 */
static const char* matrix_chars = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!@#$%^&*()_+-=[]{}|;:,.<>?";

/**
 * @brief 生成随机字符
 */
static char random_matrix_char(void) {
    int index = rand() % strlen(matrix_chars);
    return matrix_chars[index];
}

/**
 * @brief 释放矩阵内存
 */
static void free_matrix(void) {
    if (matrix) {
        if (matrix[0]) free(matrix[0]);
        free(matrix);
        matrix = NULL;
    }
    if (columns) {
        free(columns);
        columns = NULL;
    }
}

/**
 * @brief 初始化模块
 */
static void matrix_rain_init(const AppConfig* app_cfg) {
    /* 从配置中获取窗口尺寸 */
    if (app_cfg) {
        window_width = app_cfg->window.width;
        window_height = app_cfg->window.height;
        SDL_Log("[INFO] Matrix Rain config: window=%dx%d", window_width, window_height);
    }

    /* 计算网格尺寸 */
    grid_cols = window_width / (int)char_width;
    grid_rows = window_height / (int)char_height;
    
    if (grid_cols < 10) grid_cols = 10;
    if (grid_rows < 10) grid_rows = 10;
    
    SDL_Log("[INFO] Matrix grid: %d cols x %d rows (char size: %.0fx%.0f)",
            grid_cols, grid_rows, char_width, char_height);

    /* 分配矩阵内存 */
    free_matrix();  // 清理旧数据
    
    matrix = (MatrixCell**)malloc(sizeof(MatrixCell*) * grid_rows);
    matrix[0] = (MatrixCell*)calloc(grid_rows * grid_cols, sizeof(MatrixCell));
    for (int i = 1; i < grid_rows; i++) {
        matrix[i] = matrix[i - 1] + grid_cols;
    }

    /* 分配列状态内存 */
    columns = (ColumnState*)calloc(grid_cols, sizeof(ColumnState));

    /* 初始化矩阵 - 全部设为空 */
    for (int i = 0; i < grid_rows; i++) {
        for (int j = 0; j < grid_cols; j++) {
            matrix[i][j].ch = ' ';
            matrix[i][j].is_head = false;
        }
    }

    /* 初始化每列的状态（参考 cmatrix var_init） */
    for (int j = 0; j < grid_cols; j++) {
        /* 随机初始空格数（错开开始时间）*/
        columns[j].spaces = rand() % grid_rows + 1;
        
        /* 随机列长度 */
        columns[j].max_length = rand() % (grid_rows - 3) + 3;
        columns[j].length = 0;
        
        /* 随机更新频率（1-3，越小更新越快）*/
        columns[j].update_freq = rand() % 3 + 1;
        
        /* 第一行初始化为空格（标记列可以开始）*/
        matrix[0][j].ch = ' ';
    }

    update_counter = 0;
    initialized = true;
    SDL_Log("[INFO] Matrix Rain module initialized (grid: %dx%d)", grid_cols, grid_rows);

#ifdef USE_SDL_TTF
    /* 尝试初始化 SDL_ttf */
    if (TTF_Init()) {
        const char* font_paths[] = {
            "/usr/share/fonts/noto/NotoSansMono-Regular.ttf",
            "/usr/share/fonts/TTF/JetBrainsMapleMono-Regular.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
            "/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf",
            "/System/Library/Fonts/Monaco.ttf",
            "C:\\Windows\\Fonts\\consola.ttf",
            NULL
        };
        
        for (int i = 0; font_paths[i] != NULL; i++) {
            matrix_font = TTF_OpenFont(font_paths[i], (int)char_height);
            if (matrix_font) {
                use_ttf = true;
                SDL_Log("[SUCCESS] Matrix Rain loaded font: %s", font_paths[i]);
                break;
            }
        }
        
        if (!matrix_font) {
            SDL_Log("[WARN] Could not load any font - falling back to rectangles");
            TTF_Quit();
        }
    }
#endif
}

/**
 * @brief 更新模块
 */
static void matrix_rain_update(double delta_time) {
    (void)delta_time;
    
    update_counter++;
    if (update_counter > 4) update_counter = 1;

    /* 遍历每一列（参考 cmatrix  的更新逻辑）*/
    for (int col = 0; col < grid_cols; col++) {
        /* 只在特定帧更新该列（根据 update_freq）*/
        if (update_counter > columns[col].update_freq) {
            continue;
        }
        
        int row = 0;
        int first_col_done = 0;
        
        /* 从上往下扫描每一列 */
        while (row < grid_rows) {
            /* 跳过空格 */
            while (row < grid_rows && matrix[row][col].ch == ' ') {
                row++;
            }
            
            if (row >= grid_rows) break;
            
            /* 找到这段字符串的开始位置 */
            int start_row = row;
            int segment_length = 0;
            
            /* 计算字符串长度并清除 is_head 标记 */
            while (row < grid_rows && matrix[row][col].ch != ' ') {
                matrix[row][col].is_head = false;
                row++;
                segment_length++;
            }
            
            if (row >= grid_rows) {
                /* 到达底部，删除最上面的字符 */
                matrix[start_row][col].ch = ' ';
                continue;
            }
            
            /* 在底部添加新字符（头部）*/
            matrix[row][col].ch = random_matrix_char();
            matrix[row][col].is_head = true;
            
            /* 如果达到最大长度或已经有字符串，删除顶部字符（实现移动效果）*/
            if (segment_length >= columns[col].max_length || first_col_done) {
                matrix[start_row][col].ch = ' ';
                matrix[0][col].ch = ' ';  /* 清空顶部标记 */
            }
            
            first_col_done = 1;
            row++;
        }
        
        /* 如果整列为空，根据 spaces 决定是否开始新的 */
        bool column_empty = true;
        for (int r = 1; r < grid_rows; r++) {
            if (matrix[r][col].ch != ' ') {
                column_empty = false;
                break;
            }
        }
        
        if (column_empty && matrix[0][col].ch == ' ') {
            if (columns[col].spaces > 0) {
                columns[col].spaces--;
            } else {
                /* 开始新的字符串 */
                columns[col].max_length = rand() % (grid_rows - 3) + 3;
                matrix[0][col].ch = random_matrix_char();
                matrix[0][col].is_head = true;
                columns[col].spaces = rand() % grid_rows + 1;
            }
        }
    }
}

/**
 * @brief 渲染模块
 */
static void matrix_rain_render(SDL_Renderer* renderer) {
    static bool first_render = true;
    if (first_render) {
#ifdef USE_SDL_TTF
        if (use_ttf && matrix_font) {
            SDL_Log("[INFO] Matrix Rain rendering: TTF FONT");
        } else {
            SDL_Log("[INFO] Matrix Rain rendering: RECTANGLES  (fallback)");
        }
#else
        SDL_Log("[INFO] Matrix Rain rendering: RECTANGLES (no SDL_ttf)");
#endif
        first_render = false;
    }
    
    /* 渲染每个字符 */
    for (int row = 0; row < grid_rows; row++) {
        for (int col = 0; col < grid_cols; col++) {
            MatrixCell* cell = &matrix[row][col];
            
            /* 跳过空格 */
            if (cell->ch == ' ') continue;
            
            /* 计算屏幕坐标 */
            float x = col * char_width;
            float y = row * char_height;
            
            /* 计算亮度：从头部往尾部逐渐变暗 */
            int brightness;
            if (cell->is_head) {
                /* 头部字符：亮绿色/白色 */
                brightness = 255;
            } else {
                /* 尾部字符：根据距离头部的位置逐渐变暗 */
                /* 往上查找头部 */
                int distance = 0;
                for (int r = row + 1; r < grid_rows && r < row + 20; r++) {
                    if (matrix[r][col].is_head || matrix[r][col].ch == ' ') break;
                    distance++;
                }
                brightness = 255 - distance * 10;
                if (brightness < 40) brightness = 40;
            }
            
            Uint8 r, g, b;
            if (cell->is_head) {
                /* 头部：亮绿色/白色 */
                r = 100;
                g = 255;
                b = 100;
            } else {
                /* 尾部：深绿色渐变 */
                r = 0;
                g = (Uint8)brightness;
                b = 0;
            }

#ifdef USE_SDL_TTF
            /* 使用 SDL_ttf 渲染真实字符 */
            if (use_ttf && matrix_font) {
                char text[2] = {cell->ch, '\0'};
                SDL_Color color = {r, g, b, 255};
                SDL_Surface* text_surface = TTF_RenderText_Blended(matrix_font, text, 0, color);
                
                if (text_surface) {
                    SDL_Texture* text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
                    if (text_texture) {
                        SDL_FRect text_rect = {
                            x + (char_width - text_surface->w) / 2.0f,
                            y,
                            (float)text_surface->w,
                            (float)text_surface->h
                        };
                        SDL_RenderTexture(renderer, text_texture, NULL, &text_rect);
                        SDL_DestroyTexture(text_texture);
                    }
                    SDL_DestroySurface(text_surface);
                    continue;
                }
            }
#endif
            
            /* 回退方案：绘制字符方块 */
            SDL_SetRenderDrawColor(renderer, r, g, b, 255);
            SDL_FRect rect = {x + 2, y + 2, char_width - 4, char_height - 4};
            SDL_RenderFillRect(renderer, &rect);
            
            /* 为头部字符添加发光边框 */
            if (cell->is_head) {
                SDL_SetRenderDrawColor(renderer, 150, 255, 150, 255);
                SDL_FRect glow_rect = {x, y, char_width, char_height};
                SDL_RenderRect(renderer, &glow_rect);
            }
        }
    }
}

/**
 * @brief 清理模块
 */
static void matrix_rain_cleanup(void) {
#ifdef USE_SDL_TTF
    if (matrix_font) {
        TTF_CloseFont(matrix_font);
        matrix_font = NULL;
    }
    if (use_ttf) {
        TTF_Quit();
        use_ttf = false;
    }
#endif
    
    free_matrix();
    initialized = false;
    SDL_Log("[INFO] Matrix Rain module cleaned up");
}

/**
 * @brief 事件处理
 */
static void matrix_rain_handle_event(SDL_Event* event) {
    (void)event;
    /* 暂不处理事件 */
}

/**
 * @brief 导出模块接口
 */
static VisualModule matrix_rain_module = {
    .name = "Matrix Rain",
    .init = matrix_rain_init,
    .update = matrix_rain_update,
    .render = matrix_rain_render,
    .cleanup = matrix_rain_cleanup,
    .handle_event = matrix_rain_handle_event,
};

VisualModule* matrix_rain_get_module(void) {
    return &matrix_rain_module;
}
