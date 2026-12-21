# macOS: libvkd3d-shader.a -> one relocatable object whose only global symbols are the vkd3d_shader_* API (what
# "gcc -r" and "objcopy --keep-global-symbol" do in linux/d3dx/CMakeLists.txt).
#   cmake -DARCHIVE=<libvkd3d-shader.a> -DOUT=<object> -DEXPORTS=<scratch file> -DARCH=<arm64> -DMIN=<12.0> -P link_vkd3d_macos.cmake
# (clang drives ld64 here so that the platform version is passed.)
execute_process(COMMAND xcrun clang -arch ${ARCH} -mmacosx-version-min=${MIN} -nostdlib -r -Wl,-all_load ${ARCHIVE}
                -o ${OUT}.tmp.o RESULT_VARIABLE result)
if(result)
  message(FATAL_ERROR "clang -r failed")
endif()
execute_process(COMMAND xcrun nm -g -U -j ${OUT}.tmp.o OUTPUT_VARIABLE symbols RESULT_VARIABLE result)
if(result)
  message(FATAL_ERROR "nm failed")
endif()
string(REGEX MATCHALL "(^|\n)_vkd3d_shader_[A-Za-z0-9_]*" api "${symbols}")
list(TRANSFORM api STRIP)
list(JOIN api "\n" api_text)
file(WRITE ${EXPORTS} "${api_text}\n")
execute_process(COMMAND xcrun nmedit -s ${EXPORTS} ${OUT}.tmp.o -o ${OUT} RESULT_VARIABLE result)
if(result)
  message(FATAL_ERROR "nmedit failed")
endif()
file(REMOVE ${OUT}.tmp.o)
