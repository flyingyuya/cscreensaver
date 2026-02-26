cmake_minimum_required(VERSION 3.10)
project(cscreensaver C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 添加编译标志（启用所有警告）
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Wpedantic")

# 添加可执行文件（源文件）
add_executable(cscreensaver 
    src/main.c
    src/core.c
    src/config.c
    src/module_manager.c
    src/renderer.c
    src/modules/meteor.c
    src/modules/matrix_rain.c
    src/wayland_integration.c
    src/wayland_layer_shell.c
    src/niri_integration.c
    src/toml/tomlc17.c
)

# 查找 SDL3
find_package(SDL3 REQUIRED CONFIG)
target_link_libraries(cscreensaver PUBLIC SDL3::SDL3)

# 查找 SDL3_ttf（用于字体渲染）
find_package(SDL3_ttf QUIET CONFIG)
if(SDL3_ttf_FOUND)
    target_link_libraries(cscreensaver PUBLIC SDL3_ttf::SDL3_ttf)
    target_compile_definitions(cscreensaver PRIVATE USE_SDL_TTF)
    message(STATUS "SDL3_ttf found: TRUE")
else()
    message(WARNING "SDL3_ttf not found - Matrix Rain will use rectangles instead of text")
endif()

# 查找 wayland-client（用于 layer-shell）
find_package(PkgConfig)
if(PKG_CONFIG_FOUND)
    pkg_check_modules(WAYLAND_CLIENT wayland-client)
    if(WAYLAND_CLIENT_FOUND)
        target_include_directories(cscreensaver PRIVATE ${WAYLAND_CLIENT_INCLUDE_DIRS})
        target_link_libraries(cscreensaver PRIVATE ${WAYLAND_CLIENT_LIBRARIES})
        message(STATUS "wayland-client found: TRUE")
        
        # 查找 wayland-scanner
        pkg_get_variable(WAYLAND_SCANNER wayland-scanner wayland_scanner)
        if(WAYLAND_SCANNER)
            message(STATUS "wayland-scanner: ${WAYLAND_SCANNER}")
            
            # 设置协议文件路径
            set(PROTOCOL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/protocols")
            set(PROTOCOL_XML "${PROTOCOL_DIR}/wlr-layer-shell-unstable-v1.xml")
            
            # 设置生成的文件路径
            set(PROTOCOL_HEADER "${CMAKE_CURRENT_BINARY_DIR}/wlr-layer-shell-unstable-v1-client-protocol.h")
            set(PROTOCOL_CODE "${CMAKE_CURRENT_BINARY_DIR}/wlr-layer-shell-unstable-v1-protocol.c")
            
            # 生成协议头文件
            add_custom_command(
                OUTPUT "${PROTOCOL_HEADER}"
                COMMAND "${WAYLAND_SCANNER}" client-header "${PROTOCOL_XML}" "${PROTOCOL_HEADER}"
                DEPENDS "${PROTOCOL_XML}"
                VERBATIM
            )
            
            # 生成协议代码文件
            add_custom_command(
                OUTPUT "${PROTOCOL_CODE}"
                COMMAND "${WAYLAND_SCANNER}" private-code "${PROTOCOL_XML}" "${PROTOCOL_CODE}"
                DEPENDS "${PROTOCOL_XML}"
                VERBATIM
            )
            
            # xdg-shell 协议（layer-shell 依赖）
            set(XDG_SHELL_XML "/usr/share/wayland-protocols/stable/xdg-shell/xdg-shell.xml")
            set(XDG_SHELL_HEADER "${CMAKE_CURRENT_BINARY_DIR}/xdg-shell-client-protocol.h")
            set(XDG_SHELL_CODE "${CMAKE_CURRENT_BINARY_DIR}/xdg-shell-protocol.c")
            
            add_custom_command(
                OUTPUT "${XDG_SHELL_HEADER}"
                COMMAND "${WAYLAND_SCANNER}" client-header "${XDG_SHELL_XML}" "${XDG_SHELL_HEADER}"
                DEPENDS "${XDG_SHELL_XML}"
                VERBATIM
            )
            
            add_custom_command(
                OUTPUT "${XDG_SHELL_CODE}"
                COMMAND "${WAYLAND_SCANNER}" private-code "${XDG_SHELL_XML}" "${XDG_SHELL_CODE}"
                DEPENDS "${XDG_SHELL_XML}"
                VERBATIM
            )
            
            # 添加生成的文件到目标
            target_sources(cscreensaver PRIVATE
                "${PROTOCOL_HEADER}"
                "${PROTOCOL_CODE}"
                "${XDG_SHELL_HEADER}"
                "${XDG_SHELL_CODE}"
            )
            
            # 添加生成文件的目录到包含路径
            target_include_directories(cscreensaver PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
            
            # 定义编译宏，表示支持真实的 layer-shell
            target_compile_definitions(cscreensaver PRIVATE USE_WLR_LAYER_SHELL)
            
            message(STATUS "wlr-layer-shell protocol will be generated")
        else()
            message(WARNING "wayland-scanner not found - layer-shell unavailable")
        endif()
    else()
        message(WARNING "wayland-client not found - layer-shell features limited")
    endif()
endif()

# 设置输出目录
set_target_properties(cscreensaver PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# 包含目录
target_include_directories(cscreensaver PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/modules
    ${CMAKE_CURRENT_SOURCE_DIR}/src/toml
)

# 打印编译信息
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "C standard: ${CMAKE_C_STANDARD}")
message(STATUS "Compilation flags: ${CMAKE_C_FLAGS}")