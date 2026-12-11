#include "SessionMusicFade.hpp"
#include "SoundQueue.hpp"
#include "StageScript.hpp"

int __stdcall QueueSessionMusicFade(float seconds)
{
    seconds = g_AnimationTimeScale == 0.0f ? seconds :
        (g_AnimationTimeScale > 1.0f ? seconds : seconds / g_AnimationTimeScale);
    EnqueueSoundCommand(&g_SoundManagerQueue, 5, static_cast<int>(seconds), "");
    return 0;
}
