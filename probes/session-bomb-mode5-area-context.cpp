#include "SessionBombMode5Area.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
extern "C" int __stdcall SessionBombMode5AreaProbe(SessionVmOwner43c4View *owner,
    const CameraVector *center,float radius,int emit,int filter)
{
    if(owner)return SweepSessionBombMode5(owner);
    int result=CleanupSessionActorRecordsInCircle(center,radius,emit,filter);
    return result+ApplyAreaToSessionObjects(center,radius,emit,filter);
}
