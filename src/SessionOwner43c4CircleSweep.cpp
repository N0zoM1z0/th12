#include "SessionLowerCleanup.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
#include "SecondaryContact.hpp"
#include "StageSceneObjects.hpp"

namespace
{
struct SessionCircleSweepRecord
{
    unsigned int animationId;
    CameraVector position;
    unsigned char unknown010[0x84-0x10];
    int enabled;
    unsigned char unknown088[0xb4-0x88];
};
typedef char SessionCircleSweepLayout[(sizeof(SessionCircleSweepRecord)==0xb4 &&
    offsetof(SessionCircleSweepRecord,position)==4 &&
    offsetof(SessionCircleSweepRecord,enabled)==0x84)?1:-1];
}

int __stdcall SweepSessionOwner43c4Circles(SessionVmOwner43c4View *owner)
{
    SessionCircleSweepRecord *record=static_cast<SessionCircleSweepRecord *>(owner->data);
    for(int remaining=8;remaining;--remaining,++record)
    {
        if(record->enabled)
        {
            CleanupSessionActorRecordsInCircle(&record->position,64.0f,
                ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u,1);
            ApplyAreaToSessionObjects(&record->position,64.0f,
                (~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u)|2u,1);
        }
    }
    return 0;
}
