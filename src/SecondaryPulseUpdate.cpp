#include "SecondaryPulseEffect.hpp"
#include "SecondaryEffectFactory.hpp"

int __fastcall UpdateSecondaryPulseEffect(SceneAnimationVmView *vm)
{
    SecondaryPulseEffectView *effect=static_cast<SecondaryPulseEffectView *>(vm->generatedVertices);
    if(effect->time.current<50)
    {
        if(effect->time.current!=effect->time.previous)
        {
            CreateSecondaryRetainedEffect(1,&effect->position);
            CreateSecondaryRetainedEffect(1,&effect->position);
        }
        effect->radius=static_cast<float>(effect->radius-1.5);
        effect->edge.bytes.alpha+=3;
        AdvanceStageTimer(&effect->time);
        return 0;
    }
    return 1;
}
