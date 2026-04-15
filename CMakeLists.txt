cmake_minimum_required(VERSION 3.20)
project(hft_engine LANGUAGES CXX VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_compile_options(-Wall -Wextra -Wpedantic -O2)

include_directories(include)

add_executable(hft_engine
    src/main.cpp
    src/order_book.cpp
    src/matching_engine.cpp
)
