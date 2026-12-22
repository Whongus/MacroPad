#include <Arduino.h>

#pragma once


//Menu_Init does something... i think
void Menu_Init();


//Menu_UpdateTheme sets the color theme for the display
void Menu_UpdateTheme();


//Menu_DrawHome calls several functions to generate the homescreen.
//Displays the active layer aswell as the keymap.
void Menu_DrawHome();

//Menu_DrawLayerList draws the layer selection page
void Menu_DrawLayerList();

//Menu_DrawSelect draws over the layer list page to display which 
//layer is highlighted for selection
void Menu_DrawSelect();



// Menu_DrawRectGrid draws an array of rectangles of user defined size and postitioning
// X0 and Y0 define the origin of the grid which is the top left corner of the array
// X1 and Y1 define the end point of the grid which is the bottom right corner of the array
// gap defines the number of pixels between each rectangle within the array
// row defines the number of rows, col defines the number of columns  
template<size_t row,size_t col>
void Menu_DrawRectGrid(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, 
uint16_t gap, uint16_t radius, uint16_t color, const char *(&text)[row][col]);


// Menu_DrawRectGrid draws a single rectangle with a specified gap, 
// this is equivalent to Menu_DrawRectGrid if the rows and columns were specified to be 1
void Menu_DrawRect(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, 
uint16_t gap, uint16_t radius, uint16_t color);                   


//Menu_WriteInRect centers a string within a given bounding box
void Menu_WriteInRect(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1,
    uint8_t size, uint16_t color, const char *text);


//Menu_WriteInGrid forms an array of rectangles and centers a given string within each
//of the arrays rectangles. Functions similarly to Menu_DrawRectGrid
template<size_t row, size_t col>
void Menu_WriteInGrid(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1,
uint8_t size, uint16_t color, const char *(&text)[row][col]);


template<size_t row, size_t col>
void Menu_DrawSelectNext(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, 
uint16_t gap, uint16_t radius, uint16_t color, uint16_t prevColor, int8_t curLay, int8_t prevLay, 
uint8_t size, uint16_t textColor, uint16_t prevTextColor,const char *(&text)[row][col]);