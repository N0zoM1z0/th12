#include "AsciiSceneLifetime.hpp"

void __stdcall AdvanceAsciiTextQueue(AsciiSceneView *self);

int __fastcall AsciiTextQueueUpdateCallback(void *context)
{
    AsciiSceneView *self = static_cast<AsciiSceneView *>(context);
    AdvanceAsciiTextQueue(self);
    ++self->unknown18fb0;
    return 1;
}
