#include "ReferenceEmitterCallbacks.hpp"
#include "ReferenceEmitterMotion.hpp"

__declspec(noinline) int __stdcall InvokeReferenceOrbitingEmitter(ReferenceActiveEmitter *emitter)
{
    UpdateReferenceOrbitingEmitter(emitter);
    return 0;
}

__declspec(noinline) int __stdcall InvokeReferenceTrailingEmitter(ReferenceActiveEmitter *emitter)
{
    UpdateReferenceTrailingEmitter(emitter);
    return 0;
}
