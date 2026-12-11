#pragma once
#include "Enemy.h"

class PlasmaDrifter : public Enemy {
public:
    PlasmaDrifter();
    string specialAttack(Character& target) override;
    string describe() const override;
};