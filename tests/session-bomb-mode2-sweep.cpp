#include "SessionBombMode2Sweep.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SessionActorRectangleSweep.hpp"
#include "SessionObjectRectangleAreaService.hpp"
#include "SecondaryContact.hpp"
#include <assert.h>
#include <string.h>

StageDistortionGateView *g_StageDistortionGate;
namespace
{
union Storage { double alignment; unsigned char bytes[sizeof(SessionVmOwner43c4View)]; } storage;
SecondaryContactDistortionView gate;
SessionOwner43c4SweepFields *fields;
CameraVector centers[3], sizes[3];
int recordCalls, laserCalls;
bool mutate;
void Run(bool live)
{
    memset(&storage,0,sizeof(storage));
    memset(&gate,0,sizeof(gate));
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    fields=reinterpret_cast<SessionOwner43c4SweepFields *>(storage.bytes);
    fields->position.x=12; fields->position.y=200; fields->position.z=7;
    mutate=live; recordCalls=laserCalls=0;
    assert(SweepSessionBombMode2(reinterpret_cast<SessionVmOwner43c4View *>(storage.bytes))==0);
    assert(recordCalls==3 && laserCalls==3);
    assert(centers[0].x==12 && centers[0].y==-8 && centers[0].z==7);
    assert(centers[1].x==(live?22:12) && centers[1].y==(live?26:-24));
    assert(centers[2].x==(live?-4:12) && centers[2].y==(live?60:-40));
    assert(centers[1].z==(live?8:7) && centers[2].z==(live?9:7));
    assert(sizes[0].x==32 && sizes[0].y==480 && sizes[0].z==0);
    assert(sizes[1].x==128 && sizes[1].y==448 && sizes[1].z==0);
    assert(sizes[2].x==256 && sizes[2].y==416 && sizes[2].z==0);
}
}
int __stdcall CleanupSessionActorRecordsInRectangle(const CameraVector *center,const CameraVector *size,int emit)
{
    assert(recordCalls==laserCalls && recordCalls<3);
    assert(emit==1);
    centers[recordCalls]=*center; sizes[recordCalls]=*size;
    if(mutate) gate.flags|=1;
    ++recordCalls;
    return 0;
}
int __stdcall ApplyRectangleToSessionObjects(const CameraVector *center,const CameraVector *size,unsigned int flags)
{
    assert(recordCalls==laserCalls+1 && flags==(mutate?0u:1u));
    assert(!memcmp(center,&centers[laserCalls],sizeof(*center)));
    assert(!memcmp(size,&sizes[laserCalls],sizeof(*size)));
    if(mutate)
    {
        gate.flags&=~1u;
        if(laserCalls==0) { fields->position.x=22; fields->position.y=250; fields->position.z=8; }
        if(laserCalls==1) { fields->position.x=-4; fields->position.y=300; fields->position.z=9; }
    }
    ++laserCalls;
    return 3;
}
int main() { Run(false); Run(true); return 0; }
