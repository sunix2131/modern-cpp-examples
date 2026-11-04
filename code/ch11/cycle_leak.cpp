// Два shared_ptr держат друг друга — и никто не удалится.
#include <memory>
#include <print>
#include <string>

struct Adventurer {
    std::string name;
    std::shared_ptr<Adventurer> partner;               // так нельзя: владеем напарником
    explicit Adventurer(const std::string& n) : name{n} {}
    ~Adventurer() { std::println("{} уходит домой", name); }
};

void form_party() {
    auto irma = std::make_shared<Adventurer>("Ирма");
    auto tan = std::make_shared<Adventurer>("Тан");
    irma->partner = tan;
    tan->partner = irma;
    std::println("отряд собран: {} хозяина у Ирмы, {} у Тана", irma.use_count(), tan.use_count());
}   // деструкторы не вызовутся: каждый держит другого

int main() {
    form_party();
    std::println("отряд распущен?");
}

// build: expect-sanitizer=address:detected_memory_leaks
