#pragma once
#include "AsciiSceneLifetime.hpp"

struct AsciiQueuedText
{
    char text[256];
    CameraVector position;
    unsigned int color;
    float scaleX, scaleY;
    unsigned int untouched118, flags, font, value124, value128, value12c;
    int mode, alignment;
};
struct AsciiTextQueueFields
{
    unsigned char unknown000[0x97c];
    AsciiQueuedText requests[320];
    int count;
};
typedef char AsciiTextQueueLayout[(
    sizeof(AsciiQueuedText) == 0x138 &&
    offsetof(AsciiQueuedText, position) == 0x100 &&
    offsetof(AsciiQueuedText, color) == 0x10c &&
    offsetof(AsciiQueuedText, untouched118) == 0x118 &&
    offsetof(AsciiQueuedText, alignment) == 0x134 &&
    offsetof(AsciiTextQueueFields, requests) == 0x97c &&
    offsetof(AsciiTextQueueFields, count) == 0x18f7c &&
    sizeof(AsciiTextQueueFields) == offsetof(AsciiSceneView, selectedIndex)) ? 1 : -1];
