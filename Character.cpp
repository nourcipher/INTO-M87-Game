#include "Character.h"
using namespace std;

Character::Character(string charName, int hp, int atk, int def)
    : name(charName), health(hp), maxHealth(hp), attackPower(atk), defense(def) {
}

Character::~Character() {
}

string Character::getName() const {
    return name;
}

int Character::getHealth() const {
    return health;
}

int Character::getMaxHealth() const {
    return maxHealth;
}

int Character::getDefense() const {
    return defense;
}

bool Character::isAlive() const {
    return health > 0;
}

void Character::takeDamage(int amount) {
    health -= amount;
    if (health < 0) {
        health = 0;
    }
}

string Character::attack(Character& target) {
    int damage = attackPower - target.defense;
    if (damage < 0) {
        damage = 0;
    }
    target.takeDamage(damage);
    return name + " attacks " + target.name + " for " + to_string(damage) + " damage.";
}

string Character::displayStatus() const {
    return name + " | HP: " + to_string(health) + "/" + to_string(maxHealth);
}