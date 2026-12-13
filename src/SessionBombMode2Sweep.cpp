#include "SessionBombMode2Sweep.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SessionActorRectangleSweep.hpp"
#include "SessionObjectRectangleAreaService.hpp"
#include "SecondaryContact.hpp"

int __stdcall SweepSessionBombMode2(SessionVmOwner43c4View *owner)
{
    SessionOwner43c4SweepFields &fields=*reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    CameraVector size,center;
    size.x=32.0f;
    center=fields.position;
    size.y=480.0f;
    size.z=0.0f;
    float edge=static_cast<float>(center.y+32.0);
    center.y=static_cast<float>(edge-240.0);
    CleanupSessionActorRecordsInRectangle(&center,&size,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u);
    ApplyRectangleToSessionObjects(&center,&size,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u);

    size.x=128.0f;
    center=fields.position;
    size.y=448.0f;
    center.y=static_cast<float>(center.y-224.0);
    CleanupSessionActorRecordsInRectangle(&center,&size,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u);
    ApplyRectangleToSessionObjects(&center,&size,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u);

    size.x=256.0f;
    center=fields.position;
    size.y=416.0f;
    edge=static_cast<float>(center.y-32.0);
    center.y=static_cast<float>(edge-208.0);
    CleanupSessionActorRecordsInRectangle(&center,&size,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u);
    ApplyRectangleToSessionObjects(&center,&size,
        ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u);
    return 0;
}
