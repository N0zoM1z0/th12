#include "SecondaryPulseEffect.hpp"
#include "ScenePrimitives.hpp"

int __fastcall DrawSecondaryPulseEffect(SceneAnimationVmView *vm)
{
    RenderBatchView *renderer=g_RenderBatch;
    SecondaryPulseEffectView *effect=static_cast<SecondaryPulseEffectView *>(vm->generatedVertices);
    renderer->ApplyAnimationVmWorldState(reinterpret_cast<AnimationVmView *>(vm));
    DrawScenePrimitive15(g_RenderBatch,effect->center.value,
        effect->position.x,effect->position.y,effect->radius,0.0f,32,effect->edge.value);
    return 0;
}
