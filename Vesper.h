#pragma once
#include "Mage.h"

class Vesper : public Mage {
public:
    Vesper();
    string specialAttack(Character& target) override;
};