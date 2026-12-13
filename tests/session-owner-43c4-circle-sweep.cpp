#include "SessionLowerCleanup.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
#include "SecondaryContact.hpp"
#include "StageSceneObjects.hpp"
#include <assert.h>
#include <string.h>

int __stdcall SweepSessionOwner43c4Circles(SessionVmOwner43c4View *owner);
StageDistortionGateView *g_StageDistortionGate;
namespace
{
struct CircleRecord
{
    unsigned int id;
    CameraVector position;
    unsigned char unknown010[0x74];
    int enabled;
    unsigned char unknown088[0x2c];
};
typedef char CircleRecordLayout[(sizeof(CircleRecord)==0xb4 && offsetof(CircleRecord,enabled)==0x84)?1:-1];
CircleRecord records[9];
SecondaryContactDistortionView gate;
int observed[8],count,phase;
unsigned int incomingFlags;
}
int __stdcall CleanupSessionActorRecordsInCircle(const CameraVector *center,float radius,int items,int filter)
{
    assert(phase==0 && radius==64 && filter==1 && static_cast<unsigned int>(items)==(~gate.flags&1u));
    int index=static_cast<int>(center->x);
    assert(index>=0 && index<8 && center==&records[index].position && records[index].enabled!=0);
    observed[count]=index;incomingFlags=gate.flags;gate.flags^=1;phase=1;
    // A live mutation of a later slot must be seen by the sweep loop.
    if(index==0)records[3].enabled=1;
    return 7;
}
int __stdcall ApplyAreaToSessionObjects(const CameraVector *center,float radius,unsigned int flags,int protect)
{
    assert(phase==1 && center==&records[observed[count]].position && radius==64 && protect==1);
    assert(flags==((~gate.flags&1u)|2u) && gate.flags==(incomingFlags^1u));
    ++count;phase=0;return 13;
}
int main()
{
    union {double align;unsigned char bytes[sizeof(SessionVmOwner43c4View)];} storage;
    memset(&storage,0,sizeof(storage));
    SessionVmOwner43c4View *owner=reinterpret_cast<SessionVmOwner43c4View *>(storage.bytes);
    owner->data=records;
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    memset(records,0,sizeof(records));
    for(int i=0;i<9;++i){records[i].position.x=static_cast<float>(i);records[i].position.y=100;records[i].position.z=3;}
    records[8].enabled=1;
    assert(SweepSessionOwner43c4Circles(owner)==0 && count==0);
    records[0].enabled=1;records[7].enabled=-1;gate.flags=0x20;
    assert(SweepSessionOwner43c4Circles(owner)==0 && count==3 && phase==0);
    assert(observed[0]==0 && observed[1]==3 && observed[2]==7 && gate.flags==0x21);
    count=0;gate.flags=0x21;
    assert(SweepSessionOwner43c4Circles(owner)==0 && count==3 && gate.flags==0x20);
    return 0;
}
