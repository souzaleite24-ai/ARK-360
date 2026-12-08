cmake_minimum_required(VERSION 3.25)
project(ark360 C)

add_executable(ark360 src/main.c)
set_target_properties(ark360 PROPERTIES C_STANDARD 17 C_EXTENSIONS ON)
target_compile_options(ark360 PRIVATE -Wall -Wextra -Werror)

# Título homebrew inicial para Xbox 360 RGH/JTAG.
xsdk_add_xex(ark360 TITLE_ID 0x41524B36 NAME "ARK-360" VERSION 0.1.0.0)
