// Вне шаблона if constexpr не спасает от ошибок в «ненужной» ветке.
int main() {
    int hp = 5;
    if constexpr (sizeof(int) == 2) {
        return hp.size();                    // проверяется все равно: здесь нет шаблона
    }
    return hp;
}

// build: expect-error
