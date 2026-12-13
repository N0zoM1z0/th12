#include "SessionRectangleSweepWrappers.hpp"
#include "SessionActorRectangleSweep.hpp"
#include "SessionObjectRectangleAreaService.hpp"
#include "SessionLowerCleanup.hpp"
#include "SecondaryContact.hpp"
#include "StageSceneObjects.hpp"

int __fastcall SweepSessionExpandingRectangle(SessionVmOwner43c4View *owner)
{
    CameraVector center,size;
    center.x=center.z=0.0f;
    float top=0.0f;
    if (owner->firstTime.current<30) return 0;
    if (owner->firstTime.current<90)
        top=static_cast<float>(448.0-(owner->firstTime.fraction-30.0)*448.0/60.0);
    size.x=384.0f;
    size.z=center.z;
    size.y=static_cast<float>(448.0-top);
    center.y=static_cast<float>((448.0+top)*0.5);
    CleanupSessionActorRecordsInRectangle(&center,&size,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u);
    ApplyRectangleToSessionObjects(&center,&size,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u);
    return 0;
}

int __cdecl SweepSessionFullRectangle()
{
    CameraVector center={0.0f,224.0f,0.0f};
    CameraVector size={384.0f,448.0f,0.0f};
    CleanupSessionActorRecordsInRectangle(&center,&size,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u);
    ApplyRectangleToSessionObjects(&center,&size,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u);
    return 0;
}
