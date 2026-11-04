// volatile не синхронизирует потоки.
#include <atomic>
#include <future>
#include <print>
#include <thread>

int main() {
    // Способ 1: флажок-атомик (seq_cst по умолчанию — это и release, и acquire).
    std::atomic<bool> done{false};
    int result = 0;
    std::jthread worker{[&] {
        result = 42;
        done = true;
        done.notify_one();                  // без notify wait может проспать вечно
    }};
    done.wait(false);                       // спать, пока флажок опущен
    std::println("атомик: {}", result);

    // Способ 2: результат едет в future — ни флажков, ни общих переменных.
    std::future<int> answer = std::async(std::launch::async, [] { return 42; });
    std::println("future: {}", answer.get());
}

// build: sanitize=thread
