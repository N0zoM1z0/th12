#include "SecondaryInstructionUi.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionRetention.hpp"
#include "SceneAnimationFactory.hpp"
#include "MainRuntime.hpp"

void __cdecl PublishActorInstructionHostAnimation()
{
    if (reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode == 8 ||
        (g_StageResourceFlags & 0x20)) return;
    SessionRetainedHostPrefixView *host =
        static_cast<SessionRetainedHostPrefixView *>(g_SessionOwner43e4);
    CreateSceneAnimationVmId(host->retainedFile, 0, 23, 0, 0);
}

CameraVector *__stdcall CacheActorInstructionPosition(const CameraVector *position)
{
    if (!(g_ActorInstructionPositionCache.flags & 1))
        g_ActorInstructionPositionCache.flags |= 1;
    g_ActorInstructionPositionCache.position.x = position->x + 32.0 + 192.0;
    g_ActorInstructionPositionCache.position.y = position->y + 16.0;
    g_ActorInstructionPositionCache.position.z = position->z;
    return &g_ActorInstructionPositionCache.position;
}

void __stdcall PublishActorInstructionPopup(int value, const CameraVector *position,
    unsigned int value018)
{
    ActorInstructionPopupOwner *owner =
        static_cast<ActorInstructionPopupOwner *>(g_SessionOwner4524);
    if (owner->nextPopup >= 10) owner->nextPopup = 0;
    ActorInstructionPopup &popup = owner->popups[owner->nextPopup];
    popup.active = 1;
    int length = 0;
    if (value >= 0)
    {
        while (value)
        {
            popup.digits[length++] = static_cast<unsigned char>(value % 10);
            value /= 10;
        }
        if (!length)
        {
            popup.digits[0] = 0;
            length = 1;
        }
    }
    else
    {
        popup.digits[0] = 10;
        length = 1;
    }
    popup.digitCount = static_cast<unsigned char>(length);
    popup.value018 = value018;
    popup.time.SetFrame(-1);
    popup.position = *position;
    owner->nextPopup = static_cast<int>(static_cast<unsigned int>(owner->nextPopup) + 1);
}
