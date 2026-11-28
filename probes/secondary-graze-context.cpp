#include "SecondaryGraze.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundEffectEnqueue.hpp"

// Independent actual lower inputs retain the script/sound/publication contracts
// instead of specializing every call to this one graze path. Never execute this
// address-anchor image as a game or as a source-semantic test.
extern "C" unsigned int __stdcall SecondaryGrazeProbe(int operation,
    const CameraVector *position,SceneAnimationFileView *file,
    SceneAnimationVmView *vm,int value)
{
    switch(operation)
    {
    case 0: RegisterSecondaryGraze(position);break;
    case 1: file->BindScript(vm,value);break;
    case 2: QueuePositionedSound(value,position->x);break;
    case 3: return PublishSceneVmPrimaryBack(vm).value;
    }
    return 0;
}
