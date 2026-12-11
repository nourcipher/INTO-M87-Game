#include <iostream>
#include <vector>
#include "Vesper.h"
#include "Orion.h"
#include "Zennin.h"
#include "PlasmaDrifter.h"
#include "BattleSystem.h"
using namespace std;

int main() {
    cout << "Choose your hero: 1) Vesper  2) Orion  3) Zennin: ";
    int pick;
    cin >> pick;

    Character* hero;
    if (pick == 1) {
        hero = new Vesper();
    } else if (pick == 2) {
        hero = new Orion();
    } else {
        hero = new Zennin();
    }

    Enemy* enemy = new PlasmaDrifter();
    cout << enemy->describe() << endl << endl;

    BattleSystem battle(hero, enemy);

    while (!battle.isOver()) {
        cout << "=== Turn " << battle.getTurn() << " ===" << endl;
        cout << hero->displayStatus() << endl;
        cout << enemy->displayStatus() << endl;
        cout << "1) Attack   2) Special attack: ";

        int choice;
        cin >> choice;

        size_t before = battle.getLog().size();
        battle.playerAction(choice);

        const vector<string>& messages = battle.getLog();
        for (size_t i = before; i < messages.size(); i++) {
            cout << messages[i] << endl;
        }
        cout << endl;
    }

    delete hero;
    delete enemy;
    return 0;
}