// Через const& менять нельзя.
#include <string>

void rename(const std::string& name) {
    name = "Безымянный";   // так нельзя: name — только для чтения
}

int main() {
    std::string hero = "Странник";
    rename(hero);
}

// build: expect-error
