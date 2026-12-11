#pragma once
#include "Warrior.h"

class Zennin : public Warrior {
public:
    Zennin();
    string specialAttack(Character& target) override;
};