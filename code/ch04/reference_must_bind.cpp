// Ссылка обязана сразу на что-то ссылаться.
int main() {
    int& health;   // так нельзя: ссылка ни к чему не привязана
    return 0;
}

// build: expect-error
