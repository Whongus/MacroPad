#ifndef ENCODER_H
#define ENCODER_H

#include <Arduino.h>

enum EncoderEvent {
    ENC_NONE,
    ENC_CW,
    ENC_CCW,

};

void Encoder_Init();
EncoderEvent Encoder_CheckEvents();




#endif 