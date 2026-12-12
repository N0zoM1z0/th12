#include "ReplayResultMenu.hpp"
#include "ReplayEndMenu.hpp"
#include "ReplayMenuCapture.hpp"
#include "SceneAnimationFactory.hpp"
#include "MusicWaveRequest.hpp"
#include "SoundQueue.hpp"

extern "C" int __stdcall ReplayResultMenuProbe(int operation, void *file,
    int script, unsigned int id, int layer, const CameraVector *position,
    unsigned int flags, SoundManagerQueueView *sound, const char *text)
{
    switch (operation)
    {
    case 0: OpenReplayResultMenu(); break;
    case 1: OpenCompletedReplayResultMenu(); break;
    case 2: return CreateReplayMenuAnimation(file, script).value;
    case 3: PrepareReplayMenuAnimation(AnimationVmId(id)); break;
    case 4: return QueueMusicWaveRequest(script, text);
    case 5: EnqueueSoundCommand(sound, script, layer, text); break;
    default: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    }
    return 0;
}
