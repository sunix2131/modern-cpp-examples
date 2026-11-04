// Самодельный генератор. Так примерно устроен std::generator.
#include <coroutine>
#include <exception>
#include <optional>
#include <print>
#include <utility>

class Countdown {
public:
    struct promise_type {                   // «пульт» корутины: компилятор ищет его по имени
        int current = 0;

        Countdown get_return_object() {
            return Countdown{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        std::suspend_always initial_suspend() noexcept { return {}; }   // не начинать сразу
        std::suspend_always final_suspend() noexcept { return {}; }     // в конце — замереть
        std::suspend_always yield_value(int value) noexcept {           // co_yield value
            current = value;
            return {};                      // и уснуть
        }
        void return_void() noexcept {}
        void unhandled_exception() { std::terminate(); }
    };

    explicit Countdown(std::coroutine_handle<promise_type> h) : handle_{h} {}
    Countdown(Countdown&& other) noexcept : handle_{std::exchange(other.handle_, {})} {}
    Countdown(const Countdown&) = delete;
    ~Countdown() {
        if (handle_) {
            handle_.destroy();              // кадр корутины живёт в куче — убрать за собой
        }
    }

    std::optional<int> next() {             // разбудить корутину до следующего co_yield
        handle_.resume();
        if (handle_.done()) {
            return std::nullopt;
        }
        return handle_.promise().current;
    }

private:
    std::coroutine_handle<promise_type> handle_;
};

Countdown countdown(int from) {
    for (int i = from; i > 0; --i) {
        co_yield i;
    }
}

int main() {
    Countdown c = countdown(3);
    while (std::optional<int> n = c.next()) {
        std::print("{}... ", *n);
    }
    std::println("пуск!");
}

// build: sanitize=address,undefined
