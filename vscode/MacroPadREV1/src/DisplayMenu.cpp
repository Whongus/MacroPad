#include "DisplayMenu.h"
#include "Layers.h"
#include "Encoder.h"
#include <string.h>
#include <Adafruit_ST7789.h>
#include "Keymaps.h"

extern Adafruit_ST7789 tft;

static int8_t layerSelected = 0;


//DEFINES

    //HOMESCREEN

        #define TEXT_COLOR ST77XX_WHITE
        #define HIGHLIGHT_TEXT_COLOR backrndColor
        #define HIGHLIGHT_COLOR

        //BUTTON LAYOUT
        #define BUT_XORIGIN 0
        #define BUT_YORIGIN 80
        #define BUT_XLIM 320 
        #define BUT_YLIM 240
        #define BUT_GAP 6
        #define BUT_ROW 4
        #define BUT_COL 4
        #define BUT_RAD 5
        #define BUT_TEXTSIZE 2
        //ENCODER
        #define ENC_XORIGIN 0
        #define ENC_YORIGIN 0
        #define ENC_XLIM 80 
        #define ENC_YLIM 80
        #define ENC_RAD 30
        #define ENC_GAP 6
        #define ENC_TEXTSIZE 2
        //TITLE
        #define TIT_XORIGIN 100
        #define TIT_YORIGIN 10
        #define TIT_XLIM 300
        #define TIT_YLIM 70
        #define TIT_RAD 5
        #define TIT_GAP 6
        #define TIT_TEXTSIZE 3
    
    //LAYER SCREEN
        //LIST TITLE
        #define LAY_TIT_XORIGIN 40
        #define LAY_TIT_YORIGIN 0
        #define LAY_TIT_XLIM 280
        #define LAY_TIT_YLIM 30

        //LIST LAYOUT
        #define LAY_XORIGIN 0
        #define LAY_YORIGIN 40
        #define LAY_XLIM 320
        #define LAY_YLIM 240    
        #define LAY_GAP 6
        #define LAY_ROW 5
        #define LAY_COL 1
        #define LAY_RAD 5
        #define LAY_TEXTSIZE 2

static const char *testlayerheader[1][2] =
{
    {"Layer Selection", "1/1"},

};


static const char *testlayer[LAY_ROW][LAY_COL] =
{
    {Layers_getName(0)},
    {Layers_getName(1)},
    {Layers_getName(2)},
    {Layers_getName(3)},
    {Layers_getName(4)}
};


static const char *testheader[LAY_ROW][2] =
{
    {Keymaps_GetLabel(4, 0), Layers_getName(0)},
    {Keymaps_GetLabel(4, 0), Layers_getName(1)},
    {Keymaps_GetLabel(4, 0), Layers_getName(2)},
    {Keymaps_GetLabel(4, 0), Layers_getName(3)},
    {Keymaps_GetLabel(4, 0), Layers_getName(4)},
};

static const char *testmap[BUT_ROW][BUT_COL] =  {};
        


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

int colorTheme = 0;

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
    layerSelected = Layers_getActive();
}

static void Menu_UpdateMap() {

    for (int row = 0; row < BUT_ROW; row++) {

        for (int col = 0; col < BUT_COL; col++) {

            testmap[row][col] = Keymaps_GetLabel(row, col);

        }
    }
}


void Menu_DrawHome() {

    Keymaps_getActive();
    Menu_UpdateMap();

    //clear image
    tft.fillScreen(backrndColor);


    //delay(1000);

    //draw encoder rectangle
    Menu_DrawRect(ENC_XORIGIN, ENC_YORIGIN, ENC_XLIM, ENC_YLIM, ENC_GAP, ENC_RAD, contrastColor);

    //delay(1000);

    //draw title rectangle
    Menu_DrawRect(TIT_XORIGIN, TIT_YORIGIN, TIT_XLIM, TIT_YLIM, TIT_GAP, TIT_RAD, contrastColor);

    //delay(1000);

    //draw button grid
    Menu_DrawRectGrid(BUT_XORIGIN, BUT_YORIGIN, BUT_XLIM, BUT_YLIM, BUT_GAP, 
    BUT_RAD, contrastColor, testmap);

    //delay(1000);

    //Serial.println("Finished Drawing Rect");
        

    //write text in encoder rectangle
    Menu_WriteInRect(ENC_XORIGIN, ENC_YORIGIN, ENC_XLIM, ENC_YLIM,
    ENC_TEXTSIZE, TEXT_COLOR, testheader[Layers_getActive()][0]);

    //write text in title rectangle
    Menu_WriteInRect(TIT_XORIGIN, TIT_YORIGIN, TIT_XLIM, TIT_YLIM,
    TIT_TEXTSIZE, TEXT_COLOR, testheader[Layers_getActive()][1]);

    //write text in button grid
    Menu_WriteInGrid(BUT_XORIGIN, BUT_YORIGIN, BUT_XLIM, BUT_YLIM, 
    BUT_TEXTSIZE, TEXT_COLOR, testmap);

}




