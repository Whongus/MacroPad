#include "DisplayMenu.h"
#include "Layers.h"
#include <string.h>
#include <Adafruit_ST7789.h>

extern Adafruit_ST7789 tft;

static int selectedLayer = 0;

static const char *testmap[4][4] = 
{
    {"key0", "key1", "key2", "key3"},
    {"key4", "key5", "key6", "key7"},
    {"key8", "key9", "keyA", "keyB"},
    {"keyC", "keyD", "keyE", "keyF"}
};

static const char *testheader[1][2] =
{
    {"Vol", "Default"}
};


//DEFINES

    //HOMESCREEN

        #define TEXT_COLOR ST77XX_WHITE

        //BUTTON LAYOUT
        #define BUT_XORIGIN 0
        #define BUT_YORIGIN 80
        #define BUT_XLIM 320 
        #define BUT_YLIM 240
        #define BUT_GAP 6
        #define BUT_ROW 4
        #define BUT_COL 4
        #define BUT_RAD 2
        #define BUT_TEXTSIZE 2
        //ENCODER
        #define ENC_XORIGIN 0
        #define ENC_YORIGIN 10
        #define ENC_XLIM 80 
        #define ENC_YLIM 70
        #define ENC_RAD 2
        #define ENC_GAP 6
        #define ENC_TEXTSIZE 2
        //TITLE
        #define TIT_XORIGIN 100
        #define TIT_YORIGIN 10
        #define TIT_XLIM 300
        #define TIT_YLIM 70
        #define TIT_RAD 2
        #define TIT_GAP 6
        #define TIT_TEXTSIZE 3
    
    //LAYER SCREEN

        //LIST LAYOUT
        


// custom colors 

uint16_t DarkRed = tft.color565(10, 0, 0);
uint16_t LightRed = tft.color565(31, 4, 2);

uint16_t DarkBlue = tft.color565(0, 0, 10);
uint16_t LightBlue = tft.color565(2, 4, 31);

uint16_t DarkGreen = tft.color565(0, 20, 0);
uint16_t LightGreen = tft.color565(2, 63, 2);


//color themes

uint16_t backrndColor = 0x0000;
uint16_t contrastColor = 0x0000;

int colorTheme = 2;

void Menu_UpdateTheme()
{
    switch (colorTheme)
    {
        case 0:
            backrndColor = DarkRed;
            contrastColor = LightRed;
            break;

        case 1:
            backrndColor = DarkBlue;
            contrastColor = LightBlue;
            break; 

        case 2:
            backrndColor = DarkGreen;
            contrastColor = LightGreen;
            break;    
    }    
}


void Menu_Init() {
    selectedLayer = layers_getActive();
}

void Menu_DrawHome() {

    tft.fillScreen(backrndColor);

    //delay(1000);

    Menu_DrawRect(ENC_XORIGIN, ENC_YORIGIN, ENC_XLIM, ENC_YLIM, ENC_GAP, ENC_RAD, contrastColor);

    //delay(1000);

    Menu_DrawRect(TIT_XORIGIN, TIT_YORIGIN, TIT_XLIM, TIT_YLIM, TIT_GAP, TIT_RAD, contrastColor);

    //delay(1000);

    Menu_DrawRectGrid(BUT_XORIGIN, BUT_YORIGIN, BUT_XLIM, BUT_YLIM, BUT_GAP, BUT_ROW, 
        BUT_COL, BUT_RAD, contrastColor);

    //delay(1000);

    Serial.println("Finished Drawing Rect");
        
    Menu_WriteInRect(ENC_XORIGIN, ENC_YORIGIN, ENC_XLIM, ENC_YLIM,
         ENC_TEXTSIZE, TEXT_COLOR, testheader[0][0]);

    Menu_WriteInRect(TIT_XORIGIN, TIT_YORIGIN, TIT_XLIM, TIT_YLIM,
         TIT_TEXTSIZE, TEXT_COLOR, testheader[0][1]);

    Menu_WriteInGrid(BUT_XORIGIN, BUT_YORIGIN, BUT_XLIM, BUT_YLIM, 
        BUT_ROW, BUT_COL, BUT_TEXTSIZE, TEXT_COLOR, testmap);




}



// HELPER FUNCTIONS


void Menu_DrawRectGrid(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, 
uint16_t gap, uint16_t row, uint16_t col, uint16_t radius, uint16_t color){

    uint16_t rectW0 = ( (X1 - X0) / col );

    uint16_t rectH0 = ( (Y1 - Y0) / row );



        for (int col_i = 0; col_i < col; col_i++){

        uint16_t rectX0 = X0 + (rectW0 * col_i) + (gap / 2);

        uint16_t rectW1 = rectW0 - gap;



            for(int row_i = 0; row_i < row; row_i++){

            uint16_t rectY0 = Y0 + (rectH0 * row_i) + (gap / 2);

            uint16_t rectH1 = rectH0 - gap;

            tft.fillRoundRect(rectX0, rectY0, rectW1, rectH1, radius, color);

        
            }

        }

}



void Menu_DrawRect(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, 
uint16_t gap, uint16_t radius, uint16_t color){

    uint16_t rectW0 = (X1 - X0) ;

    uint16_t rectH0 = (Y1 - Y0) ;


    uint16_t rectX0 = X0 + (gap / 2);

    uint16_t rectW1 = rectW0 - gap;


    uint16_t rectY0 = Y0 + (gap / 2);

    uint16_t rectH1 = rectH0 - gap;

    tft.fillRoundRect(rectX0, rectY0, rectW1, rectH1, radius, color);

}

void Menu_WriteInRect(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1,
    uint8_t size, uint16_t color, const char *text){
 
    uint16_t textW = 6 * (strlen(text) * size);

    uint16_t textH = 8 * size;

    uint16_t strXpos = X0 + ((X1 - X0) - textW) / 2 ;

    uint16_t strYpos = Y0 + ((Y1 - Y0) - textH) / 2 ;

    Serial.println("Setting text size");
    tft.setTextSize(size);

    Serial.println("Setting text color");
    tft.setTextColor(color);

    Serial.println("Setting cursor");
    tft.setCursor(strXpos, strYpos);

    Serial.println("Printing text");
    tft.println(text);

    Serial.println("Finished printing text");
}


void Menu_WriteInGrid(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, 
    uint16_t row, uint16_t col, uint8_t size, uint16_t color, const char *text[][4]){
    
    uint16_t rectW0 = ( (X1 - X0) / col );

    uint16_t rectH0 = ( (Y1 - Y0) / row );



        for (int col_i = 0; col_i < col; col_i++){

        uint16_t rectX0 = X0 + (rectW0 * col_i);

        uint16_t rectX1 = rectX0 + rectW0;


            for(int row_i = 0; row_i < row; row_i++){

            uint16_t rectY0 = Y0 + (rectH0 * row_i);
            uint16_t rectY1 = rectY0 + rectH0;

            const char *button_text = text[row_i][col_i];

            Menu_WriteInRect(rectX0, rectY0, rectX1, rectY1,
            size, color, button_text);

        
            }

        }

    }