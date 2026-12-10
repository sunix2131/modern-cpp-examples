# Модуль bestiary из трех разделов.
cmake_minimum_required(VERSION 3.30)
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")
project(ex_bestiary_solution LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_MODULE_STD ON)

add_library(bestiary)
target_sources(bestiary PUBLIC FILE_SET CXX_MODULES FILES
    bestiary.cppm bestiary-goblin.cppm bestiary-rat.cppm bestiary-bat.cppm)
target_compile_options(bestiary PRIVATE -Wall -Wextra -pedantic)

add_executable(main main.cpp)
target_link_libraries(main PRIVATE bestiary)
target_compile_options(main PRIVATE -Wall -Wextra -pedantic)