void Menu_DrawLayerList() {
    //clear image
    tft.fillScreen(backrndColor);

    Menu_DrawRect(LAY_TIT_XORIGIN, LAY_TIT_YORIGIN, LAY_TIT_XLIM, LAY_TIT_YLIM,
    LAY_GAP, LAY_RAD, contrastColor);

    Menu_WriteInRect(LAY_TIT_XORIGIN, LAY_TIT_YORIGIN, LAY_TIT_XLIM, LAY_TIT_YLIM,
    LAY_TEXTSIZE, TEXT_COLOR, testlayerheader[0][0]);
   
    Menu_DrawRectGrid(LAY_XORIGIN, LAY_YORIGIN, LAY_XLIM, LAY_YLIM, LAY_GAP, 
    LAY_RAD, contrastColor, testlayer);


    Menu_WriteInGrid(LAY_XORIGIN, LAY_YORIGIN, LAY_XLIM, LAY_YLIM, 
    LAY_TEXTSIZE, TEXT_COLOR, testlayer);


    int8_t curLayer = layerSelected;
    int8_t prevLayer = layerSelected;


     
    Menu_DrawSelectNext(LAY_XORIGIN, LAY_YORIGIN, LAY_XLIM, LAY_YLIM, LAY_GAP, 
        LAY_RAD, ST77XX_WHITE, contrastColor, curLayer, prevLayer, 
        LAY_TEXTSIZE, HIGHLIGHT_TEXT_COLOR, TEXT_COLOR, testlayer);

   

}





void Menu_DrawSelect() {

    EncoderEvent encEvent = Encoder_CheckEvents();

    int8_t curLayer = layerSelected;
    int8_t prevLayer = layerSelected;


    switch (encEvent) {

        case (ENC_CW):

            prevLayer = curLayer;

            layerSelected += 1;
            if(layerSelected >= LAY_ROW){
                layerSelected = 0;
            }

            curLayer = layerSelected;

            Layers_setActive(curLayer);


            Menu_DrawSelectNext(LAY_XORIGIN, LAY_YORIGIN, LAY_XLIM, LAY_YLIM, LAY_GAP, 
            LAY_RAD, ST77XX_WHITE, contrastColor, curLayer, prevLayer, 
            LAY_TEXTSIZE, HIGHLIGHT_TEXT_COLOR, TEXT_COLOR, testlayer);

            Serial.println("curLayer: " + String(curLayer) + " prevLayer: " + String(prevLayer));
            break;


        case (ENC_CCW):

            prevLayer = curLayer;

            layerSelected -= 1;
            if(layerSelected < 0){
                layerSelected = LAY_ROW -1;
            }

            curLayer = layerSelected;

            Layers_setActive(curLayer);

            Menu_DrawSelectNext(LAY_XORIGIN, LAY_YORIGIN, LAY_XLIM, LAY_YLIM, LAY_GAP, 
            LAY_RAD, ST77XX_WHITE, contrastColor, curLayer, prevLayer, 
            LAY_TEXTSIZE, HIGHLIGHT_TEXT_COLOR, TEXT_COLOR, testlayer);

            Serial.println("curLayer: " + String(curLayer) + " prevLayer: " + String(prevLayer));
            break;

            
        case (ENC_NONE):
            //Serial.println("No event");
            break;
   
    }    

}


// HELPER FUNCTIONS

template<size_t row,size_t col>
void Menu_DrawRectGrid(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, 
uint16_t gap, uint16_t radius, uint16_t color, const char *(&text)[row][col]){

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
 
    uint16_t textW = 6 * (strlen(text) * size); //default font is 6 pixels wide per character

    uint16_t textH = 8 * size; //default font is 8 pixels tall per character

    uint16_t strXpos = X0 + ((X1 - X0) - textW) / 2 ;

    uint16_t strYpos = Y0 + ((Y1 - Y0) - textH) / 2 ;

    //Serial.println("Setting text size");
    tft.setTextSize(size);

    //Serial.println("Setting text color");
    tft.setTextColor(color);

    //Serial.println("Setting cursor");
    tft.setCursor(strXpos, strYpos);

    //Serial.println("Printing text");
    tft.println(text);

    //Serial.println("Finished printing text");
}


template<size_t row, size_t col>
void Menu_WriteInGrid(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1,
uint8_t size, uint16_t color, const char *(&text)[row][col]){
    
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

template<size_t row, size_t col>
void Menu_DrawSelectNext(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, 
uint16_t gap, uint16_t radius, uint16_t color, uint16_t prevColor, int8_t curLay, int8_t prevLay, 
uint8_t size, uint16_t textColor, uint16_t prevTextColor,const char *(&text)[row][col]){

//take lay_defines, make variables which represent individual rectangles

uint16_t curRectX0 = X0;

uint16_t curRectY0 = Y0 + ((LAY_YLIM - LAY_YORIGIN) / LAY_ROW) * curLay;

uint16_t curRectX1 = X1;

uint16_t curRectY1 = curRectY0 + ((LAY_YLIM - LAY_YORIGIN) / LAY_ROW);

uint16_t prevRectX0 = X0;

uint16_t prevRectY0 = Y0 + ((LAY_YLIM - LAY_YORIGIN) / LAY_ROW) * prevLay;

uint16_t prevRectX1 = X1;

uint16_t prevRectY1 = prevRectY0 + ((LAY_YLIM - LAY_YORIGIN) / LAY_ROW);

Menu_DrawRect(prevRectX0, prevRectY0, prevRectX1, prevRectY1, 
gap, radius, prevColor);

Menu_WriteInRect(prevRectX0, prevRectY0, prevRectX1, prevRectY1,
size, prevTextColor, text[prevLay][0]);

Menu_DrawRect(curRectX0, curRectY0, curRectX1, curRectY1, 
gap, radius, color);

Menu_WriteInRect(curRectX0, curRectY0, curRectX1, curRectY1,
size, textColor, text[curLay][0]);

}