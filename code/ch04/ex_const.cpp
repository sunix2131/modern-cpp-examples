// Найди все строки с ошибками.
int main() {
    int hp = 10;
    int gold = 5;
    const int max_hp = 20;

    const int& view = hp;       // строка A
    int& alias = max_hp;        // строка B
    const int* p1 = &max_hp;    // строка C
    int* p2 = &max_hp;          // строка D
    int* const p3 = &hp;        // строка E
    p3 = &gold;                 // строка F
    hp = view + 1;              // строка G
    return hp + *p1 + *p2;
}

// build: expect-error
