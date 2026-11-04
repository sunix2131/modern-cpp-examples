// Попытки обойти const.
int main() {
    int hp = 10;
    int gold = 25;
    const int* look = &hp;
    *look = 5;           // так нельзя: значение заперто
    int* const fixed = &hp;
    fixed = &gold;       // так нельзя: заперт сам указатель
    return 0;
}

// build: expect-error
