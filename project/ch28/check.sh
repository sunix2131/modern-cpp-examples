#!/usr/bin/env bash
# «Подземелье», глава 28: одна команда проверяет всё перед коммитом.
#   сборка GCC и Clang с -Werror, тесты, ASan+UBSan, TSan, clang-tidy, демо-прогон.
# Запуск: ./check.sh   (из любого каталога)
set -euo pipefail
cd "$(dirname "$0")"
if [ -d /opt/cxx/bin ]; then
    export PATH="/opt/cxx/bin:$PATH"      # CMake 4, Ninja, clang++ и clang-tidy (глава 0)
fi

quiet() {   # выполнить молча; при ошибке — показать, что случилось
    local log
    if ! log="$("$@" 2>&1)"; then
        echo "$log" | tail -30
        echo "ПРОВАЛ: $*"
        exit 1
    fi
}

for preset in gcc clang asan tsan; do
    echo "== $preset: сборка и тесты"
    quiet cmake --preset "$preset"
    quiet cmake --build --preset "$preset"
    quiet ctest --preset "$preset"
done

echo "== демо-прогон под ASan"
(cd build/asan && quiet ./dungeon < ../../demo_input.txt)

echo "== clang-tidy"
for f in *.cpp; do
    [ "$f" = main.cpp ] && continue        # main импортирует модули — его проверяют компиляторы
    quiet clang-tidy --quiet "$f" -- -std=c++23 -I.
done

echo "Всё чисто."
