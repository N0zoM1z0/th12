#include "ReferenceEmitterMotion.hpp"

extern "C" void __stdcall ReferenceEmitterMotionProbe(ReferenceActiveEmitter *emitter, int trailing)
{
    if (trailing)
        UpdateReferenceTrailingEmitter(emitter);
    else
        UpdateReferenceOrbitingEmitter(emitter);
}
