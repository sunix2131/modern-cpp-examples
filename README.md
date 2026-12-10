# Примеры к книге «Современный C++ с нуля»

Код к книге о современном C++ (C++20 и C++23): от установки компилятора до модулей, многопоточности и корутин.

- `code/chNN/` — примеры главы NN. Подпись «Файл: code/chNN/имя.cpp» под листингом в книге указывает на файл отсюда. Рядом с примером лежит `имя.expected` — вывод программы, приведенный в книге.
- `project/chNN/` — сквозной проект «Подземелье» в том виде, в каком он получается к концу главы NN. Итоговая версия — `project/ch28/`: модули, тесты (`ctest`), пресеты CMake.

## Компиляторы

Примеры проверены GCC 16 и Clang 23 с флагами `-std=c++23 -Wall -Wextra -pedantic -Werror`. Примеры «ловушек» нарочно ошибочны: они не собираются, падают или ловятся санитайзером. Что ожидать от такого примера, написано строкой `// build: ...` в конце файла. Главы 23–28 используют модули (CMake 4 и Ninja; GCC с libstdc++, Clang с libc++).

Минимум для первых глав: GCC 14, Clang 18, Apple Clang 17 или Visual Studio 2022 версии 17.7.

## Как собрать пример

```bash
g++ -std=c++23 -Wall -Wextra -pedantic code/ch01/cout.cpp -o cout && ./cout
clang++ -std=c++23 -Wall -Wextra -pedantic code/ch01/cout.cpp -o cout && ./cout
```

Все примеры одной командой:

```bash
cmake -S code -B build -DCMAKE_CXX_COMPILER=g++
cmake --build build
```

Проект «Подземелье» (итоговая версия):

```bash
cmake -S project/ch28 -B build-game -G Ninja
cmake --build build-game
ctest --test-dir build-game
```

## Лицензия

Код распространяется по лицензии MIT, см. файл `LICENSE`.
