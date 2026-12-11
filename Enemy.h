#pragma once
#include "Character.h"

class Enemy : public Character {
public:
    Enemy(string enemyName, int hp, int atk, int def);
    virtual string describe() const = 0;
};