# build: expect-error
# Имя без export не видно тем, кто делает import.
cmake_minimum_required(VERSION 3.30)
project(forgot_export LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(dice)
target_sources(dice PUBLIC FILE_SET CXX_MODULES FILES dice.cppm)

add_executable(main main.cpp)
target_link_libraries(main PRIVATE dice)
