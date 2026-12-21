# Bink for the game: include/bink.h on FFmpeg (built with the Bink demuxer and decoders only). The sound is played
# by linux/miles' mixer (miles/src/miles_pcm.h), so whatever links bink links miles too; SDL3 is for the clock.
# bink.cpp does not get win_compat: FFmpeg's headers and the forced Windows ones are best kept apart, and nothing
# in it needs Windows' types.
add_library(bink STATIC bink.cpp)
target_include_directories(bink PUBLIC include)
target_include_directories(bink PRIVATE ../miles/src)
target_include_directories(bink SYSTEM PRIVATE ${FFMPEG_PREFIX}/include ${SDL3_PREFIX}/include)
target_compile_options(bink PRIVATE -Wall -Wextra)
# Static FFmpeg, so whatever links bink has to link these too, in this order.
# (The prefixes and the library lists are set by common.cmake, or by the macOS build's CMake before it.)
target_link_libraries(bink PUBLIC ${FFMPEG_LIBRARIES} ${SDL3_LIBRARY} pthread m)
if(NOT APPLE)
  target_link_libraries(bink PUBLIC atomic)
endif()

# build/<dir>/bink/bink_test <game folder>: plays the game's movies and checks the picture, and the sound in the
# mixer's output.
add_executable(bink_test test/bink_test.cpp)
target_include_directories(bink_test PRIVATE ../miles/include ../miles/src)
target_include_directories(bink_test SYSTEM PRIVATE ${FFMPEG_PREFIX}/include ${SDL3_PREFIX}/include)
target_compile_options(bink_test PRIVATE -Wall -Wextra)
target_link_libraries(bink_test PRIVATE bink miles)
