#pragma once
#include "Archer.h"

class Orion : public Archer {
public:
    Orion();
    string specialAttack(Character& target) override;
};