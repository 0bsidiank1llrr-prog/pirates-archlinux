# Shared source/library setup for the native Arch Linux build.
# Include after sources.cmake and after win_compat is defined.

find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET
  libavformat libavcodec libswscale libswresample libavutil)
pkg_check_modules(VKD3D_SHADER REQUIRED IMPORTED_TARGET libvkd3d-shader)

function(engine_library name)
  string(TOUPPER ${name} upper)
  set(sources ${${upper}_SOURCES})
  list(TRANSFORM sources PREPEND ${ROOT}/)
  add_library(${name} STATIC ${sources})
  target_include_directories(${name} PRIVATE ${GAMEBRYO_INCLUDE_DIRS})
  target_compile_definitions(${name} PRIVATE ${${upper}_DEFINES} _LIB)
  target_compile_options(${name} PRIVATE -fno-rtti -fno-exceptions -fdelayed-template-parsing -std=gnu++17 -Wno-everything)
  target_link_libraries(${name} PRIVATE win_compat)
endfunction()

set(ENGINE_LIBS NiSystem NiMain NiAnimation NiCollision NiParticle NiOldParticle
    NiDX9Renderer NSBShaderLib NiBinaryShaderLib NiD3DXEffectShaderLib)
foreach(lib ${ENGINE_LIBS})
  engine_library(${lib})
endforeach()

set(PIRATES_LIBRARIES_DIR ${CMAKE_CURRENT_LIST_DIR})
macro(pirates_add_libraries)
  add_subdirectory(${PIRATES_LIBRARIES_DIR}/winshim ${CMAKE_BINARY_DIR}/winshim ${ARGN})
  foreach(part d3dx miles bink)
    if(part IN_LIST PIRATES_WITHOUT)
      add_library(${part} INTERFACE)
    else()
      add_subdirectory(${PIRATES_LIBRARIES_DIR}/${part} ${CMAKE_BINARY_DIR}/${part} ${ARGN})
    endif()
  endforeach()
endmacro()

execute_process(COMMAND git -C ${ROOT} rev-parse --short HEAD OUTPUT_VARIABLE BUILD_COMMIT
                OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
if(NOT BUILD_COMMIT)
  set(BUILD_COMMIT nogit)
endif()
string(TIMESTAMP BUILD_DATE "%Y%m%d")
file(CONFIGURE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/generated/build_version.h CONTENT
"#ifndef PIRATES_BUILD_VERSION_H
#define PIRATES_BUILD_VERSION_H
#define PIRATES_BUILD_DATE \"${BUILD_DATE}\"
#define PIRATES_BUILD_COMMIT \"${BUILD_COMMIT}\"
#define PIRATES_BUILD_ID \"${BUILD_DATE}-${BUILD_COMMIT}-linux\"
#define PIRATES_EXE_NAME \"pirates64\"
#define PIRATES_PRODUCT_NAME \"Sid Meier's Pirates! (Arch Linux)\"
#define PIRATES_VERSION_NUMBERS 1,0,2,0
#define PIRATES_VERSION_TEXT \"1, 0, 2, 0, (${BUILD_DATE}-${BUILD_COMMIT}-linux)\"
#endif
")

list(TRANSFORM GAME_SOURCES PREPEND ${ROOT}/)
add_executable(pirates64 ${GAME_SOURCES} ${ROOT}/src/platform/SdlHost.cpp)
target_include_directories(pirates64 PRIVATE ${ROOT}/src ${CMAKE_CURRENT_BINARY_DIR}/generated
  ${GAMEBRYO_INCLUDE_DIRS} ${CMAKE_CURRENT_LIST_DIR}/miles/include ${CMAKE_CURRENT_LIST_DIR}/bink/include)
target_compile_definitions(pirates64 PRIVATE PIRATES_BUGFIX PIRATES_MODERN)
target_compile_options(pirates64 PRIVATE -fno-rtti -fexceptions -Wno-everything -Werror=non-pod-varargs)
