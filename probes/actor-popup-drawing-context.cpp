#include "ActorPopupDrawing.hpp"
#include "AnimationDrawing.hpp"

extern "C" int __stdcall AnimationDrawingProbe(int, RenderBatchView *, AnimationVmView *,
    CameraVector *, CameraVector *, CameraVector *, CameraVector *, unsigned int,
    const RenderVertex *, AnimationFloatPair *);

// Escaping callback address models registration without imposing a private ABI.
extern "C" int __stdcall ActorPopupDrawingProbe(ActorPopupDrawingOwner *owner,
    int (__stdcall **callback)(ActorPopupDrawingOwner *), int kind, RenderBatchView *renderer,
    AnimationVmView *vm, CameraVector *first, CameraVector *second, CameraVector *third,
    CameraVector *fourth, unsigned int flags, const RenderVertex *quad, AnimationFloatPair *uv)
{
    *callback = DrawActorInstructionPopups;
    DrawActorInstructionPopups(owner);
    return AnimationDrawingProbe(kind, renderer, vm, first, second, third, fourth, flags, quad, uv);
}
