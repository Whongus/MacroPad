#include "KeyMatrix.h"


#define DEBOUNCE_MS 20



static const uint8_t rowPins[KEY_ROWS] = {
    17, //A1 
    16, //A2
    15, //A3
    14, //A4
    8   //A5
};

static const uint8_t colPins[KEY_COLS] = {
    10, //D10
    11, //D11
    12, //D12
    13  //D13
};

static bool rawState[KEY_ROWS][KEY_COLS] = {};
static bool stableState[KEY_ROWS][KEY_COLS] = {};


static KeyEvent keyEvents[KEY_ROWS][KEY_COLS] = {};

static uint32_t lastChange[KEY_ROWS][KEY_COLS] = {};

void KeyMatrix_Init() {

    for (int row = 0; row < KEY_ROWS; row++) {

        pinMode(rowPins[row], INPUT);

    }

    for(int col = 0; col < KEY_COLS; col++) {

        pinMode(colPins[col], INPUT_PULLUP);

    }
}

void KeyMatrix_Update() {

    uint32_t now = millis();

    for (int row = 0; row < KEY_ROWS; row++) {

        digitalWrite(rowPins[row], LOW);
        pinMode(rowPins[row], OUTPUT);

        delayMicroseconds(5);

        for (int col = 0; col < KEY_COLS; col++) {

            if (row == 4 && col != 0) {
                continue;
            }

            bool pressed = (digitalRead(colPins[col]) == LOW);

            if (pressed != rawState[row][col]) {

                rawState[row][col] = pressed; 
                lastChange[row][col] = now;

            }


            if (now - lastChange[row][col] >= DEBOUNCE_MS) {

                if (rawState[row][col] != stableState[row][col]) {

                    stableState[row][col] = rawState[row][col];

                    if (stableState [row][col]) {

                        keyEvents[row][col] = KEY_PRESSED;

                    } else {

                        keyEvents[row][col] = KEY_RELEASED;
                    }

                }

            }

        }

        pinMode(rowPins[row], INPUT);

    }

}


KeyEvent KeyMatrix_GetEvent(uint8_t row, uint8_t col) {

    if (row >= KEY_ROWS || col >= KEY_COLS) {
        return KEY_NONE;
    }

    KeyEvent event = keyEvents[row][col];

    keyEvents[row][col] = KEY_NONE;

    return event;
}


bool KeyMatrix_IsPressed(uint8_t row, uint8_t col) {

    if (row >= KEY_ROWS || col >= KEY_COLS) {
        return false;
    }

    return stableState[row][col];
}