# Примеры без предупреждений. Ловушки (reference_must_bind, const_ref_error,
# null_deref, const_pointers_error, return_local_ref, return_local_ptr, ex_const)
# сюда не входят.
foreach(name by_value by_reference addresses reference_alias const_ref pointers
             const_pointers declaration_trap optional_target return_value
             const_ref_temporary auto_drops_ref
             ex_predict ex_swap_bug ex_spend_solution ex_potion_solution)
    add_executable(ch04_${name} ${name}.cpp)
endforeach()
