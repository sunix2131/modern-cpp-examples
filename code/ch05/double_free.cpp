// Вернуть одно и то же место дважды.
int main() {
    int* gold = new int{100};
    delete gold;
    delete gold;   // так нельзя: второй раз возвращаем то, что уже не наше
}

// build: expect-sanitizer=address:double-free
