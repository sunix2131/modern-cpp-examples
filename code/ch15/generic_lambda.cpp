// Обобщённая лямбда: параметр auto подходит к любому типу.
#include <print>
#include <string>

int main() {
    auto twice = [](const auto& x) { return x + x; };
    std::println("{} {} {}", twice(21), twice(1.5), twice(std::string{"ха"}));
}
