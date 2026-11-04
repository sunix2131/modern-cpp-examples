// return std::move(local) мешает компилятору.
#include <print>
#include <string>
#include <utility>

std::string make_title() {
    std::string title = "Подземелье";
    title = title + ": уровень 1";
    return std::move(title);       // так нельзя: лишнее и вредное
}

int main() {
    std::println("{}", make_title());
}

// build: expect-warning
