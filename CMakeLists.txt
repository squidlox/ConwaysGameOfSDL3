cmake_minimum_required(VERSION 4.2)
project(ConwaysGameOfSDL3)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ConwaysGameOfSDL3 main.cpp Globals.h
        Logic.cpp
        Display.cpp
)

# 1. Find the SDL3 package on your system
find_package(SDL3 REQUIRED)

# 2. Link the SDL3 library to your executable
target_link_libraries(ConwaysGameOfSDL3 PRIVATE SDL3::SDL3)