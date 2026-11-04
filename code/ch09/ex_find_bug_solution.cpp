// Правило нуля — и ошибаться негде.
#include <print>
#include <vector>

class Quiver {
public:
    explicit Quiver(int arrows) : arrows_(arrows) {}
    int count() const { return static_cast<int>(arrows_.size()); }

private:
    std::vector<int> arrows_;
};

int main() {
    Quiver hunter{10};
    Quiver archer{3};
    archer = hunter;
    std::println("у лучника {} стрел", archer.count());
}
