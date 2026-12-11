#include "Vesper.h"
using namespace std;

Vesper::Vesper() : Mage("Vesper", 80, 16, 3) {
}

string Vesper::specialAttack(Character& target) {
    int damage = attackPower;
    target.takeDamage(damage);
    return name + " uses Mind Blast on " + target.getName() +
           " for " + to_string(damage) + " damage (ignores defense)!";
}