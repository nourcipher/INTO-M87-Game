#include <string>
#include <vector>
#include "raylib.h"
#include "Vesper.h"
#include "Orion.h"
#include "Zennin.h"
#include "PlasmaDrifter.h"
#include "BattleSystem.h"
using namespace std;

enum Screen { SELECT, BATTLE };

bool clicked(Rectangle r) {
    return CheckCollisionPointRec(GetMousePosition(), r) &&
           IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

Color heroColor(string name) {
    if (name == "Vesper") return Color{169, 140, 255, 255};
    if (name == "Orion") return Color{90, 190, 255, 255};
    return Color{95, 224, 208, 255};
}

void drawBlackHole(int cx, int cy, int r) {
    Vector2 center = {(float)cx, (float)cy};
    for (int i = 6; i >= 1; i--) {
        DrawCircle(cx, cy, r * (1.0f + i * 0.35f), Fade(Color{255, 120, 30, 255}, 0.05f));
    }
    DrawRing(center, r * 1.3f, r * 2.2f, 0, 360, 64, Fade(Color{255, 140, 40, 255}, 0.35f));
    DrawRing(center, r * 1.0f, r * 1.12f, 0, 360, 64, Color{255, 217, 138, 255});
    DrawCircle(cx, cy, r, BLACK);
}

void drawButton(Rectangle r, const char* label, Color color) {
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    DrawRectangleRec(r, hover ? color : Fade(color, 0.6f));
    DrawRectangleLinesEx(r, 2, WHITE);
    int w = MeasureText(label, 24);
    DrawText(label, (int)(r.x + (r.width - w) / 2), (int)(r.y + (r.height - 24) / 2), 24, WHITE);
}

void drawHealthBar(int x, int y, int w, Character* c, Color color) {
    float ratio = (float)c->getHealth() / c->getMaxHealth();
    DrawRectangle(x, y, w, 22, Color{40, 40, 60, 255});
    DrawRectangle(x, y, (int)(w * ratio), 22, color);
    DrawRectangleLines(x, y, w, 22, WHITE);
    string text = to_string(c->getHealth()) + " / " + to_string(c->getMaxHealth());
    DrawText(text.c_str(), x + 8, y + 3, 16, WHITE);
}

int main() {
    const int W = 1000;
    const int H = 640;
    InitWindow(W, H, "Into M87*");
    SetTargetFPS(60);

    vector<Vector2> stars;
    for (int i = 0; i < 160; i++) {
        stars.push_back(Vector2{(float)GetRandomValue(0, W), (float)GetRandomValue(0, H)});
    }

    string names[3] = {"Vesper", "Orion", "Zennin"};
    string roles[3] = {"Psychic (Mage)", "Sniper (Archer)", "Pilot (Warrior)"};
    string specials[3] = {"Mind Blast: ignores defense", "Double Shot: two hits", "Plasma Strike: double damage"};

    Screen screen = SELECT;
    Character* hero = nullptr;
    Enemy* enemy = nullptr;
    BattleSystem* battle = nullptr;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{5, 6, 13, 255});
        for (size_t i = 0; i < stars.size(); i++) {
            DrawRectangle((int)stars[i].x, (int)stars[i].y, 2, 2, Fade(WHITE, 0.6f));
        }

        if (screen == SELECT) {
            drawBlackHole(880, 75, 38);
            DrawText("INTO M87*", 40, 30, 44, ORANGE);
            DrawText("Choose your hero", 40, 90, 24, LIGHTGRAY);

            for (int i = 0; i < 3; i++) {
                Rectangle card = {60.0f + i * 300, 170, 270, 340};
                Color color = heroColor(names[i]);
                bool hover = CheckCollisionPointRec(GetMousePosition(), card);
                DrawRectangleRec(card, Fade(BLACK, 0.7f));
                DrawRectangleLinesEx(card, hover ? 4 : 2, color);
                DrawText(names[i].c_str(), (int)card.x + 20, (int)card.y + 20, 36, color);
                DrawText(roles[i].c_str(), (int)card.x + 20, (int)card.y + 70, 20, LIGHTGRAY);
                DrawText(specials[i].c_str(), (int)card.x + 20, (int)card.y + 110, 18, WHITE);

                if (clicked(card)) {
                    if (i == 0) {
                        hero = new Vesper();
                    } else if (i == 1) {
                        hero = new Orion();
                    } else {
                        hero = new Zennin();
                    }
                    enemy = new PlasmaDrifter();
                    battle = new BattleSystem(hero, enemy);
                    screen = BATTLE;
                }
            }
        } else {
            Color color = heroColor(hero->getName());
            drawBlackHole(W / 2, 190, 45);

            string desc = enemy->describe();
            DrawText(desc.c_str(), (W - MeasureText(desc.c_str(), 16)) / 2, 12, 16, GRAY);

            DrawText(hero->getName().c_str(), 50, 40, 32, color);
            drawHealthBar(50, 85, 300, hero, color);
            DrawText(enemy->getName().c_str(), W - 350, 40, 32, ORANGE);
            drawHealthBar(W - 350, 85, 300, enemy, ORANGE);

            string turnText = "Turn " + to_string(battle->getTurn());
            DrawText(turnText.c_str(), 50, 300, 24, LIGHTGRAY);

            if (!battle->isOver()) {
                Rectangle attackBtn = {50, 340, 200, 60};
                Rectangle specialBtn = {280, 340, 200, 60};
                drawButton(attackBtn, "Attack", Color{200, 70, 70, 255});
                drawButton(specialBtn, "Special", color);
                if (clicked(attackBtn)) {
                    battle->playerAction(1);
                }
                if (clicked(specialBtn)) {
                    battle->playerAction(2);
                }
            }

            DrawRectangle(40, 440, W - 80, 180, Fade(BLACK, 0.7f));
            DrawRectangleLines(40, 440, W - 80, 180, Color{58, 47, 102, 255});
            const vector<string>& messages = battle->getLog();
            int total = (int)messages.size();
            int first = total > 6 ? total - 6 : 0;
            for (int i = first; i < total; i++) {
                DrawText(messages[i].c_str(), 60, 455 + (i - first) * 26, 20, RAYWHITE);
            }

            if (battle->isOver()) {
                string message = battle->getWinner() + " wins!";
                int w = MeasureText(message.c_str(), 48);
                DrawText(message.c_str(), (W - w) / 2, 300, 48, GOLD);
                Rectangle again = {(float)(W / 2 - 110), 365, 220, 55};
                drawButton(again, "Play again", Color{60, 120, 200, 255});
                if (clicked(again)) {
                    delete battle;
                    delete hero;
                    delete enemy;
                    battle = nullptr;
                    hero = nullptr;
                    enemy = nullptr;
                    screen = SELECT;
                }
            }
        }

        EndDrawing();
    }

    delete battle;
    delete hero;
    delete enemy;
    CloseWindow();
    return 0;
}