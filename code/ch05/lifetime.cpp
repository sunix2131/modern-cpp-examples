// Три срока жизни: автоматический, статический и «пока не вернёшь».
#include <print>

int visit() {
    int local = 0;          // автоматическая: рождается при каждом вызове заново
    static int visits = 0;  // статическая: создаётся один раз и живёт до конца программы
    local = local + 1;
    visits = visits + 1;
    std::println("local = {}, visits = {}", local, visits);
    return visits;
}

int main() {
    visit();
    visit();
    visit();
}
