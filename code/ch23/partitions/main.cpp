import std;
import bestiary;                        // разделы пришли вместе с модулем

int main() {
    std::println("{}", bestiary::card(bestiary::Goblin{}));
    std::println("{}", bestiary::card(bestiary::Rat{.hp = 5, .damage = 1}));
}
