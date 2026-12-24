#include "TitleMusicPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "TitleMusicCommentLines.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationVmEvents.hpp"
#include "AnimationVmBindings.hpp"
#include "ResourceFile.hpp"
#include "SoundQueue.hpp"
#include "AnimationVmDirectEvent.hpp"

extern "C" int __stdcall TitleMusicPageProbe(int operation, TitleSceneView *scene,
    char *cursor, int *remaining, char *destination, RenderBatchView *renderer,
    unsigned int id, void *file, int script, int layer, const CameraVector *position,
    unsigned int flags)
{
    switch (operation)
    {
    case 0: return UpdateTitleState13(scene);
    case 1: return reinterpret_cast<int>(ReadTitleMusicCommentLine(cursor, remaining, destination));
    case 2: return reinterpret_cast<int>(SkipTitleMusicCommentLine(cursor, remaining));
    case 3: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    case 4: return reinterpret_cast<int>(LoadResourceFile(cursor, reinterpret_cast<unsigned int *>(remaining), script));
    case 6: return static_cast<SceneAnimationFileView *>(file)->CreateVmId(script, position, layer, flags).value;
    case 7: SignalSecondaryAnimationEvent(AnimationVmId(id), script); return 0;
    case 8: reinterpret_cast<SceneAnimationVmView *>(position ? 0 : file)->FormatPositionedText(script, flags, id, layer, static_cast<unsigned int>(operation), cursor); return 0;
    case 5: EnqueueSoundCommand(reinterpret_cast<SoundManagerQueueView *>(file), script, layer, cursor); return 0;
    // Other scenes raise other events on their animations.
    case 9: NotifyAnimationVmDirectEvent(reinterpret_cast<AnimationEventVmView *>(file),
        static_cast<short>(script)); return 0;
    default: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    }
}
