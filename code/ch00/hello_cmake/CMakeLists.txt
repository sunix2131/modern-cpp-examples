cmake_minimum_required(VERSION 3.25)
project(hello LANGUAGES CXX)

add_executable(hello main.cpp)
target_compile_features(hello PRIVATE cxx_std_23)
set_target_properties(hello PROPERTIES CXX_EXTENSIONS OFF)

if(MSVC)
    target_compile_options(hello PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(hello PRIVATE -Wall -Wextra -pedantic)
endif()
