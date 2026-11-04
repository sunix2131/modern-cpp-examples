# Сквозной проект «Подземелье», глава 26: ядро — модуль dungeon, монстры ходят по маршрутам-генераторам.
cmake_minimum_required(VERSION 3.30)
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")
project(dungeon LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_MODULE_STD ON)

option(DUNGEON_SANITIZE "Собрать с AddressSanitizer и UndefinedBehaviorSanitizer" OFF)
if(DUNGEON_SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address,undefined)
endif()
add_compile_options(-Wall -Wextra -pedantic)

find_package(Threads REQUIRED)

add_library(dungeon_core level.cpp hero.cpp game.cpp game_log.cpp monster.cpp save.cpp autosave.cpp patrol.cpp)
target_sources(dungeon_core PUBLIC FILE_SET CXX_MODULES FILES dungeon.cppm)
target_include_directories(dungeon_core PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})   # заголовки — только для ядра
target_link_libraries(dungeon_core PUBLIC Threads::Threads)

add_executable(dungeon main.cpp)
target_link_libraries(dungeon PRIVATE dungeon_core)
