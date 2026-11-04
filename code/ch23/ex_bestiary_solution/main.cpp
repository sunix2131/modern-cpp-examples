// Решение упражнения 23.3.
import std;
import bestiary;

int main() {
    std::println("{}", bestiary::card(bestiary::Bat{}));
    std::println("стая: {} HP", bestiary::total_hp(bestiary::Goblin{}, bestiary::Rat{}, bestiary::Bat{}, bestiary::Bat{}));
    std::println("никого: {} HP", bestiary::total_hp());
}
