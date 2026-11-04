# Сквозной проект «Подземелье», глава 5: сборка с санитайзерами по желанию.
#   cmake -S . -B build -DDUNGEON_SANITIZE=ON && cmake --build build
cmake_minimum_required(VERSION 3.25)
project(dungeon LANGUAGES CXX)

option(DUNGEON_SANITIZE "Собрать с AddressSanitizer и UndefinedBehaviorSanitizer" OFF)

add_executable(dungeon main.cpp)
target_compile_features(dungeon PRIVATE cxx_std_23)
set_target_properties(dungeon PROPERTIES CXX_EXTENSIONS OFF)
target_compile_options(dungeon PRIVATE -Wall -Wextra -pedantic)

if(DUNGEON_SANITIZE)
    target_compile_options(dungeon PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer -g)
    target_link_options(dungeon PRIVATE -fsanitize=address,undefined)
endif()
