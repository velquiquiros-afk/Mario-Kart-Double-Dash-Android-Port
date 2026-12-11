cmake_minimum_required(VERSION 3.18.1)
project(MarioKartDD)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

include_directories(${CMAKE_SOURCE_DIR})
if(EXISTS "${CMAKE_SOURCE_DIR}/src_recomp")
    include_directories(${CMAKE_SOURCE_DIR}/src_recomp)
endif()
if(EXISTS "${CMAKE_SOURCE_DIR}/src_recomp/generated")
    include_directories(${CMAKE_SOURCE_DIR}/src_recomp/generated)
endif()

file(GLOB ROOT_SOURCES "${CMAKE_SOURCE_DIR}/*.c" "${CMAKE_SOURCE_DIR}/*.cpp")
file(GLOB_RECURSE SUB_SOURCES "${CMAKE_SOURCE_DIR}/src_recomp/*.c" "${CMAKE_SOURCE_DIR}/src_recomp/*.cpp")

set(ALL_SOURCES ${ROOT_SOURCES} ${SUB_SOURCES})

add_library(main SHARED ${ALL_SOURCES})

find_library(log-lib log)
find_library(android-lib android)

target_link_libraries(main
    ${log-lib}
    ${android-lib}
    EGL
    GLESv3
)
