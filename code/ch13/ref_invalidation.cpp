// Ссылка на элемент vector после push_back.
#include <print>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> party{"Ирма"};
    std::string& leader = party[0];     // ссылка на элемент
    party.push_back("Тан");             // рост: элементы переехали, ссылка висит
    std::println("лидер: {}", leader);
}

// build: expect-sanitizer=address:heap-use-after-free
