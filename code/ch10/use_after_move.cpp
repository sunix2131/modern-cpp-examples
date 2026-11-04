// Пользуемся объектом после того, как отдали его.
#include <print>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::string name = "Ирма";
    std::vector<std::string> party;
    party.push_back(std::move(name));
    std::println("в отряде {}, длина имени: {}", party.size(), name.size());   // name уже отдан
}
