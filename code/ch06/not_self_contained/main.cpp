// level.h включён первым — и ему не хватает <vector>.
#include "level.h"

#include <vector>

int main() {
    Rows rows{"###", "#.#", "###"};
    return static_cast<int>(rows.size()) - 3;
}

// build: expect-error
