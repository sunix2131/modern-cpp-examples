// Ловушка: два потока увеличивают один счетчик без защиты — гонка данных.
#include <print>
#include <thread>

int main() {
    int gold = 0;
    auto collect = [&gold] {
        for (int i = 0; i < 1'000'000; ++i) {
            ++gold;                         // прочитать, прибавить, записать — три шага
        }
    };
    {
        std::jthread a{collect};
        std::jthread b{collect};
    }
    std::println("золото: {} (ожидали 2000000)", gold);
}

// build: expect-sanitizer=thread:data_race
