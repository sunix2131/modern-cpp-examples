#!/usr/bin/env bash
# Сколько стоит #include <print> и сколько — import std.
# Вывод зависит от машины, поэтому в build_all не сверяется.
# Запуск: code/ch23/timing.sh  (нужны g++-16 и clang++-23 с libc++)
set -euo pipefail

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
cd "$work"

cat >with_include.cpp <<'EOF'
#include <print>
#include <string>
#include <vector>
int main() { std::vector<std::string> v{"a", "b"}; std::println("{}", v); }
EOF
cat >with_import.cpp <<'EOF'
import std;
int main() { std::vector<std::string> v{"a", "b"}; std::println("{}", v); }
EOF

secs() {  # время выполнения команды в секундах
    local t0 t1
    t0=$(date +%s.%N); "$@" >/dev/null; t1=$(date +%s.%N)
    printf '%.2f' "$(echo "$t1 - $t0" | bc)"
}

lcxx_std="$(dirname "$(readlink -f "$(command -v clang++-23)")")/../share/libc++/v1/std.cppm"

echo "GCC 16:"
echo "  собрать модуль std (один раз):   $(secs g++-16 -std=c++23 -fmodules -fsearch-include-path -c bits/std.cc -o std.o) с"
echo "  с #include:                      $(secs g++-16 -std=c++23 -c with_include.cpp) с"
echo "  с import std:                    $(secs g++-16 -std=c++23 -fmodules -c with_import.cpp) с"

echo "Clang 23 + libc++:"
echo "  собрать модуль std (один раз):   $(secs clang++-23 -std=c++23 -stdlib=libc++ -Wno-reserved-module-identifier --precompile -o std.pcm "$lcxx_std") с"
echo "  с #include:                      $(secs clang++-23 -std=c++23 -stdlib=libc++ -c with_include.cpp) с"
echo "  с import std:                    $(secs clang++-23 -std=c++23 -stdlib=libc++ -fmodule-file=std=std.pcm -c with_import.cpp) с"
