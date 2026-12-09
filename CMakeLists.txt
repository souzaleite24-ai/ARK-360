cmake_minimum_required(VERSION 3.25)
project(ark360 C)

add_executable(ark360 src/main.c src/survival_core.c)
set_target_properties(ark360 PROPERTIES C_STANDARD 17 C_EXTENSIONS ON)
target_compile_options(ark360 PRIVATE -Wall -Wextra -Werror)

# Compila os shaders GLSL para o formato aceito pelo Xenos.
xsdk_add_shaders(ark360 src/cube.vert src/cube.frag)

# Título homebrew inicial para Xbox 360 RGH/JTAG.
xsdk_add_xex(ark360 TITLE_ID 0x41524B36 NAME "ARK-360" VERSION 0.2.0.0)
