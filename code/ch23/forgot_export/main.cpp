import dice;

int main() {
    return dice::roll(6, 42);           // ошибка: dice::roll не экспортирована
}
