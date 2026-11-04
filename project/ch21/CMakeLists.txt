# Сквозной проект «Подземелье», глава 21: библиотека dungeon_core + программа.
cmake_minimum_required(VERSION 3.25)
project(dungeon LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(DUNGEON_SANITIZE "Собрать с AddressSanitizer и UndefinedBehaviorSanitizer" OFF)
if(DUNGEON_SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address,undefined)
endif()
add_compile_options(-Wall -Wextra -pedantic)

add_library(dungeon_core level.cpp hero.cpp game.cpp game_log.cpp monster.cpp save.cpp)
target_include_directories(dungeon_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(dungeon main.cpp)
target_link_libraries(dungeon PRIVATE dungeon_core)
