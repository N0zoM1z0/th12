#include "SessionOwner43c4Initialization.hpp"
#include "StageSceneStorage.hpp"
#include "SecondaryItemPowerPickup.hpp"

extern "C" int __stdcall SessionCleanupEventsProbe(int,void *,int,
    StageSceneStorageView *,int,void *,int,int,const CameraVector *,unsigned int,
    SecondaryItemView *,int,float);

// Diagnostic address-anchor image; never execute it.
extern "C" int __stdcall SessionOwner43c4CreationProbe(int operation,void *owner,
    int amount,StageSceneStorageView *stage,int eventOperation,void *host,
    int code,int value,const CameraVector *position,unsigned int flags,
    SecondaryItemView *item,int sound,float horizontalOffset)
{
    if (operation==10) return CreateSessionOwner43c4()!=0;
    return SessionCleanupEventsProbe(operation,owner,amount,stage,eventOperation,
        host,code,value,position,flags,item,sound,horizontalOffset);
}
