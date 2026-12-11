#include "BattleSystem.h"
using namespace std;

BattleSystem::BattleSystem(Character* heroPtr, Character* enemyPtr)
    : hero(heroPtr), enemy(enemyPtr), turn(1) {
    addLog("Battle begins: " + hero->getName() + " vs " + enemy->getName());
}

void BattleSystem::addLog(string message) {
    size_t start = 0;
    size_t pos;
    while ((pos = message.find('\n', start)) != string::npos) {
        log.push_back(message.substr(start, pos - start));
        start = pos + 1;
    }
    log.push_back(message.substr(start));
}

void BattleSystem::playerAction(int choice) {
    if (isOver()) {
        return;
    }

    if (choice == 2) {
        addLog(hero->specialAttack(*enemy));
    } else {
        addLog(hero->attack(*enemy));
    }

    if (enemy->isAlive()) {
        if (turn % 3 == 0) {
            addLog(enemy->specialAttack(*hero));
        } else {
            addLog(enemy->attack(*hero));
        }
    }

    turn++;

    if (isOver()) {
        addLog(getWinner() + " wins!");
    }
}

bool BattleSystem::isOver() const {
    return !hero->isAlive() || !enemy->isAlive();
}

string BattleSystem::getWinner() const {
    if (hero->isAlive()) {
        return hero->getName();
    }
    return enemy->getName();
}

int BattleSystem::getTurn() const {
    return turn;
}

const vector<string>& BattleSystem::getLog() const {
    return log;
}