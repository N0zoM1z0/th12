#include "AsciiTextQueue.hpp"
#include <stdarg.h>
#include <stdio.h>

void AsciiSceneView::QueueSmallTextFormat(const CameraVector *position, const char *format, ...)
{
    char text[256];
    va_list arguments;
    va_start(arguments,format);
    vsprintf(text,format,arguments);
    QueueText(position,text);
    AsciiTextQueueFields &queue=*reinterpret_cast<AsciiTextQueueFields *>(this);
    queue.requests[queue.count-1].font=1;
    va_end(arguments);
}
