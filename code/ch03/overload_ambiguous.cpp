// Компилятор не может выбрать между двумя перегрузками.
void describe(long value);
void describe(double value);

int main() {
    describe(42);  // так нельзя: int одинаково «далёк» и от long, и от double
}

// build: expect-error
