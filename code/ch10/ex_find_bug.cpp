// Перемещение написали, но программа падает.
#include <print>
#include <utility>

class Lantern {
public:
    explicit Lantern(int oil) : oil_{new int{oil}} {}
    ~Lantern() { delete oil_; }
    Lantern(const Lantern&) = delete;
    Lantern& operator=(const Lantern&) = delete;

    Lantern(Lantern&& other) : oil_{other.oil_} {}

    int oil() const { return oil_ ? *oil_ : 0; }

private:
    int* oil_;
};

int main() {
    Lantern old{40};
    Lantern fresh = std::move(old);
    std::println("масла: {}", fresh.oil());
}

// build: expect-sanitizer=address:double-free
