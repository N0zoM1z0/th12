#include "AnimationStripTexture.hpp"

extern "C" int __stdcall AnimationStripTextureProbe(AnimationDrawVmView *vm,
    RenderVertex *vertices, int count, int alongV)
{
    if (alongV) return FillAnimationStripAlongV(vm, vertices, count);
    return FillAnimationStripAlongU(vm, vertices, count);
}
