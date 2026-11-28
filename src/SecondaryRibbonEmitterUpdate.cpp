#include "SecondaryRibbonEmitter.hpp"
#include "SecondaryRibbonEffect.hpp"
#include "SecondaryEffectFactory.hpp"
#include "SoundEffectEnqueue.hpp"
#include <math.h>
#include <string.h>
#pragma intrinsic(fabs)

int __fastcall UpdateSecondaryRibbonEmitter(SceneAnimationVmView *vm)
{
    SecondaryRibbonEmitterView *effect =
        static_cast<SecondaryRibbonEmitterView *>(vm->generatedVertices);
    if (effect->time.current < 300)
    {
        effect->position = vm->offset;
        if (effect->time.current != effect->time.previous && effect->time.current % 4 == 0)
        {
            QueuePositionedSound(28, effect->position.x);
            SecondaryRibbonInput input;
            memcpy(&input, &effect->position, sizeof(CameraVector));
            input.reference = effect->position;
            input.x = input.x + effect->offsets[1];
            input.angle = -1.57079637f;
            effect->offsets[1] = effect->speeds[1] + effect->offsets[1];
            float absolute = static_cast<float>(fabs(static_cast<double>(effect->offsets[1])));
            if (absolute >= 24.0f)
                effect->speeds[1] = static_cast<float>(effect->speeds[1] * -1.0);
            CreateSecondaryRetainedEffect(3, &input);

            memcpy(&input, &effect->position, sizeof(CameraVector));
            input.reference = effect->position;
            input.x = effect->offsets[0] + input.x;
            input.angle = -1.57079637f;
            effect->offsets[0] = effect->speeds[0] + effect->offsets[0];
            // The native second bounce deliberately reads offset1 again.
            absolute = static_cast<float>(fabs(static_cast<double>(effect->offsets[1])));
            if (absolute >= 24.0f)
                effect->speeds[0] = static_cast<float>(effect->speeds[0] * -1.0);
            CreateSecondaryRetainedEffect(3, &input);
        }
        AdvanceStageTimer(&effect->time);
        return 0;
    }
    return 1;
}
