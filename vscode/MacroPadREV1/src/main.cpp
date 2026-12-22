#include <Arduino.h>
#include <Adafruit_ST7789.h>
#include "DisplayMenu.h"
#include "Layers.h" 
#include "Encoder.h"




//pinout

#define TFT_CS   18
#define TFT_RST  -1
#define TFT_DC    3

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

enum UiMode {
  UI_HOME,
  UI_MENU,
};

UiMode uiMode = UI_HOME;


void setup() {
    Serial.begin(115200);

    tft.init(240, 320);
    tft.setRotation(1);

  
    Encoder_Init();

    Menu_Init();
    Menu_UpdateTheme();
    Menu_DrawLayerList();
}

void loop() {
  /*
  EncoderEvent encEvent = Encoder_CheckEvents()
  
  switch (encEvent){

    case ENC_CW:
      Serial.println("CW");
      break;

    case ENC_CCW:
      Serial.println("CCW");
      break;

    case ENC_NONE:
      break;

  }
  */


  Menu_DrawSelect();

}
