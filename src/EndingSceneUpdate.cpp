#include "EndingSceneCreation.hpp"
#include "StageTween.hpp"
#include "InputBackend.hpp"
#include "RuntimeSessionLifetime.hpp"

int __stdcall UpdateEndingScene(EndingSceneView *self)
{
    EndingSceneAnimationsView *animations = self->animations;
    if (UpdateEndingScript(animations) == 0)
    {
        AdvanceStageTimer(&animations->time);
        ++self->frame;
        unsigned int flags = self->animations->stateFlags;
        if (!(flags & 4) && !(self->endingFlags & 2) && (flags & 2) &&
            (g_InputState.current & 0x200))
        {
            if (self->frame % 12) return 6;
        }
    }
    else
    {
        reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode =
            (g_InputRuntimeFlags & 0x2000) ? 2 : 16;
    }
    return 1;
}

int __fastcall EndingSceneUpdateCallback(void *context)
{
    return UpdateEndingScene(static_cast<EndingSceneView *>(context));
}

int __fastcall EndingSceneDrawCallback(void *)
{
    return 1;
}
