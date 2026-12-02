#include "ActorPopupDrawing.hpp"
#include "ActorPopupDrawingCallback.hpp"
#include "AnimationDrawing.hpp"

extern "C" int __stdcall AnimationDrawingProbe(int, RenderBatchView *, AnimationVmView *,
    CameraVector *, CameraVector *, CameraVector *, CameraVector *, unsigned int,
    const RenderVertex *, AnimationFloatPair *);

// The initializer registers the actual fastcall facade, not the stack drawing
// provider. Keep that callback edge and its real normal-COFF callee binding.
extern "C" int __stdcall ActorPopupDrawingProbe(ActorPopupDrawingOwner *owner,
    int (__fastcall **callback)(void *), int kind, RenderBatchView *renderer,
    AnimationVmView *vm, CameraVector *first, CameraVector *second, CameraVector *third,
    CameraVector *fourth, unsigned int flags, const RenderVertex *quad, AnimationFloatPair *uv)
{
    *callback = ActorPopupDrawingCallback;
    ActorPopupDrawingCallback(owner);
    return AnimationDrawingProbe(kind, renderer, vm, first, second, third, fourth, flags, quad, uv);
}
