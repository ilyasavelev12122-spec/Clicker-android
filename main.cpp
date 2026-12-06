#include "raylib.h"
#include <string>

int main() {
    // Инициализация (подстраивается под размер экрана телефона)
    InitWindow(0, 0, "Cyber Clicker");
    SetTargetFPS(60);

    long long money = 0;
    int clickPower = 1;
    int autoIncome = 0;
    float autoTimer = 0;

    // Кнопка в центре
    float btnW = 200;
    float btnH = 200;
    float btnX = (GetScreenWidth() - btnW) / 2;
    float btnY = (GetScreenHeight() - btnH) / 2 - 100;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // Логика нажатия (тап по экрану)
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsGestureDetected(GESTURE_TAP)) {
            Vector2 touch = GetTouchPosition(0);
            if (touch.x == 0 && touch.y == 0) touch = GetMousePosition(); // Для ПК/эмулятора

            // Если попали по кнопке
            if (touch.x > btnX && touch.x < btnX + btnW && 
                touch.y > btnY && touch.y < btnY + btnH) {
                money += clickPower;
            }
        }

        // Автоклик
        if (autoIncome > 0) {
            autoTimer += dt;
            if (autoTimer >= 1.0f) {
                money += autoIncome;
                autoTimer -= 1.0f;
            }
        }

        // Отрисовка
        BeginDrawing();
        ClearBackground((Color){ 15, 15, 25, 255 });

        // Интерфейс
        DrawText(TextFormat("$%lld", money), 20, 50, 40, GOLD);
        DrawText(TextFormat("Click Power: %d", clickPower), 20, 100, 20, LIGHTGRAY);
        DrawText(TextFormat("Auto Income: %d/s", autoIncome), 20, 130, 20, LIGHTGRAY);

        // Кнопка
        DrawRectangle(btnX, btnY, btnW, btnH, (Color){ 0, 200, 255, 255 });
        DrawRectangleLines(btnX, btnY, btnW, btnH, WHITE);
        DrawText("CLICK", btnX + 60, btnY + 85, 30, BLACK);

        // Кнопки улучшений (внизу)
        float upgradeY = GetScreenHeight() - 200;
        DrawRectangle(20, upgradeY, GetScreenWidth() - 40, 50, (Color){ 40, 40, 60, 255 });
        DrawText("Buy Click Power ($50)", 30, upgradeY + 15, 20, WHITE);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 touch = GetMousePosition();
            if (touch.y > upgradeY && touch.y < upgradeY + 50) {
                if (money >= 50) {
                    money -= 50;
                    clickPower++;
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
