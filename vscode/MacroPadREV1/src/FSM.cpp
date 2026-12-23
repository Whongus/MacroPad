#include <Arduino.h>
#include <Adafruit_ST7789.h>
#include "DisplayMenu.h"
#include "Layers.h" 
#include "Encoder.h"
#include "KeyMatrix.h"
#include "Keymaps.h"


enum UiStates {
    UI_LAYERMAP,
    UI_LAYERSELECT
};

static UiStates activeState = UI_LAYERMAP;

void FSM_Init(){
    Menu_DrawHome();
}

void FSM_Run() {

    //EncoderEvent encEvent = Encoder_CheckEvents();

    KeyMatrix_Update();

    KeyEvent encButton = KeyMatrix_GetEvent(4, 0);


    switch (activeState) {

        case UI_LAYERMAP:

        Keymaps_Run();
        Keymaps_RunEncoder(Encoder_CheckEvents());

        if (encButton == KEY_PRESSED) {

            activeState = UI_LAYERSELECT;

            Menu_DrawLayerList();
        }

        break;

        case UI_LAYERSELECT:        

        Menu_DrawSelect();
         

        if (encButton == KEY_PRESSED) {

            activeState = UI_LAYERMAP;

            Menu_DrawHome();
            Keymaps_getActive();
        }


        break;

    }

}
