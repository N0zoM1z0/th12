#include "SessionHostEvents.hpp"
#include "SessionLowerCleanup.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmFlagBit.hpp"

// Independent real service inputs preserve full owners under LTCG. This
// address-anchor diagnostic is never executed as a game or semantic fixture.
extern "C" int __stdcall SessionHostEventsProbe(int operation,void *self,
    int code,int value,const CameraVector *position,unsigned int flags)
{
    switch(operation)
    {
    case 0:DispatchSessionHostEvent(static_cast<SessionHostStorageView *>(self),code,value);break;
    case 1:return AdjustSessionSettingValue(static_cast<SessionSettingsPrefixView *>(self),value);
    case 2:SetSecondaryAnimationFlagBit1(static_cast<const unsigned int *>(self));break;
    case 3:ClearSecondaryAnimationFlagBit1(static_cast<const unsigned int *>(self));break;
    case 4:return CreateSceneAnimationVmId(self,code,value,position,flags).value;
    default:return reinterpret_cast<int>(FindAnimationVmById(static_cast<RenderBatchView *>(self),AnimationVmId(value)));
    }
    return 0;
}
