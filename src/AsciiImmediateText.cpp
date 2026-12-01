#include "AsciiTextDrawing.hpp"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

void AsciiSceneView::DrawTextFormat(const CameraVector *position, const char *format, ...)
{
    char text[256];
    AsciiQueuedText request;
    va_list arguments;
    va_start(arguments, format);
    vsprintf(text, format, arguments);
    strcpy(request.text, text);
    request.position = *position;
    request.color = selectedIndex;
    request.scaleX = scaleX; request.scaleY = scaleY;
    request.flags = unknown18f8c;
    const unsigned int *values = reinterpret_cast<const unsigned int *>(unknown18f94);
    request.font = values[1]; request.value124 = values[0];
    request.value128 = values[2]; request.value12c = values[3];
    request.mode = mode; request.alignment = alignment;
    DrawAsciiTextRequest(this, &request);
    va_end(arguments);
}
