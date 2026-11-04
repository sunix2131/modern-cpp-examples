# Ловушки (override_typo, abstract_error, no_virtual_dtor, ex_find_bug)
# сюда не входят.
foreach(name basic_inheritance no_virtual_trap virtual_dispatch abstract slicing ctor_order
             vtable_size ex_predict ex_find_bug_solution ex_traps_solution)
    add_executable(ch12_${name} ${name}.cpp)
endforeach()
