#include "SecondaryActorStateUpdate.hpp"
#include "SecondaryActorPosition.hpp"
#include "SecondaryActorTween.hpp"
#include "SecondaryMotion.hpp"
#include "SecondaryScriptCalls.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryActorEnding.hpp"
#include "SoundEffectEnqueue.hpp"

// Independent real inputs keep the owner and lower contracts visible. This
// diagnostic address-anchor image is not a runtime fixture or a game.
extern "C" int __stdcall SecondaryActorStateProbe(int operation,
    SecondaryActorStateView *state,SecondaryActorConstructionView *actor,
    SecondaryMotionView *motion,StageVectorTween *vectorTween,
    AnimationFloatPairTween *pairTween,CameraVector *output,
    const CameraVector *position,const CameraVector *size,float delta,int sound)
{
    switch(operation)
    {
    case 0: return UpdateSecondaryActorState(state);
    case 1: AdvanceSecondaryMotion(motion);return 0;
    case 2: ComposeSecondaryMotion(motion);return 0;
    case 3: *output=StepStageVectorTween(vectorTween);return 0;
    case 4:
        {
            AnimationFloatPair pair=StepSecondaryActorPairTween(pairTween);
            output->x=pair.x;output->y=pair.y;return 0;
        }
    case 5: return UpdateSecondaryScripts(actor,delta);
    case 6: return ComputeSecondaryDamage(position,size);
    case 7: return ClassifySecondaryContact(position,delta);
    case 8: return EndSecondaryActor(actor);
    case 9: UpdateSecondaryActorPosition(&actor->state);return 0;
    }
    QueuePositionedSound(sound,delta);return 0;
}
