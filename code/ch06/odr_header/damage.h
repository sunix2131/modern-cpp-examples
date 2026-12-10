// Определение обычной функции в заголовке.
#pragma once

int damage(int attack, int armor) {   // так нельзя: определение попадет в каждый .cpp
    return attack > armor ? attack - armor : 1;
}
