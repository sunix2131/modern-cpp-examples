// Явный объектный параметр (deducing this): одна функция вместо const и не-const пары.
#include <print>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class Bag {
public:
    // Было: две почти одинаковые версии.
    //   std::string& first()       { return items_.front(); }
    //   const std::string& first() const { return items_.front(); }
    // Стало: одна. Self выводится как Bag&, const Bag& или Bag.
    template <typename Self>
    auto&& first(this Self&& self) {
        // forward_like (C++23): вернуть элемент с той же «категорией», что у сумки.
        // Просто forward<Self>(self).items_.front() не хватит: у front() нет версии
        // для временных объектов, и временная сумка всё равно отдала бы string&.
        return std::forward_like<Self>(self.items_.front());
    }

    void add(std::string item) { items_.push_back(std::move(item)); }

private:
    std::vector<std::string> items_;
};

int main() {
    Bag bag;
    bag.add("меч");
    bag.first() += " +1";                   // неконстантная сумка — можно менять

    const Bag& look = bag;
    std::println("первым лежит: {}", look.first());   // константная — только смотреть
    // look.first() += "!";                 // не соберётся: const std::string&

    static_assert(std::is_same_v<decltype(Bag{}.first()), std::string&&>);   // у временной — &&
    std::string taken = Bag{bag}.first();   // временная сумка — строку забираем перемещением
    std::println("забрали из временной копии сумки: {}", taken);
}
