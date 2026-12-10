// Тело шаблона в .cpp — компоновщик не найдет нужную версию.
#include "util.h"

#include <print>

int main() {
    std::println("{}", clamp_to(15, 0, 10));
}

// build: expect-error
