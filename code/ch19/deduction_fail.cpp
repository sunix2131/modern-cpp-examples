// T не может быть сразу int и double.
template <typename T>
T larger(T a, T b) {
    return a < b ? b : a;
}

int main() {
    return static_cast<int>(larger(1, 2.0));   // int или double?
}

// build: expect-error
