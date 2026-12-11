#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "AnimationDocument.hpp"
#include "SoundQueue.hpp"

int __stdcall UpdateTitleScene(TitleSceneView *);
extern "C" int __stdcall TitleSceneUpdateProbe(int operation, TitleSceneView *scene,
    RenderBatchView *renderer, AnimationFileView *file, int page,
    SoundManagerQueueView *sound, int opcode, int track, const char *text)
{
    switch (operation)
    {
    case 0: return UpdateTitleScene(scene);
    case 1: MarkMenuFileAnimations(renderer, file); break;
    case 2: SetConfigurationMenuPage(reinterpret_cast<MenuJoystickView *>(scene), page); break;
    case 3: PushMenuSelection(&scene->selection); break;
    default: EnqueueSoundCommand(sound, opcode, track, text); break;
    }
    return 0;
}
