#include "SecondaryContact.hpp"
#include "SecondaryProgramExtension.hpp"
#include "GameplaySceneLifetime.hpp"
#include "StageScript.hpp"

// Standard-ABI leaves with inlined timer setters. Field views are physical.

// Contact grace period of the 4B4514 owner; seven damage/state callers.
void __stdcall SetSecondaryContactGraceTime(int frame)
{
    SecondaryContactOwnerView *self =
        reinterpret_cast<SecondaryContactOwnerView *>(g_SecondaryActorReferences);
    if (!(self->graceTime.flags & 1))
    {
        self->graceTime.fraction = 0.0f;
        self->graceTime.current = 0;
        self->graceTime.previous = -999999;
        self->graceTime.scale = &g_AnimationTimeScale;
        self->graceTime.flags |= 1;
    }
    self->graceTime.current = frame;
    self->graceTime.previous = static_cast<int>(static_cast<unsigned int>(frame) - 1);
    self->graceTime.fraction = static_cast<float>(frame);
}

// Master schedule restart from the session reset at 00421CD0.
int __cdecl ResetSecondaryMasterSchedule()
{
    SecondaryMasterView *master = g_SecondaryMaster;
    StageTimerView &time = master->time;
    if (!(time.flags & 1))
    {
        time.fraction = 0.0f;
        time.current = 0;
        time.previous = -999999;
        time.scale = &g_AnimationTimeScale;
        time.flags |= 1;
    }
    time.current = 0;
    time.previous = -1;
    time.fraction = 0.0f;
    master->first = 0;
    master->last = 0;
    return 0;
}

// Title-menu unlock test over six stored clear-flag bytes of 4B451C.
struct StoredClearFlagsView
{
    unsigned char unknown00000[0x1e9d0];
    unsigned char clearFlags[6];
};

int __cdecl HasStoredClearFlag10()
{
    StoredClearFlagsView *stored = reinterpret_cast<StoredClearFlagsView *>(g_ReplayRecordingWorkspace);
    if ((stored->clearFlags[0] & 0x10) || (stored->clearFlags[1] & 0x10) ||
        (stored->clearFlags[2] & 0x10) || (stored->clearFlags[3] & 0x10) ||
        (stored->clearFlags[4] & 0x10) || (stored->clearFlags[5] & 0x10))
        return 1;
    return 0;
}
