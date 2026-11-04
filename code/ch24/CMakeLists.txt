# Ловушки (race, deadlock, forgot_join, ref_copy_error, dangling_thread,
# ex_find_bug) сюда не входят — их проверяет scripts/build_all.sh.
find_package(Threads REQUIRED)
foreach(name thread_hello jthread_stop mutex_fix scoped_lock condvar async_future latch
             ref_args cout_mixed ex_predict ex_find_bug_solution ex_parallel_sum_solution
             ex_modernize_solution)
    add_executable(ch24_${name} ${name}.cpp)
    target_link_libraries(ch24_${name} PRIVATE Threads::Threads)
endforeach()
