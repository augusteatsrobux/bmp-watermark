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

include(CTest)

if(BUILD_TESTING)
    add_executable(test_watermark
        tests/test_watermark.cpp
        src/bmp.cpp
        src/watermark.cpp
    )

    target_include_directories(test_watermark PRIVATE include)

    target_compile_options(test_watermark PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    add_test(NAME watermark_test COMMAND test_watermark)

    set_tests_properties(watermark_test PROPERTIES
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    )
endif()
