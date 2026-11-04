cmake_minimum_required(VERSION 3.25)
project(dungeon_split LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Библиотека: всё, кроме main.
add_library(dungeon_core level.cpp hero.cpp)
target_include_directories(dungeon_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(dungeon_core PRIVATE -Wall -Wextra -pedantic)

# Программа: main.cpp + библиотека.
add_executable(game main.cpp)
target_link_libraries(game PRIVATE dungeon_core)
target_compile_options(game PRIVATE -Wall -Wextra -pedantic)
