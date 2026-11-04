// Сырой указатель из get() пережил владельца.
#include <memory>
#include <print>

int main() {
    auto torch = std::make_unique<int>(10);
    int* peek = torch.get();          // просто «посмотреть»…
    torch.reset();                    // …но хозяин удалил объект
    std::println("{}", *peek);        // так нельзя: указатель висит
}

// build: expect-sanitizer=address:heap-use-after-free
