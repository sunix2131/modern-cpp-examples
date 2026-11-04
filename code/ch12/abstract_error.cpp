// Объект абстрактного класса создать нельзя.
struct Spell {
    virtual ~Spell() = default;
    virtual int cast(int target_hp) const = 0;
};

struct Blank : Spell {};                         // cast не реализован — тоже абстрактный

int main() {
    Blank b;                                     // так нельзя
    return b.cast(1);
}

// build: expect-error
