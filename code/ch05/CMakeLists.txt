# Примеры без ошибок. Ловушки с санитайзерами и падениями
# (use_after_scope, use_after_free, double_free, leak, out_of_bounds,
# big_on_stack, crash_for_gdb, ex_last_bug) сюда не входят.
foreach(name lifetime memory_map heap_old_way big_on_heap alignment
             ex_predict ex_last_fixed)
    add_executable(ch05_${name} ${name}.cpp)
endforeach()
