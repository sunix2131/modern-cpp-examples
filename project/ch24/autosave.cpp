// «Подземелье», глава 24: автосохранение в фоновом потоке.
#include "autosave.h"

#include <fstream>
#include <utility>

namespace dungeon {

AutoSaver::AutoSaver(std::filesystem::path path)
    : path_{std::move(path)},
      worker_{[this](std::stop_token stop) { run(stop); }} {}

void AutoSaver::request(std::string snapshot) {
    {
        std::lock_guard lock{mutex_};
        pending_ = std::move(snapshot);            // старый незаписанный снимок не нужен
    }
    bell_.notify_one();
}

int AutoSaver::saved() const {
    std::lock_guard lock{mutex_};
    return saved_;
}

void AutoSaver::run(std::stop_token stop) {
    while (true) {
        std::string snapshot;
        {
            std::unique_lock lock{mutex_};
            // Спим, пока нет снимка. Остановка тоже будит: тогда wait вернёт false.
            if (!bell_.wait(lock, stop, [this] { return pending_.has_value(); })) {
                return;                            // попросили остановиться, писать нечего
            }
            snapshot = std::move(*pending_);
            pending_.reset();
        }                                          // ключ отдан: пишем файл без замка
        std::ofstream{path_} << snapshot;
        std::lock_guard lock{mutex_};
        ++saved_;
    }
}

}  // namespace dungeon
