#pragma once
#include "SecondaryMotion.hpp"
#include "StageScript.hpp"

struct SecondaryActorConstructionView;
struct SecondaryDamageAreaView;
struct SessionVmOwner43c4View;

// Eight raw, zero-initialized B4h records owned by the mode-1 session data.
// The unobserved middle storage remains opaque; do not add a constructor.
struct SessionBombMode1Record
{
    unsigned int animationId;
    SecondaryMotionView motion;
    unsigned char unknown038[0x84-0x38];
    int enabled;
    StageTimerView time;
    CameraVector displacement;
    SecondaryActorConstructionView *target;
    int index;
    SecondaryDamageAreaView *area;
};
typedef char SessionBombMode1RecordLayout[(sizeof(SessionBombMode1Record)==0xb4 &&
    offsetof(SessionBombMode1Record,motion)==4 &&
    offsetof(SessionBombMode1Record,enabled)==0x84 &&
    offsetof(SessionBombMode1Record,time)==0x88 &&
    offsetof(SessionBombMode1Record,displacement)==0x9c &&
    offsetof(SessionBombMode1Record,target)==0xa8 &&
    offsetof(SessionBombMode1Record,index)==0xac &&
    offsetof(SessionBombMode1Record,area)==0xb0)?1:-1];

int __stdcall UpdateSessionBombMode1Record(SessionBombMode1Record *record);
void __stdcall InitializeSessionBombMode1Record(SessionBombMode1Record *record,const CameraVector *origin,int index);
void __stdcall FinishSessionBombMode1Record(SessionBombMode1Record *record);
int __stdcall UpdateSessionBombMode1(SessionVmOwner43c4View *owner);
int __stdcall EnterSessionOwner43c4Selection(SessionVmOwner43c4View *owner);
