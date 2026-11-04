// Герой умеет бить монстра.
export module hero;

import monster;

export struct Hero {
    int hp = 10;
    void hit(Monster& m) const { m.hp -= 3; }
};
