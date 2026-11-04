# Решение «Найди ошибку».
cmake_minimum_required(VERSION 3.30)
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")
project(ex_find_bug_solution LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_MODULE_STD ON)

add_library(units)
target_sources(units PUBLIC FILE_SET CXX_MODULES FILES hero.cppm monster.cppm combat.cppm)
target_compile_options(units PRIVATE -Wall -Wextra -pedantic)

add_executable(main main.cpp)
target_link_libraries(main PRIVATE units)
target_compile_options(main PRIVATE -Wall -Wextra -pedantic)
