cmake_minimum_required(VERSION 3.24)

project(bmp_watermark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(watermark
    src/main.cpp
    src/bmp.cpp
    src/watermark.cpp
)

target_include_directories(watermark PRIVATE include)

target_compile_options(watermark PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
