# Ловушки (dangling_string_view, format_compile_check) сюда не входят.
foreach(name string_view_basics span_basics format_tour custom_formatter print_to_file file_io
             getline_trap filesystem_tour from_chars split_words
             ex_predict ex_find_bug ex_find_bug_solution ex_parse_solution ex_slots_solution)
    add_executable(ch17_${name} ${name}.cpp)
endforeach()
