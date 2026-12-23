#include <Arduino.h>
#include "Keymaps.h"
#include "Layers.h"
#include "USB.h"
#include "USBHID.h"
#include "USBHIDConsumerControl.h"
#include "USBHIDKeyboard.h"
#include "USBHIDGamepad.h"
#include "KeyMatrix.h"
#include "Encoder.h"


#define ROWS 5
#define COLUMNS 4


static USBHIDConsumerControl ConsumerControl;
static USBHIDKeyboard Keyboard;
static USBHIDGamepad Gamepad;

static const KeyAction zero[ROWS][COLUMNS] = {
    {
        {HID_KEYBOARD, KEY_INSERT, "Insrt"},
        {HID_KEYBOARD, KEY_HOME, "Home"},
        {HID_KEYBOARD, KEY_PAGE_UP, "PgUp"},
        {HID_CONSUMER, CONSUMER_CONTROL_CALCULATOR, "Calc"}
    },
    {
        {HID_KEYBOARD, KEY_DELETE, "Del"},
        {HID_KEYBOARD, KEY_END,  "End"},
        {HID_KEYBOARD, KEY_PAGE_DOWN, "PgDwn"},
        {HID_CONSUMER, CONSUMER_CONTROL_LOCAL_BROWSER, "File"}
    },
    {
        {HID_CONSUMER, CONSUMER_CONTROL_SEARCH, "Serch"},
        {HID_CONSUMER, CONSUMER_CONTROL_BACK,  "Back"},
        {HID_CONSUMER, CONSUMER_CONTROL_FORWARD, "Fwrd"},
        {HID_CONSUMER, CONSUMER_CONTROL_REFRESH, "Rfrsh"}
    },
    {
        {},
        {},
        {},
        {}
    },
    {
        {HID_CONSUMER, CONSUMER_CONTROL_VOLUME_INCREMENT, "Vol"},
        {HID_CONSUMER, CONSUMER_CONTROL_VOLUME_DECREMENT, ""}
    }
};


static const KeyAction one[ROWS][COLUMNS] = {
    {
        {HID_CONSUMER, CONSUMER_CONTROL_MUTE, "Mute"},
        {HID_CONSUMER, CONSUMER_CONTROL_SCAN_PREVIOUS, "Prev"},
        {HID_CONSUMER, CONSUMER_CONTROL_PLAY_PAUSE, "Play"},        
        {HID_CONSUMER, CONSUMER_CONTROL_SCAN_NEXT, "Next"}   
        
    },
    {
        {HID_CONSUMER, CONSUMER_CONTROL_BASS_INCREMENT, "Bass+"},
        {HID_CONSUMER, CONSUMER_CONTROL_TREBLE_INCREMENT, "Trbl+"},
        {HID_CONSUMER, CONSUMER_CONTROL_REWIND, "Rwnd"},
        {HID_CONSUMER, CONSUMER_CONTROL_FAST_FORWARD, "Fwrd"} 
    },
    {
        {HID_CONSUMER, CONSUMER_CONTROL_BASS_DECREMENT, "Bass-"},
        {HID_CONSUMER, CONSUMER_CONTROL_TREBLE_DECREMENT,  "Trbl-"},
        {},
        {}
    },
    {},
    {
        {HID_CONSUMER, CONSUMER_CONTROL_VOLUME_INCREMENT, "Vol"},
        {HID_CONSUMER, CONSUMER_CONTROL_VOLUME_DECREMENT, ""}
    }
};

static const KeyAction two[ROWS][COLUMNS] = 
{
    {

    },
    {

    },
    {

    },
    {
        
    },
    {

    } 
};

static const KeyAction three[ROWS][COLUMNS] = 
{
    {

    },
    {

    },
    {

    },
    {
        
    },
    {

    } 
};

static const KeyAction four[ROWS][COLUMNS] = 
{
    {

    },
    {

    },
    {

    },
    {
        
    },
    {

    } 
};




static const KeyAction (*activeMap)[COLUMNS] = zero;


void Keymaps_Init() {

    ConsumerControl.begin();
    Keyboard.begin();
    Gamepad.begin();

}

void Keymaps_getActive() {
    
int activeLayer = Layers_getActive();

    switch (activeLayer) 

    {
        case 0:

            activeMap = zero;
            break;

        case 1:

            activeMap = one;
            break;

        case 2:

            activeMap = two;
            break;

        case 3:

            activeMap = three;
            break;

        case 4:

            activeMap = four;
            break;
    
    }
}


static void Keymaps_HandleEvent(KeyAction key, KeyEvent event) {

    if (event == KEY_NONE) {
        return;
    }

    switch (key.type) {

        case HID_KEYBOARD:

            if (event == KEY_PRESSED) {
                Keyboard.press(key.code);
            }
            else if (event == KEY_RELEASED) {
                Keyboard.release(key.code);
            }

            break;

        case HID_CONSUMER:

            if (event == KEY_PRESSED) {
                ConsumerControl.press(key.code);
            }
            else if (event == KEY_RELEASED) {
                ConsumerControl.release();
            }

            break;

        case HID_GAMEPAD:

            if (event == KEY_PRESSED) {
                Gamepad.pressButton(key.code);
            }
            else if (event == KEY_RELEASED) {
                Gamepad.releaseButton(key.code);
            }

            break;

        case HID_NONE:
            break;
    }
}

void Keymaps_Run() {

    for (int row = 0; row < KEY_ROWS - 1; row++) {

        for (int col = 0; col < KEY_COLS; col++) {

            KeyEvent event = KeyMatrix_GetEvent(row, col);

            Keymaps_HandleEvent(activeMap[row][col], event);

        }
    }
}


void Keymaps_RunEncoder(EncoderEvent event) {

    switch (event) {

        case ENC_CW:

            Keymaps_HandleEvent(activeMap[4][0], KEY_PRESSED);
            Keymaps_HandleEvent(activeMap[4][0], KEY_RELEASED);

            break;

        case ENC_CCW:

            Keymaps_HandleEvent(activeMap[4][1], KEY_PRESSED);
            Keymaps_HandleEvent(activeMap[4][1], KEY_RELEASED);

            break;

        case ENC_NONE:
            break;
    }
}



const char* Keymaps_GetLabel(uint8_t row, uint8_t col) {

    if (row >= ROWS || col >= COLUMNS) {
        return "";
    }

    const char* label = activeMap[row][col].label;

    if (label == nullptr) {
        return "";
    }

    return label;
}