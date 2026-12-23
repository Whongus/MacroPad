#pragma once

enum Layer {
    layer_default,
    layer_media,
    layer_gaming,
    layer_editiing,
    layer_stuff,

    num_layers
};

void Layers_setActive(int layer);

int Layers_getActive();

const char* Layers_getName(int layer);
