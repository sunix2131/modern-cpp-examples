# Ловушки (concept_error_before, concept_error_after) сюда не входят.
foreach(name concepts_std abbreviated requires_clause drawable_concept overload_by_concept
             syntax_only_trap member_requires ex_predict ex_find_bug ex_find_bug_solution ex_priced_solution)
    add_executable(ch20_${name} ${name}.cpp)
endforeach()
