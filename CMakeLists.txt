cmake_minimum_required(VERSION 3.22.1)
project(mkdd_recomp C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2 -w")

file(GLOB RECOMP_CHUNKS "${CMAKE_SOURCE_DIR}/../../../../src_recomp/generated/chunks/*.c")

add_library(main SHARED
    android_main.cpp
    ${CMAKE_SOURCE_DIR}/../../../../runtime/cpu/cpu.c
    ${CMAKE_SOURCE_DIR}/../../../../src_recomp/generated/generated.c
    ${RECOMP_CHUNKS}
)

target_include_directories(main PRIVATE
    ${CMAKE_SOURCE_DIR}/../../../../runtime
    ${CMAKE_SOURCE_DIR}/../../../../src_recomp/generated
)

find_library(android-lib android)
find_library(log-lib log)
find_library(gles3-lib GLESv3)
find_library(egl-lib EGL)

target_link_libraries(main ${android-lib} ${log-lib} ${gles3-lib} ${egl-lib})
