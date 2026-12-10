// Операции атомика: что каждая делает и что возвращает.
#include <atomic>
#include <print>

int main() {
    std::atomic<int> hp{10};

    hp.store(8);                                     // записать
    std::println("load: {}", hp.load());             // прочитать: 8

    int before = hp.fetch_add(5);                    // прибавить; вернет СТАРОЕ значение
    std::println("fetch_add(5): было {}, стало {}", before, hp.load());

    int old = hp.exchange(1);                        // записать новое, вернуть старое
    std::println("exchange(1): было {}, стало {}", old, hp.load());

    int expected = 1;
    bool ok = hp.compare_exchange_strong(expected, 20);   // «если там 1 — положи 20»
    std::println("CAS 1->20: {}, стало {}", ok, hp.load());

    expected = 1;
    ok = hp.compare_exchange_strong(expected, 30);        // там уже 20 — не выйдет
    std::println("CAS 1->30: {}, в expected теперь {}", ok, expected);
}
