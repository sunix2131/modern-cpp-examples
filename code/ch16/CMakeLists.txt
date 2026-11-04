# Ловушки (dangling_view, dangling_lambda_view, ex_find_bug) сюда не входят.
foreach(name views_pipeline laziness_trace iota_take window_vs_copy more_views enumerate_zip chunk_by
             ranges_to ex_predict ex_find_bug_solution ex_top_solution ex_rewrite_solution)
    add_executable(ch16_${name} ${name}.cpp)
endforeach()
