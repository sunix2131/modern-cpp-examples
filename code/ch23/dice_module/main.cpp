import std;
import dice;                            // порядок import не важен: модули не влияют друг на друга

int main() {
    dice::Roll r = dice::roll(1000, 42);   // граней слишком много — модуль урежет до 100
    std::println("{}", dice::describe(r));
    std::println("граней: {}", r.sides);

#ifdef DICE_DEBUG
    std::println("макрос из модуля просочился");
#else
    std::println("макрос DICE_DEBUG остался внутри модуля");
#endif
}
