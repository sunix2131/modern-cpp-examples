// Сколько байт занимает каждый тип — на ЭТОЙ платформе.
#include <print>

int main() {
    std::println("тип         байт");
    std::println("bool        {}", sizeof(bool));
    std::println("char        {}", sizeof(char));
    std::println("short       {}", sizeof(short));
    std::println("int         {}", sizeof(int));
    std::println("long        {}", sizeof(long));
    std::println("long long   {}", sizeof(long long));
    std::println("float       {}", sizeof(float));
    std::println("double      {}", sizeof(double));
}

// build: output-varies
