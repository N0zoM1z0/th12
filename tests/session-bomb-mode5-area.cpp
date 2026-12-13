#include "SessionBombMode5Area.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
#include "SecondaryContact.hpp"
#include <assert.h>
#include <string.h>
StageDistortionGateView *g_StageDistortionGate;
namespace
{
union { double align; unsigned char bytes[sizeof(SessionVmOwner43c4View)]; } storage;
SecondaryContactDistortionView gate;
const CameraVector *expectedCenter;
float expectedRadius;
int visits;
unsigned int expectedEmit;
bool mutate;
void Run(int frame,float fraction,float radius,bool change,unsigned int flags)
{
    memset(&storage,0,sizeof(storage)); memset(&gate,0,sizeof(gate));
    SessionVmOwner43c4View *owner=reinterpret_cast<SessionVmOwner43c4View *>(storage.bytes);
    SessionOwner43c4SweepFields &fields=*reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    owner->firstTime.current=frame;owner->firstTime.fraction=fraction;
    fields.position.x=12;fields.position.y=100;fields.position.z=9;
    expectedCenter=&fields.position;expectedRadius=radius;visits=0;
    mutate=change;gate.flags=flags;expectedEmit=(~flags)&1u;
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    assert(SweepSessionBombMode5(owner)==0 && visits==2);
}
}
int __stdcall CleanupSessionActorRecordsInCircle(const CameraVector *center,float radius,int emit,int filter)
{
    assert(visits==0 && center==expectedCenter && radius==expectedRadius);
    assert(emit==static_cast<int>(expectedEmit) && filter==1);
    if(mutate)gate.flags^=1u;
    ++visits;return 4;
}
int __stdcall ApplyAreaToSessionObjects(const CameraVector *center,float radius,unsigned int flags,int protection)
{
    assert(visits==1 && center==expectedCenter && radius==expectedRadius);
    assert(flags==(mutate?(expectedEmit^1u):expectedEmit) && protection==1);
    ++visits;return 8;
}
int main()
{
    Run(0,0,16,false,0);Run(90,90,40,true,1);
    Run(179,179.5f,static_cast<float>(179.5*48.0/180.0+16.0),true,0x100);
    Run(180,180,64,false,1);Run(190,190,272,true,0);
    Run(199,199.5f,static_cast<float>(19.5*416.0/20.0+64.0),true,1);
    Run(200,200,480,false,0);Run(399,399,480,true,0x101);
    return 0;
}
