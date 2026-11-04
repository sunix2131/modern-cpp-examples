// Фигурные скобки не дают молча потерять данные.
int main() {
    double price = 3.99;
    int coins{price};  // так нельзя: дробная часть потеряется — это сужение
    return coins;
}

// build: expect-diagnostic
