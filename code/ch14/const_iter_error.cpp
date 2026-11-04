// Через const_iterator менять элемент нельзя.
#include <vector>

int main() {
    std::vector<int> hp{10, 7, 3};
    auto it = hp.cbegin();          // const_iterator: только смотреть
    *it = 0;                        // так нельзя
    return hp[0];
}

// build: expect-error
