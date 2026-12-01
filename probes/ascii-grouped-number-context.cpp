#include "AsciiGroupedNumber.hpp"
#include "AsciiTextDrawing.hpp"
#include "AsciiGlyphSprite.hpp"
#include "AnimationDrawing.hpp"
#include "StageSceneDrawing.hpp"

extern "C" int __stdcall AsciiTextRequestProbe(AsciiSceneView *scene, AsciiQueuedText *request,
    int pass, StagePerspectiveCameraView *camera, int kind, RenderBatchView *renderer,
    AnimationVmView *vm, CameraVector *first, CameraVector *second, CameraVector *third,
    CameraVector *fourth, unsigned int flags, const RenderVertex *quad,
    AnimationFloatPair *uv, AnimationSpriteView *sprite, const CameraVector *position,
    const char *format);

extern "C" int __stdcall AsciiGroupedNumberProbe(AsciiSceneView *scene, AsciiQueuedText *request,
    int pass, StagePerspectiveCameraView *camera, int kind, RenderBatchView *renderer,
    AnimationVmView *vm, CameraVector *first, CameraVector *second, CameraVector *third,
    CameraVector *fourth, unsigned int flags, const RenderVertex *quad,
    AnimationFloatPair *uv, AnimationSpriteView *sprite, const CameraVector *position,
    const char *format)
{
    DrawGroupedAsciiNumber(pass, position);
    return AsciiTextRequestProbe(scene, request, pass, camera, kind, renderer, vm,
        first, second, third, fourth, flags, quad, uv, sprite, position, format);
}
