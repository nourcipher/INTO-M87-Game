#pragma once
#include <string>
#include <vector>
#include "Character.h"
using namespace std;

class BattleSystem {
private:
    Character* hero;
    Character* enemy;
    int turn;
    vector<string> log;
    void addLog(string message);

public:
    BattleSystem(Character* heroPtr, Character* enemyPtr);
    void playerAction(int choice);
    bool isOver() const;
    string getWinner() const;
    int getTurn() const;
    const vector<string>& getLog() const;
};