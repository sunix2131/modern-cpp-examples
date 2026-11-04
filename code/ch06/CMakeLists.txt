# Примеры из нескольких файлов. Ловушки (guard_missing, odr_header,
# name_clash, using_namespace_trap, not_self_contained) сюда не входят.
add_executable(ch06_split split/main.cpp split/level.cpp)
add_executable(ch06_inline_ok inline_ok/main.cpp inline_ok/combat.cpp)
add_executable(ch06_name_clash_fixed name_clash_fixed/main.cpp name_clash_fixed/map_draw.cpp
                                     name_clash_fixed/ui_draw.cpp)
add_executable(ch06_anon_namespace anon_namespace/main.cpp anon_namespace/loot.cpp)
add_executable(ch06_namespaces namespaces.cpp)
add_executable(ch06_ex_single_file ex_single_file.cpp)
add_executable(ch06_ex_split_solution ex_split_solution/main.cpp ex_split_solution/heal.cpp)
add_subdirectory(cmake_lib)
