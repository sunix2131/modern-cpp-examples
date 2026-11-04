# Примеры без предупреждений. «Ловушки» (uninit, overflow, ub_optimizer,
# narrowing, sign_compare, const_error, ex_constexpr) сюда не входят.
foreach(name variables sizes bits odometer floats int_division char_is_number
             silent_cut cmp_less auto_deduce const_constexpr ex_predict ex_average)
    add_executable(ch02_${name} ${name}.cpp)
endforeach()
