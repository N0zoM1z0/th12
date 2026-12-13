#include "SessionLowerCleanup.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
int __stdcall SweepSessionOwner43c4Circles(SessionVmOwner43c4View *owner);
// Preserve the services' independent, variable arguments as in the other
// actual callers; the diagnostic probe is never executed.
extern "C" int __stdcall SessionOwner43c4CircleSweepProbe(SessionVmOwner43c4View *owner,
    const CameraVector *center,float radius,int emit,int filter)
{
    if(owner)return SweepSessionOwner43c4Circles(owner);
    int result=CleanupSessionActorRecordsInCircle(center,radius,emit,filter);
    return result+ApplyAreaToSessionObjects(center,radius,emit,filter);
}
