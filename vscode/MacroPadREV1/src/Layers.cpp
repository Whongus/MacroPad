#include "Layers.h"

static int activeLayer = layer_default;

static const char* layerNames[num_layers] = {
    "Default",
    "Media",
    "Gaming",
    "Editing",
    "Stuff"
};



void Layers_setActive(int layer) {
    if (layer < 0 || layer >= num_layers)
    {
        return;
    }

    activeLayer = layer; 
}

int Layers_getActive() {
    return activeLayer;
}

const char* Layers_getName(int layer) {
    if (layer < 0 || layer >= num_layers)
    {
        return "invalid";
    }

    return layerNames[layer];
}

