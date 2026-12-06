#include <tonc.h>
#include <string.h>
#include <stdio.h>

// Палитра (RGB15)
#define CLR_BG 0x0000      // Черный фон
#define CLR_BTN 0x03FF     // Голубая кнопка
#define CLR_BTN_PRESS 0x001F // Темно-синяя кнопка (при нажатии)
#define CLR_TEXT 0x7FFF    // Белый текст

// Спрайт кнопки (16x16 пикселей) - просто квадрат
const u32 button_sprite[64] = {
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111
};

int main() {
    // Инициализация экрана
    REG_DISPCNT = DCNT_MODE0 | DCNT_BG0 | DCNT_OBJ | DCNT_OBJ_1D;
    
    // Настройка палитры
    pal_obj_mem[1] = CLR_BTN;
    pal_obj_mem[2] = CLR_BTN_PRESS;
    pal_bg_mem[1] = CLR_TEXT;

    // Загрузка спрайта в память
    memcpy(&tile_mem[4][0], button_sprite, 256);
    
    // Установка спрайта (0)
    obj_set_attr(&obj_mem[0], 
        ATTR0_SQUARE | ATTR0_Y(72), // Позиция Y
        ATTR1_SIZE_16 | ATTR1_X(112), // Позиция X
        ATTR2_PALBANK(0) | 0); // Палитра и тайл

    // Инициализация текстового движка (TTE)
    tte_init_chr4c(0, BG_CBB(0)|BG_SBB(31), 0, 0, 0, NULL, NULL);

    int score = 0;
    int buttonReleased = 1; // ИСПРАВЛЕНО ИМЯ ПЕРЕМЕННОЙ
    char scoreText[32];

    while (1) {
        vid_vsync();
        key_poll();

        // Логика клика (Кнопка A)
        if (key_is_down(KEY_A) && buttonReleased) {
            score += 10;
            buttonReleased = 0; // ИСПРАВЛЕНО
            
            // Меняем цвет спрайта (имитация нажатия)
            obj_set_attr(&obj_mem[0], 
                ATTR0_SQUARE | ATTR0_Y(72), 
                ATTR1_SIZE_16 | ATTR1_X(112), 
                ATTR2_PALBANK(0) | 1); 
        }
        if (key_is_up(KEY_A)) {
            buttonReleased = 1; // ИСПРАВЛЕНО
            
            // Возвращаем обычный цвет
            obj_set_attr(&obj_mem[0], 
                ATTR0_SQUARE | ATTR0_Y(72), 
                ATTR1_SIZE_16 | ATTR1_X(112), 
                ATTR2_PALBANK(0) | 0); 
        }

        // Вывод счета на экран
        sprintf(scoreText, "Score: %d", score);
        tte_write(scoreText);
    }
    return 0;
}
