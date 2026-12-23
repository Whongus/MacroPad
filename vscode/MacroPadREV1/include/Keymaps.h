#include <Arduino.h>
#include "KeyMatrix.h"
#include "Encoder.h"


enum HIDType {
    HID_NONE,
    HID_KEYBOARD,
    HID_CONSUMER,
    HID_GAMEPAD
};

struct KeyAction {
    HIDType type;
    uint16_t code;
    const char* label;
};

void Keymaps_Init();

void Keymaps_getActive();

void Keymaps_Run();

void Keymaps_RunEncoder(EncoderEvent event);

const char* Keymaps_GetLabel(uint8_t row, uint8_t col);