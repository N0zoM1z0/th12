#include "TitleOptionsPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "AnimationSpriteBinding.hpp"
#include "AnimationVmBindings.hpp"
#include "SoundQueue.hpp"

extern "C" int __stdcall TitleOptionsDisplayProbe(int operation, TitleSceneView *scene,
    RenderBatchView *renderer, unsigned int id, AnimationDocumentView *file,
    AnimationVmView *vm, int sprite, SoundManagerQueueView *sound, int opcode,
    int value, const char *text)
{
    switch (operation)
    {
    case 0: return UpdateTitleState3(scene);
    case 1: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    case 2: return file->BindSprite(vm, sprite);
    default: EnqueueSoundCommand(sound, opcode, value, text); break;
    }
    return 0;
}
