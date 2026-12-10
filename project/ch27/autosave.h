// «Подземелье», глава 27: автосохранение в фоновом потоке.
// Главный поток только кладет снимок и звонит в колокольчик — это быстро.
// Медленную запись в файл делает отдельный поток.
#pragma once

#include <atomic>
#include <condition_variable>
#include <filesystem>
#include <mutex>
#include <optional>
#include <stop_token>
#include <string>
#include <thread>

namespace dungeon {

class AutoSaver {
public:
    explicit AutoSaver(std::filesystem::path path);

    AutoSaver(const AutoSaver&) = delete;          // поток со ссылкой на this — не копировать
    AutoSaver& operator=(const AutoSaver&) = delete;

    void request(std::string snapshot);            // отдать свежий снимок на запись
    int saved() const;                             // сколько раз файл уже записан

private:
    void run(std::stop_token stop);                // тело фонового потока

    std::filesystem::path path_;
    std::mutex mutex_;                             // защищает pending_
    std::condition_variable_any bell_;             // _any — умеет ждать вместе со stop_token
    std::optional<std::string> pending_;           // последний еще не записанный снимок
    std::atomic<int> saved_{0};                    // глава 25: счетчику мьютекс не нужен
    std::jthread worker_;                          // последним: стартует, когда все выше готово,
                                                   // и уничтожается первым (stop + join)
};

}  // namespace dungeon
