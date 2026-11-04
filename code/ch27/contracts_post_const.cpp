// Ловушка: параметр, который упоминает post, обязан быть const.
int heal(int hp, int amount)
    post(result : result >= hp)             // hp можно поменять в теле — проверка соврёт
{
    return hp + amount;
}

int main() {
    return heal(5, 3) > 0 ? 0 : 1;
}

// build: gcc-only std=c++26 link=-lstdc++exp expect-error
