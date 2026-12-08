cmake_minimum_required(VERSION 3.27)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(
    watermark
)

add_subdirectory(bin)
add_subdirectory(lib)

enable_testing()

add_subdirectory(tests)