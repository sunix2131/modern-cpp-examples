# build: expect-error
# Упражнение «Найди ошибку».
cmake_minimum_required(VERSION 3.30)
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")
project(ex_find_bug LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_MODULE_STD ON)

add_library(units)
target_sources(units PUBLIC FILE_SET CXX_MODULES FILES hero.cppm monster.cppm)

add_executable(main main.cpp)
target_link_libraries(main PRIVATE units)
