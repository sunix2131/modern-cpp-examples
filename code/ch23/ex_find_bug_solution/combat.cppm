// Правила боя — в третьем модуле, который
// импортирует оба. Граф зависимостей снова без циклов.
export module combat;

export import hero;
export import monster;

export void hit(const Hero&, Monster& m) { m.hp -= 3; }
export void hit(const Monster&, Hero& h) { h.hp -= 1; }
