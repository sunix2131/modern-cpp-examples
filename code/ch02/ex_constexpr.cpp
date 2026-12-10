// Какая из строк не соберется и почему?
int main() {
    constexpr int a = 5;
    constexpr int b = a * 2;
    int c = 3;
    const int d = c + b;
    constexpr int e = c + 1;
    return a + b + d + e;
}

// build: expect-error
