# Примеры, которые должны собираться без предупреждений.
# «Ловушки» (missing_semicolon.cpp, printn_typo.cpp, link_missing/, link_twice/,
# link_typo/) сюда намеренно не входят.
foreach(name hello include_is_paste glue exit_code print_values cout ex_predict)
    add_executable(ch01_${name} ${name}.cpp)
endforeach()

add_executable(ch01_link_ok link_ok/main.cpp link_ok/greet.cpp)
