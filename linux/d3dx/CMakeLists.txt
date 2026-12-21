# D3DX 9 for the native build: Wine's d3dx9 source, compiled as a static library.
# HLSL compilation is provided by Arch's system libvkd3d-shader.
find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

set(D3DX_WINE ${CMAKE_CURRENT_SOURCE_DIR}/wine)
set(D3DX_GEN ${CMAKE_CURRENT_BINARY_DIR}/generated)
file(MAKE_DIRECTORY ${D3DX_GEN})

bison_target(d3dx_asmshader_parser ${D3DX_WINE}/d3dcompiler_43/asmshader.y ${D3DX_GEN}/asmshader.tab.c
  DEFINES_FILE ${D3DX_GEN}/asmshader.tab.h)
flex_target(d3dx_asmshader_lexer ${D3DX_WINE}/d3dcompiler_43/asmshader.l ${D3DX_GEN}/asmshader.yy.c)
add_flex_bison_dependency(d3dx_asmshader_lexer d3dx_asmshader_parser)

set(D3DX_SOURCES
  ${D3DX_WINE}/d3dx9_36/core.c
  ${D3DX_WINE}/d3dx9_36/d3dx_helpers.c
  ${D3DX_WINE}/d3dx9_36/effect.c
  ${D3DX_WINE}/d3dx9_36/math.c
  ${D3DX_WINE}/d3dx9_36/preshader.c
  ${D3DX_WINE}/d3dx9_36/shader.c
  ${D3DX_WINE}/d3dx9_36/surface.c
  ${D3DX_WINE}/d3dx9_36/texture.c
  ${D3DX_WINE}/d3dx9_36/util.c
  ${D3DX_WINE}/d3dx9_36/volume.c
  ${D3DX_WINE}/d3dcompiler_43/asmparser.c
  ${D3DX_WINE}/d3dcompiler_43/bytecodewriter.c
  ${D3DX_WINE}/d3dcompiler_43/compiler.c
  ${D3DX_WINE}/d3dcompiler_43/utils.c
  ${BISON_d3dx_asmshader_parser_OUTPUTS}
  ${FLEX_d3dx_asmshader_lexer_OUTPUTS}
  port/d3dx_port.c
  port/d3dcompiler.c
  port/fx_compiler.c
  port/image_bmp.c
  port/guids.c)

add_library(d3dx STATIC ${D3DX_SOURCES})
set_source_files_properties(${D3DX_SOURCES} PROPERTIES COMPILE_OPTIONS "-fno-fast-math")
set_target_properties(d3dx PROPERTIES C_STANDARD 17 C_EXTENSIONS ON)
target_include_directories(d3dx BEFORE PRIVATE
  ${D3DX_WINE}/include
  ${D3DX_WINE}/d3dx9_36
  ${D3DX_WINE}/d3dcompiler_43
  ${CMAKE_CURRENT_SOURCE_DIR}/port
  ${D3DX_GEN})
target_compile_definitions(d3dx PRIVATE D3DX_SDK_VERSION=43 D3D_COMPILER_VERSION=43 __WINESRC__ _GNU_SOURCE)
target_compile_options(d3dx PRIVATE "SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/port/d3dx_port.h" -w)
target_link_libraries(d3dx PRIVATE win_compat PkgConfig::VKD3D_SHADER)
target_link_libraries(d3dx INTERFACE pthread m)

add_subdirectory(test)
