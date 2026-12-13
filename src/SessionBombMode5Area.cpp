#include "SessionBombMode5Area.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
#include "SecondaryContact.hpp"

int __stdcall SweepSessionBombMode5(SessionVmOwner43c4View *owner)
{
    float radius;
    if(owner->firstTime.current<180)
        radius=static_cast<float>(owner->firstTime.fraction*48.0/180.0+16.0);
    else if(owner->firstTime.current<200)
        radius=static_cast<float>((owner->firstTime.fraction-180.0)*416.0/20.0+64.0);
    else radius=480.0f;
    const CameraVector *center=&reinterpret_cast<SessionOwner43c4SweepFields *>(owner)->position;
    CleanupSessionActorRecordsInCircle(center,radius,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u,1);
    ApplyAreaToSessionObjects(center,radius,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u,1);
    return 0;
}
