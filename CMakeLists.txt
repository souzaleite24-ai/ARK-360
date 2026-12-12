cmake_minimum_required(VERSION 3.25)
project(ark360 C)

find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(ARK360_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(ARK360_TEXTURE_HEADER "${ARK360_GENERATED_DIR}/ark360-etapa16-texturas.h")
add_custom_command(
  OUTPUT "${ARK360_TEXTURE_HEADER}"
  COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/generate_texture_header.py" "${ARK360_TEXTURE_HEADER}"
  DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tools/generate_texture_header.py"
  VERBATIM)
add_custom_target(ark360_textures DEPENDS "${ARK360_TEXTURE_HEADER}")

add_executable(ark360 src/main.c)
add_dependencies(ark360 ark360_textures)
set_target_properties(ark360 PROPERTIES C_STANDARD 17 C_EXTENSIONS ON)
target_include_directories(ark360 PRIVATE "${ARK360_GENERATED_DIR}")
target_compile_options(ark360 PRIVATE -Wall -Wextra -Werror)

# O XSDK gera ark360_shaders.h automaticamente a partir dos shaders GLSL.
xsdk_add_shaders(ark360 src/cube.vert src/cube.frag)
xsdk_add_xex(ark360 TITLE_ID 0x41524B36 NAME "ARK-360" VERSION 0.2.0.0)
