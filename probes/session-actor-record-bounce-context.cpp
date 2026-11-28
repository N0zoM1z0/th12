// Independent record input standing in for the update dispatcher (004099E0),
// plus the joystick-page graph that shares the sound request service.
// This diagnostic address-anchor image is never run.
#include "MenuJoystick.hpp"
struct SessionActorFileRecordView;
int BounceSessionActorRecord(SessionActorFileRecordView *record);
extern "C" int __stdcall SessionActorRecordBounceProbe(SessionActorFileRecordView *record,
    MenuJoystickView *page)
{
    if (page) return UpdateMenuJoystickPage(page);
    return BounceSessionActorRecord(record);
}
