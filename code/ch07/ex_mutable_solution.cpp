// mutable разрешает менять поле в const-методе.
#include <print>

class Hero {
public:
    int hp() const {
        reads_ = reads_ + 1;    // можно: reads_ — mutable
        return hp_;
    }
    int reads() const { return reads_; }
private:
    int hp_ = 10;
    mutable int reads_ = 0;     // служебный счётчик, не часть «состояния» героя
};

int main() {
    const Hero hero;
    int a = hero.hp();
    int b = hero.hp();
    std::println("hp {} {}, смотрели {} раза", a, b, hero.reads());
}
