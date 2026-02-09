cmake_minimum_required(VERSION 4.0)
project(electronlines)

set(CMAKE_BUILD_TYPE Debug)

add_executable(main main.c)

find_package(SDL3 REQUIRED)

target_link_libraries(main PRIVATE
    SDL3::SDL3
    m
)
