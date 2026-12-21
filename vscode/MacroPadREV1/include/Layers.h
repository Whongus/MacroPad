#pragma once

enum Layer {
    layer_default,
    layer_media,
    layer_gaming,
    layer_editiing,

    num_layers
};

void layers_setActive(int layer);
int layers_getActive();
const char* layers_getName(int layer);
