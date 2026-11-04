// Почему не собирается?
#include <map>
#include <print>
#include <string>

int price_of(const std::map<std::string, int>& prices, const std::string& item) {
    return prices[item];
}

int main() {
    std::map<std::string, int> prices{{"меч", 40}, {"щит", 35}};
    std::println("{}", price_of(prices, "меч"));
}

// build: expect-error
