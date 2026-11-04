# Ловушки (coroutine_dangling_ref, ex_find_bug) сюда не входят —
# их проверяет scripts/build_all.sh.
foreach(name generator_basic infinite_generator generator_ranges patrol tiny_generator
             ex_predict ex_find_bug_solution ex_turns_solution ex_spiral_solution)
    add_executable(ch26_${name} ${name}.cpp)
endforeach()
