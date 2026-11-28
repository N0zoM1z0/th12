#include "AsciiTextQueue.hpp"

// Real independent input contexts; never execute the address-anchor image.
extern "C" void __stdcall AsciiTextQueueProbe(AsciiSceneView *self,
    const CameraVector *position, const char *format, int integer, double real,
    const char *text, int mode)
{
    if (mode) self->QueueText(position, text);
    else self->QueueTextFormat(position, format, integer, real, text);
}
