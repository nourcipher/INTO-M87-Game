#include "PlasmaDrifter.h"
using namespace std;

PlasmaDrifter::PlasmaDrifter() : Enemy("PlasmaDrifter", 70, 12, 2) {
}

string PlasmaDrifter::specialAttack(Character& target) {
    int damage = attackPower + 6 - target.getDefense();
    if (damage < 0) {
        damage = 0;
    }
    target.takeDamage(damage);
    return name + " uses Plasma Burn on " + target.getName() +
           " for " + to_string(damage) + " damage!";
}

string PlasmaDrifter::describe() const {
    return name + ": a being of living flame that rides the accretion disk.";
}