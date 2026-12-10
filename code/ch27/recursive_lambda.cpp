// Рекурсивная лямбда: с явным объектным параметром лямбда может звать сама себя.
#include <print>
#include <vector>

struct Room {
    int gold;
    std::vector<Room> doors;                // комнаты за дверями
};

int main() {
    Room dungeon{5, {Room{10, {Room{1, {}}}}, Room{20, {}}}};

    auto total = [](this auto self, const Room& room) -> int {   // self — это сама лямбда
        int sum = room.gold;
        for (const Room& next : room.doors) {
            sum += self(next);
        }
        return sum;
    };
    std::println("золота во всем подземелье: {}", total(dungeon));
}
