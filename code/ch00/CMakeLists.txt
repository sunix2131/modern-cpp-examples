# Примеры, которые должны собираться без предупреждений.
# Файлы-«ловушки» (assign_in_if.cpp, vla.cpp) сюда намеренно не входят.
foreach(name hello check_setup range_for ex_predict which_standard)
    add_executable(ch00_${name} ${name}.cpp)
endforeach()

# Самостоятельный мини-проект из раздела про CMake.
add_subdirectory(hello_cmake)
