#include <Arduino.h>
#include <Adafruit_ST7789.h>
#include "DisplayMenu.h"
#include "Layers.h" 
#include "Encoder.h"
#include "KeyMatrix.h"
#include "Keymaps.h"
#include "FSM.h"
#include <FS.h>
#include <USB.h>
#include <USBHIDKeyboard.h>
#include <USBHIDConsumerControl.h>




//pinout

#define TFT_CS   18
#define TFT_RST  -1
#define TFT_DC    3

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);


void setup() {

  Serial.begin(115200);


  tft.init(240, 320);
  tft.setRotation(1);

  
  KeyMatrix_Init();
  Encoder_Init();
  Keymaps_Init();
  Keymaps_getActive();
  USB.begin();
  Menu_Init();
  Menu_UpdateTheme();
  FSM_Init();
  Keymaps_Init();

  Serial.println("Setup complete");
}


void loop() {
  
  #ifdef EVENTTEST
  //#define EVENTTEST

  EncoderEvent encEvent = Encoder_CheckEvents();

    switch (encEvent) {

      case ENC_CW:
        Serial.println("CW");
        break;

      case ENC_CCW:
        Serial.println("CCW");
        break;

      case ENC_NONE:
        break;

    }
  

  //Menu_DrawSelect();

  

  KeyMatrix_Update();


  for (int row = 0; row < KEY_ROWS; row++) {

    for (int col = 0; col < KEY_COLS; col++) {

      KeyEvent event = KeyMatrix_GetEvent(row, col);

      switch (event) {

        case KEY_PRESSED:

          Serial.printf(
            "Pressed: [%d][%d]\n", row, col
          );

          break;

        case KEY_RELEASED:

          Serial.printf(
            "Released: [%d][%d]\n", row, col
          );

          break;

        case KEY_NONE:
          break;

      }

    }

  }

  #endif

  FSM_Run();


}
