// Короткие строки живут прямо внутри объекта (SSO).
#include <print>
#include <string>

bool inside(const std::string& s) {
    const char* obj = reinterpret_cast<const char*>(&s);
    return s.data() >= obj && s.data() < obj + sizeof(s);   // буфер внутри самого объекта?
}

int main() {
    std::println("sizeof(std::string) = {}", sizeof(std::string));
    std::string s;
    for (int len = 0; len <= 24; ++len) {
        s.assign(static_cast<std::size_t>(len), 'x');
        if (len == 0 || len == 15 || len == 16 || len == 22 || len == 23) {
            std::println("длина {:>2}: емкость {:>2}, буфер внутри объекта? {}", len, s.capacity(), inside(s));
        }
    }
}

// build: output-varies
