#include "Orion.h"
using namespace std;

Orion::Orion() : Archer("Orion", 90, 18, 5) {
}

string Orion::specialAttack(Character& target) {
    string result = name + " uses Double Shot!\n";
    result += attack(target) + "\n";
    result += attack(target);
    return result;
}