// Два shared_ptr из одного сырого указателя — два «последних» хозяина.
#include <memory>
#include <print>

int main() {
    int* gold = new int{100};
    std::shared_ptr<int> first{gold};
    std::shared_ptr<int> second{gold};          // так нельзя: у second свой счетчик
    std::println("{} {}", first.use_count(), second.use_count());
}   // оба считают себя последними — delete дважды

// build: expect-sanitizer=address:double-free
