#include "CameraVector.hpp"
#include "StageSceneStorage.hpp"
#include "SecondaryItemPowerPickup.hpp"
#include "SoundEffectEnqueue.hpp"

extern "C" int __stdcall SessionLowerCleanupOwnershipProbe(int, void *, int,
    StageSceneStorageView *);
extern "C" int __stdcall SessionHostEventsProbe(int, void *, int, int,
    const CameraVector *, unsigned int);

// Keep the actual settings notification/event graph alongside its destructor
// caller. Each service receives independent logical inputs; never execute this
// address-anchor image as a game or as a source-semantic test.
extern "C" int __stdcall SessionCleanupEventsProbe(int operation, void *owner,
    int amount, StageSceneStorageView *stage, int eventOperation, void *host,
    int code, int value, const CameraVector *position, unsigned int flags,
    SecondaryItemView *item, int sound, float horizontalOffset)
{
    if (operation < 7)
        return SessionLowerCleanupOwnershipProbe(operation, owner, amount, stage);
    if (operation == 8)
    {
        item->ApplyPowerPickup();
        return 0;
    }
    if (operation == 9)
    {
        QueuePositionedSound(sound, horizontalOffset);
        return 0;
    }
    return SessionHostEventsProbe(eventOperation, host, code, value, position, flags);
}
