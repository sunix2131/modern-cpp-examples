// operator== без const не работает для const-объектов.
struct Gold {
    int amount = 0;
    bool operator==(const Gold& other) { return amount == other.amount; }   // забыли const
};

bool same(const Gold& a, const Gold& b) {
    return a == b;
}

int main() {
    return same(Gold{1}, Gold{1}) ? 0 : 1;
}

// build: expect-error
