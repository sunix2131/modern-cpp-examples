// «Подземелье», глава 28: маршруты патрулей — корутины, которые выдают шаги.
// std::generator есть в libstdc++ (GCC), но ещё нет в libc++, с которой Clang
// собирает модули проекта (глава 23). Поэтому здесь свой маленький тип,
// устроенный так же, как Countdown из раздела 26.3.
#pragma once

#include "position.h"

#include <coroutine>
#include <exception>
#include <utility>

namespace dungeon {

// Маршрут: next() будит корутину до следующего co_yield и отдаёт шаг.
class Route {
public:
    struct promise_type {
        Offset step{};

        Route get_return_object() { return Route{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }   // не начинать до первого next()
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(Offset d) noexcept {             // co_yield d
            step = d;
            return {};
        }
        void return_void() noexcept {}
        void unhandled_exception() { std::terminate(); }
    };

    Route() = default;                                 // пустой маршрут — стоять на месте
    Route(Route&& other) noexcept : handle_{std::exchange(other.handle_, {})} {}
    Route& operator=(Route&& other) noexcept {
        std::swap(handle_, other.handle_);             // старый кадр уничтожит other
        return *this;
    }
    ~Route() {
        if (handle_) {
            handle_.destroy();                         // кадр корутины живёт в куче
        }
    }

    Offset next() {                                    // {0, 0} — маршрута нет или он кончился
        if (!handle_ || handle_.done()) {
            return {};
        }
        handle_.resume();
        return handle_.done() ? Offset{} : handle_.promise().step;
    }

private:
    explicit Route(std::coroutine_handle<promise_type> h) : handle_{h} {}
    std::coroutine_handle<promise_type> handle_;
};

// steps шагов в направлении dir, потом столько же обратно — и так без конца.
Route back_and_forth(Offset dir, int steps);

}  // namespace dungeon
