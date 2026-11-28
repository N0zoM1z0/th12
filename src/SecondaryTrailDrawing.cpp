#include "SecondaryTrailCallbacks.hpp"
#include "ScenePrimitives.hpp"

typedef char SecondaryTrailDrawPointLayout[(
    sizeof(SecondaryTrailPoint)==sizeof(ScenePrimitivePoint) &&
    offsetof(SecondaryTrailPoint,x)==offsetof(ScenePrimitivePoint,x) &&
    offsetof(SecondaryTrailPoint,y)==offsetof(ScenePrimitivePoint,y))?1:-1];

int __fastcall DrawSecondaryTrailEffect(SceneAnimationVmView *vm)
{
    RenderBatchView *renderer=g_RenderBatch;
    SecondaryTrailEffectView *effect=static_cast<SecondaryTrailEffectView *>(vm->generatedVertices);
    renderer->ApplyAnimationVmWorldState(reinterpret_cast<AnimationVmView *>(vm));
    DrawScenePolyline(reinterpret_cast<const ScenePrimitivePoint *>(effect->points),
        &effect->colors[0].value,effect->time.current);
    return 0;
}
