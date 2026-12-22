#include "Encoder.h"


//pinout
#define ENC_A 5 //Labelled D5, GPIO5
#define ENC_B 6 //Labelled D6, GPIO6 

#define STEPS_PER_EVENT 2

static uint8_t prevState;
static int8_t accumulator = 0;

static const int8_t transitionTable[16] = {
/* new AB →  00   01   10   11    
old AB↓ */
/*00*/        0,   1,  -1,   0,   
/*01*/       -1,   0,   0,   1,
/*10*/        1,   0,   0,  -1,
/*11*/        0,  -1,   1,   0, 

};


void Encoder_Init(){

    pinMode(ENC_A, INPUT_PULLUP);
    pinMode(ENC_B, INPUT_PULLUP);

    prevState = (digitalRead(ENC_A) << 1)
                | digitalRead(ENC_B);

    accumulator = 0;

}

EncoderEvent Encoder_CheckEvents(){

    uint8_t currentState = (digitalRead(ENC_A) << 1)
                           | digitalRead(ENC_B);
    
    uint8_t transition = (prevState << 2)
                          | currentState;

    // Invalid transitions

    if ((prevState ^ currentState) == 0b11) {
        accumulator = 0;
    }

    else {
        accumulator += transitionTable[transition];
    }

    prevState = currentState;

    if (accumulator >= STEPS_PER_EVENT) {
        accumulator = 0;
        return ENC_CW;
    }

    if (accumulator <= -STEPS_PER_EVENT) {
        accumulator = 0;
        return ENC_CCW;
    }

    return ENC_NONE;
}