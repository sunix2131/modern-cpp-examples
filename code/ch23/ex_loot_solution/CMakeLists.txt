# Модуль loot.
cmake_minimum_required(VERSION 3.30)
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")
project(ex_loot_solution LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_MODULE_STD ON)

add_library(loot)
target_sources(loot PUBLIC FILE_SET CXX_MODULES FILES loot.cppm PRIVATE loot.cpp)
target_compile_options(loot PRIVATE -Wall -Wextra -pedantic)

add_executable(main main.cpp)
target_link_libraries(main PRIVATE loot)
target_compile_options(main PRIVATE -Wall -Wextra -pedantic)
