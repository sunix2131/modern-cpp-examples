# Ловушки (relaxed_flag, check_then_act, ex_find_bug) сюда не входят —
# их проверяет scripts/build_all.sh.
find_package(Threads REQUIRED)
foreach(name atomic_counter atomic_ops cas_claim cas_max release_acquire relaxed_counter
             atomic_wait is_lock_free ex_predict ex_find_bug_solution ex_spinlock_solution
             ex_volatile_solution)
    add_executable(ch25_${name} ${name}.cpp)
    target_link_libraries(ch25_${name} PRIVATE Threads::Threads)
endforeach()
# Большой atomic<Big> без инструкции процессора: Clang зовет функции из libatomic.
target_link_libraries(ch25_is_lock_free PRIVATE atomic)
