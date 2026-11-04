// unique_ptr нельзя скопировать — хозяин может быть только один.
#include <memory>

int main() {
    std::unique_ptr<int> key = std::make_unique<int>(7);
    std::unique_ptr<int> spare = key;      // так нельзя: второй ключ не выдаётся
    return *spare;
}

// build: expect-error
