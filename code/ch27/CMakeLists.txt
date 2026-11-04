# Сюда входят только примеры C++23, которые собирают оба компилятора.
# Ловушки, stacktrace (нужен -lstdc++exp) и примеры C++26 (рефлексия и контракты —
# только GCC, свои флаги) проверяет scripts/build_all.sh.
foreach(name mdspan_map multi_subscript deducing_this recursive_lambda flat_map small_things
             ex_predict ex_find_bug ex_find_bug_solution ex_neighbours_solution)
    add_executable(ch27_${name} ${name}.cpp)
endforeach()
