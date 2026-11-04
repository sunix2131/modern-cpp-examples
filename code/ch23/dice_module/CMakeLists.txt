# Свой модуль dice — интерфейс (.cppm) и реализация (.cpp).
cmake_minimum_required(VERSION 3.30)
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")
project(dice_module LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_MODULE_STD ON)

add_library(dice)
target_sources(dice
    PUBLIC FILE_SET CXX_MODULES FILES dice.cppm   # интерфейс: из него соберётся BMI
    PRIVATE dice.cpp)                             # реализация: обычный объектный файл
target_compile_options(dice PRIVATE -Wall -Wextra -pedantic)

add_executable(main main.cpp)
target_link_libraries(main PRIVATE dice)
target_compile_options(main PRIVATE -Wall -Wextra -pedantic)
