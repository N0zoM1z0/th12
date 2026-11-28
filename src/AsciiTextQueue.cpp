#include "AsciiTextQueue.hpp"
#include <stdarg.h>
#include <stdio.h>

void AsciiSceneView::QueueText(const CameraVector *position, const char *text)
{
    AsciiTextQueueFields &queue = *reinterpret_cast<AsciiTextQueueFields *>(this);
    int index = queue.count;
    if (index >= 320) return;
    AsciiQueuedText &request = queue.requests[index];
    queue.count = index + 1;
    strcpy(request.text, text);
    request.position = *position;
    request.color = selectedIndex;
    request.scaleX = scaleX; request.scaleY = scaleY;
    request.flags = unknown18f8c;
    const unsigned int *values = reinterpret_cast<const unsigned int *>(unknown18f94);
    request.font = values[1]; request.value124 = values[0];
    request.value128 = values[2]; request.value12c = values[3];
    request.mode = mode; request.alignment = alignment;
}

void AsciiSceneView::QueueTextFormat(const CameraVector *position, const char *format, ...)
{
    char text[256];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(text, format, arguments);
    QueueText(position, text);
    va_end(arguments);
}
