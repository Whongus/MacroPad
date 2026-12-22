#ifndef KEYMATRIX_H
#define KEYMATRIX_H

#include <Arduino.h>

#define KEY_ROWS 5
#define KEY_COLS 4

enum KeyEvent {
    KEY_NONE,
    KEY_PRESSED,
    KEY_RELEASED
};

void KeyMatrix_Init();

void KeyMatrix_Update();

KeyEvent KeyMatrix_GetEvent(uint8_t row, uint8_t col);

bool KeyMatrix_IsPressed(uint8_t row, uint8_t col);


#endif