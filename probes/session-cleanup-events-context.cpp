#include "CameraVector.hpp"
#include "StageSceneStorage.hpp"

extern "C" int __stdcall SessionLowerCleanupOwnershipProbe(int, void *, int,
    StageSceneStorageView *);
extern "C" int __stdcall SessionHostEventsProbe(int, void *, int, int,
    const CameraVector *, unsigned int);

// Keep the actual settings notification/event graph alongside its destructor
// caller. Each service receives independent logical inputs; never execute this
// address-anchor image as a game or as a source-semantic test.
extern "C" int __stdcall SessionCleanupEventsProbe(int operation, void *owner,
    int amount, StageSceneStorageView *stage, int eventOperation, void *host,
    int code, int value, const CameraVector *position, unsigned int flags)
{
    if (operation < 7)
        return SessionLowerCleanupOwnershipProbe(operation, owner, amount, stage);
    return SessionHostEventsProbe(eventOperation, host, code, value, position, flags);
}
