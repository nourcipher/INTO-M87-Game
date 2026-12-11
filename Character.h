#pragma once
#include <string>
using namespace std;

class Character {
protected:
    string name;
    int health;
    int maxHealth;
    int attackPower;
    int defense;

public:
    Character(string charName, int hp, int atk, int def);
    virtual ~Character();

    string getName() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getDefense() const;
    bool isAlive() const;

    void takeDamage(int amount);
    string attack(Character& target);
    string displayStatus() const;

    virtual string specialAttack(Character& target) = 0;
};