// Ограничение одного метода шаблона класса: есть, только если тип позволяет.
#include <concepts>
#include <format>
#include <print>
#include <vector>

template <std::copyable T>
class Bag {
public:
    void add(const T& item) { items_.push_back(item); }
    std::size_t size() const { return items_.size(); }

    T total() const requires requires(T a, T b) { a + b; } {   // только если T умеет +
        T sum{};
        for (const T& item : items_) {
            sum = sum + item;
        }
        return sum;
    }

private:
    std::vector<T> items_;
};

struct Key {
    char shape = 'o';
};

template <typename T>
concept HasTotal = requires(const T& bag) { bag.total(); };

int main() {
    Bag<int> coins;
    coins.add(5);
    coins.add(20);
    std::println("монет: {}, сумма: {}", coins.size(), coins.total());

    Bag<Key> keys;                          // Bag<Key> существует…
    keys.add(Key{'x'});
    std::println("ключей: {}", keys.size());
    std::println("у Bag<int> есть total? {}, у Bag<Key>? {}", HasTotal<Bag<int>>, HasTotal<Bag<Key>>);
}
