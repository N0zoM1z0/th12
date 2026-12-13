#include "ReferenceEmitterCallbacks.hpp"

extern "C" int __stdcall ReferenceEmitterCallbacksProbe(ReferenceActiveEmitter *emitter, int trailing)
{
    if (trailing)
        return InvokeReferenceTrailingEmitter(emitter);
    return InvokeReferenceOrbitingEmitter(emitter);
}
