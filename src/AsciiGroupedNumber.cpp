#include "AsciiGroupedNumber.hpp"
#include <stdio.h>

extern const char g_AsciiNumberFormat[], g_AsciiThousandsFormat[], g_AsciiMillionsFormat[];

void DrawGroupedAsciiNumber(int value, const CameraVector *position)
{
    char text[256];
    AsciiSceneView *scene = g_AsciiScene;
    if (value < 1000)
        sprintf(text, g_AsciiNumberFormat, value);
    else if (value < 1000000)
        sprintf(text, g_AsciiThousandsFormat, value / 1000, value % 1000);
    else if (value < 1000000000)
        sprintf(text, g_AsciiMillionsFormat, value / 1000000 % 1000,
            value / 1000 % 1000, value % 1000);
    scene->DrawTextFormat(position, text);
}
