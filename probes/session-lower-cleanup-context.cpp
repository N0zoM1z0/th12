#include "SessionLowerCleanup.hpp"

// Genuine dynamic receivers; this diagnostic address-anchor image is never run.
extern "C" int __stdcall SessionLowerCleanupProbe(int operation,void *self,int amount)
{
    if(operation==0)DestroySessionOwner44f4(self);
    else if(operation==1)static_cast<SessionVmOwner4524PrefixView *>(self)->~SessionVmOwner4524PrefixView();
    else if(operation==2)DestroySessionOwner4534(self);
    else if(operation==3)DestroySessionOwner43d4(self);
    else if(operation==4)static_cast<SessionVmOwner43c4View *>(self)->~SessionVmOwner43c4View();
    else return AdjustSessionSettingValue(static_cast<SessionSettingsPrefixView *>(self),amount);
    return 0;
}
