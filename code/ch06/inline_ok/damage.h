// inline разрешает одинаковые определения в разных единицах трансляции.
#pragma once

inline int damage(int attack, int armor) {
    return attack > armor ? attack - armor : 1;
}

inline int total_hits = 0;   // inline-переменная (C++17): одна на всю программу
