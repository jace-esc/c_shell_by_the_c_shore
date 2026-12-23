cmake_minimum_required(VERSION 3.16)
project(shore C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(shore
    src/utils.c
)

target_include_directories(shore PRIVATE include)

target_compile_options(shore PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)