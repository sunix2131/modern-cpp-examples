// using namespace std — и чужие имена сталкиваются с твоими.
#include <algorithm>
#include <print>

using namespace std;   // так нельзя (особенно в заголовке): тащит сотни имён

int count = 0;         // своя переменная count

int main() {
    count = count + 1;  // а в std тоже есть count (алгоритм) — какой из них?
    println("{}", count);
}

// build: expect-error
