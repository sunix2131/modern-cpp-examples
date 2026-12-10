# Самая маленькая программа с import std.
cmake_minimum_required(VERSION 3.30)

# import std в CMake 4.x все еще «экспериментальный»: этот ключ — подтверждение,
# что мы понимаем риск. Значение зависит от версии CMake (см. Help/dev/experimental.rst).
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")

project(hello_module LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_MODULE_STD ON)          # собрать модуль std и разрешить import std

add_executable(main main.cpp)
target_compile_options(main PRIVATE -Wall -Wextra -pedantic)
