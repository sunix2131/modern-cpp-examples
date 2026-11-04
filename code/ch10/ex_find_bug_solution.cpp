// Старый хозяин должен «забыть» ресурс.
#include <print>
#include <utility>

class Lantern {
public:
    explicit Lantern(int oil) : oil_{new int{oil}} {}
    ~Lantern() { delete oil_; }                     // delete nullptr — безопасно
    Lantern(const Lantern&) = delete;
    Lantern& operator=(const Lantern&) = delete;

    Lantern(Lantern&& other) noexcept : oil_{std::exchange(other.oil_, nullptr)} {}
    Lantern& operator=(Lantern&& other) noexcept {
        if (this != &other) {
            delete oil_;
            oil_ = std::exchange(other.oil_, nullptr);
        }
        return *this;
    }

    int oil() const { return oil_ ? *oil_ : 0; }

private:
    int* oil_;
};

int main() {
    Lantern old{40};
    Lantern fresh = std::move(old);
    std::println("масла: {}, у старого: {}", fresh.oil(), old.oil());
    Lantern spare{5};
    spare = std::move(fresh);
    std::println("запасной: {}, fresh: {}", spare.oil(), fresh.oil());
}
