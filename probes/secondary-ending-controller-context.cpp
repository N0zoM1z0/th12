#include "SecondaryEndingController.hpp"
#include "SecondaryActorFactory.hpp"
#include "SecondaryEffectFactory.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundEffectEnqueue.hpp"

typedef int (__fastcall *EndingCallback)(SecondaryActorConstructionView *);
extern "C" unsigned int __stdcall SecondaryEndingControllerProbe(int operation,
    const char *name, const SecondaryActorCreationParameters *parameters,
    const CameraVector *position, int type, float angle, float speed,
    SecondaryEffectDescriptor *descriptor, EndingCallback *callback,
    void *file, int script, SceneAnimationVmView *vm)
{
    switch (operation)
    {
    case 0: RunSecondaryEndingController(); return 0;
    case 1: *callback = SecondaryActorEndingCallback; return 0;
    case 2: return reinterpret_cast<unsigned int>(CreateSecondaryActor(name, parameters));
    case 3: return reinterpret_cast<unsigned int>(CreateSecondaryItem(type, position, angle, speed));
    case 4: return CreateSecondaryRetainedEffect(type, position).value;
    case 5: QueuePositionedSound(type, angle); return 0;
    case 6: return CreateSceneAnimationVmId(file, script, type, position, 0).value;
    case 7: reinterpret_cast<SceneAnimationFileView *>(file)->BindScript(vm, script); return 0;
    case 8: descriptor->initialize = NULL; return PublishSceneVmPrimaryBack(vm).value;
    }
    return 0;
}
