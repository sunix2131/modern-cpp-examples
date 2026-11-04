// Модуль-счётчик.
export module counter;

int calls = 0;                          // не экспортирована

int helper() {                          // не экспортирована
    return 100;
}

export int next() {
    ++calls;
    return calls * 10 + helper();
}

#define START 5
export constexpr int start = START;
