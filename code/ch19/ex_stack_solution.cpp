// Стопка (стек) для любого типа.
#include <optional>
#include <print>
#include <string>
#include <utility>
#include <vector>

template <typename T>
class Stack {
public:
    void push(T value) { items_.push_back(std::move(value)); }

    std::optional<T> pop() {                      // пустая стопка — пустой optional
        if (items_.empty()) {
            return std::nullopt;
        }
        T top = std::move(items_.back());
        items_.pop_back();
        return top;
    }

    const T* peek() const { return items_.empty() ? nullptr : &items_.back(); }
    std::size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }

private:
    std::vector<T> items_;
};

int main() {
    Stack<std::string> plates;
    plates.push("синяя");
    plates.push("красная");
    std::println("сверху: {}, всего {}", *plates.peek(), plates.size());
    while (auto p = plates.pop()) {
        std::print("{} ", *p);
    }
    std::println("| пусто? {}", plates.empty());

    Stack<int> undo;                               // тот же код — для чисел
    undo.push(3);
    int first = undo.pop().value_or(-1);           // порядок важен — отдельными строками (глава 15)
    int second = undo.pop().value_or(-1);
    std::println("{} {}", first, second);
}
