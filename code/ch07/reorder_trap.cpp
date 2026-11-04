// Члены инициализируются в порядке объявления, а не списка.
#include <print>

class Health {
public:
    explicit Health(int max) : max_{max}, current_{max_} {}   // current_ объявлен раньше!
    int current() const { return current_; }
private:
    int current_;   // инициализируется ПЕРВЫМ — из ещё пустого max_
    int max_;
};

int main() {
    Health hp{10};
    std::println("{}", hp.current());
}

// build: expect-warning no-run
