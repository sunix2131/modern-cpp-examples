// «Подземелье», глава 28: автосохранение в фоновом потоке.
#include "autosave.h"

#include <fstream>
#include <utility>

namespace dungeon {

AutoSaver::AutoSaver(std::filesystem::path path)
    : path_{std::move(path)},
      worker_{[this](const std::stop_token& stop) { run(stop); }} {}

void AutoSaver::request(std::string snapshot) {
    {
        std::lock_guard lock{mutex_};
        pending_ = std::move(snapshot);            // старый незаписанный снимок не нужен
    }
    bell_.notify_one();
}

int AutoSaver::saved() const {
    return saved_.load();
}

void AutoSaver::run(const std::stop_token& stop) {
    while (true) {
        std::string snapshot;
        {
            std::unique_lock lock{mutex_};
            // Спим, пока нет снимка. Остановка тоже будит: тогда wait вернёт false.
            if (!bell_.wait(lock, stop, [this] { return pending_.has_value(); })) {
                return;                            // попросили остановиться, писать нечего
            }
            // wait вернул true, значит pending_ не пуст — но clang-tidy условие
            // из лямбды не видит. Ложное срабатывание: глушим одну строку.
            snapshot = std::move(*pending_);   // NOLINT(bugprone-unchecked-optional-access)
            pending_.reset();
        }                                          // ключ отдан: пишем файл без замка
        std::ofstream{path_} << snapshot;
        ++saved_;                                  // атомарно: без ключа
    }
}

}  // namespace dungeon
