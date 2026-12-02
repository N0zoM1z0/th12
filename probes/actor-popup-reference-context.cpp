#include "ActorPopupDrawing.hpp"
#include "SessionReferencesLifetime.hpp"
#include "StageSceneStorage.hpp"
#include "AnimationDrawing.hpp"
#include <new>

extern "C" int __stdcall ActorPopupDrawingProbe(ActorPopupDrawingOwner *,
    int (__fastcall **)(void *), int, RenderBatchView *, AnimationVmView *,
    CameraVector *, CameraVector *, CameraVector *, CameraVector *, unsigned int,
    const RenderVertex *, AnimationFloatPair *);

// The actual 4B4514 publisher, Stage VM address escapes and registered drawing
// graph. Independent owner inputs; this diagnostic anchor image is never run.
extern "C" int __stdcall ActorPopupReferenceProbe(int operation,
    SessionReferencesLifetimePrefixView *reference, StageSceneStorageView *stage,
    ActorPopupDrawingOwner *owner, int (__fastcall **callback)(void *), int kind,
    RenderBatchView *renderer, AnimationVmView *vm, CameraVector *first,
    CameraVector *second, CameraVector *third, CameraVector *fourth,
    unsigned int flags, const RenderVertex *quad, AnimationFloatPair *uv)
{
    if (operation == 0)
    {
        new (reference) SessionReferencesLifetimePrefixView;
        return 0;
    }
    if (operation == 1)
    {
        new (stage) StageSceneStorageView;
        return 0;
    }
    return ActorPopupDrawingProbe(owner, callback, kind, renderer, vm,
        first, second, third, fourth, flags, quad, uv);
}
