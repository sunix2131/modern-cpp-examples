// Монстр умеет бить героя.
export module monster;

import hero;

export struct Monster {
    int hp = 5;
    void hit(Hero& h) const { h.hp -= 1; }
};
