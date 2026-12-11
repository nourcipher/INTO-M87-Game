#include "Zennin.h"
using namespace std;

Zennin::Zennin() : Warrior("Zennin", 120, 14, 10) {
}

string Zennin::specialAttack(Character& target) {
    int damage = attackPower * 2 - target.getDefense();
    if (damage < 0) {
        damage = 0;
    }
    target.takeDamage(damage);
    return name + " uses Plasma Strike on " + target.getName() +
           " for " + to_string(damage) + " damage!";
}