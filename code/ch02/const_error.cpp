// const нельзя изменить.
int main() {
    const int max_lives = 3;
    max_lives = 4;  // так нельзя: max_lives — константа
    return max_lives;
}

// build: expect-error
