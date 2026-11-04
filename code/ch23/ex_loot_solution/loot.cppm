// Заголовок loot.h стал модулем.
// Защита от повторного включения не нужна: модуль не вставляется текстом.
export module loot;

import std;

export constexpr int max_loot = 10;     // вместо #define MAX_LOOT: имя с типом и областью видимости

export int loot_left(int taken) {       // inline больше не нужен: модуль собирается один раз
    return max_loot - taken;
}

export std::string loot_name(int i);    // тело — в реализации loot.cpp
