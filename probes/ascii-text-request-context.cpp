#include "AsciiTextDrawing.hpp"
#include "AsciiGlyphSprite.hpp"
#include "AnimationDrawing.hpp"
#include "StageSceneDrawing.hpp"

extern "C" int __stdcall AnimationDrawingProbe(int, RenderBatchView *, AnimationVmView *,
    CameraVector *, CameraVector *, CameraVector *, CameraVector *, unsigned int,
    const RenderVertex *, AnimationFloatPair *);

// Actual text callers and independent drawing/glyph inputs. The diagnostic
// address-anchor image is never executed.
extern "C" int __stdcall AsciiTextRequestProbe(AsciiSceneView *scene, AsciiQueuedText *request,
    int pass, StagePerspectiveCameraView *camera, int kind, RenderBatchView *renderer,
    AnimationVmView *vm, CameraVector *first, CameraVector *second, CameraVector *third,
    CameraVector *fourth, unsigned int flags, const RenderVertex *quad,
    AnimationFloatPair *uv, AnimationSpriteView *sprite, const CameraVector *position,
    const char *format)
{
    BindAsciiGlyphSprite(reinterpret_cast<SceneAnimationVmView *>(vm), sprite);
    ApplyStagePerspectiveCamera(camera);
    scene->DrawTextFormat(position, format, pass, kind);
    DrawAsciiTextRequest(scene, request);
    DrawAsciiTextPass(scene, pass);
    if (pass) return DrawAsciiTextOverlay(scene);
    return AnimationDrawingProbe(kind, renderer, vm, first, second, third, fourth, flags, quad, uv);
}
