#include "SessionRectangleSweepWrappers.hpp"
#include "SessionActorRectangleSweep.hpp"
#include "SessionObjectRectangleAreaService.hpp"
#include "SessionLowerCleanup.hpp"
#include "SecondaryContact.hpp"
#include "StageSceneObjects.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

StageDistortionGateView *g_StageDistortionGate;
namespace
{
SecondaryContactDistortionView gate;
CameraVector expectedCenter,expectedSize,capturedCenter,capturedSize;
int calls;
unsigned int initialFlags,secondFlags;
void Check(const CameraVector *center,const CameraVector *size)
{
    assert(center->x==0 && center->z==0 && size->x==384 && size->z==0);
    assert(fabs(center->y-expectedCenter.y)<0.0001f && fabs(size->y-expectedSize.y)<0.0001f);
}
void Run(int frame,float fraction,float top,unsigned int flags)
{
    union { double align; unsigned char bytes[sizeof(SessionVmOwner43c4View)]; } owner;
    memset(&owner,0,sizeof(owner));
    SessionVmOwner43c4View *self=reinterpret_cast<SessionVmOwner43c4View *>(owner.bytes);
    self->firstTime.current=frame;self->firstTime.fraction=fraction;
    calls=0;gate.flags=flags;initialFlags=~flags&1u;secondFlags=flags&1u;
    expectedCenter.y=(448+top)*0.5f;expectedSize.y=448-top;
    assert(SweepSessionExpandingRectangle(self)==0 && calls==(frame<30?0:2));
}
}
int __stdcall CleanupSessionActorRecordsInRectangle(const CameraVector *center,const CameraVector *size,int items)
{
    assert(calls==0 && static_cast<unsigned int>(items)==initialFlags);Check(center,size);
    capturedCenter=*center;capturedSize=*size;++calls;
    gate.flags^=1;return 9;
}
int __stdcall ApplyRectangleToSessionObjects(const CameraVector *center,const CameraVector *size,unsigned int flags)
{
    assert(calls==1 && flags==secondFlags);Check(center,size);
    assert(!memcmp(center,&capturedCenter,sizeof(*center)) && !memcmp(size,&capturedSize,sizeof(*size)));
    ++calls;return 12;
}
int main()
{
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    Run(29,29.9f,448,0);Run(30,30,448,1);Run(60,60,224,0x20);
    Run(60,60.5f,static_cast<float>(448.0-30.5*448.0/60.0),0x21);
    Run(89,89,static_cast<float>(448.0-59.0*448.0/60.0),0);Run(90,89.5f,0,1);
    Run(120,120,0,0);
    calls=0;gate.flags=0;initialFlags=1;secondFlags=0;expectedCenter.y=224;expectedSize.y=448;
    assert(SweepSessionFullRectangle()==0 && calls==2);
    return 0;
}
