#include "SessionHostDrawing.hpp"
#include "AsciiSceneLifetime.hpp"
#include <stdio.h>

void __stdcall QueueAsciiGroupedNumber(const CameraVector *position, int value)
{
    char text[256];
    AsciiSceneView *ascii = g_AsciiScene;
    if (value < 1000)
        sprintf(text, "%d", value);
    else if (value < 1000000)
        sprintf(text, "%d,%.3d", value / 1000, value % 1000);
    else if (value < 1000000000)
        sprintf(text, "%d,%.3d,%.3d", value / 1000000 % 1000, value / 1000 % 1000, value % 1000);
    else
        sprintf(text, "%d,%.3d,%.3d,%.3d", value / 1000000000 % 1000,
            value / 1000000 % 1000, value / 1000 % 1000, value % 1000);
    ascii->QueueText(position, text);
}
