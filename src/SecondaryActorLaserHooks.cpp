#include "SecondaryActorInstructionHooks.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SessionActorEmissionDispatch.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryGraze.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionScore.hpp"
#include "AsciiTextQueue.hpp"
#include "LaserLineInitialization.hpp"
#include "AnimationVmBindings.hpp"
#include "AngleMath.hpp"
#include "Random.hpp"
#include <math.h>

namespace
{
template<class T> __forceinline T &At(void *value,int offset)
{ return *reinterpret_cast<T *>(static_cast<unsigned char *>(value)+offset); }
__forceinline int Add(int a,int b)
{ return static_cast<int>(static_cast<unsigned int>(a)+b); }
__forceinline int &Parameter(SecondaryActorConstructionState *self,int index)
{ return At<int>(self,0x23c+index*4); }
__forceinline SessionActorFilesStorageView *Records()
{ return reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles); }
__forceinline SceneAnimationVmView *Find(unsigned int id)
{ return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,AnimationVmId(id))); }
__forceinline SessionActorEmissionRequest &Request(SecondaryActorConstructionState *self,int index)
{ return *reinterpret_cast<SessionActorEmissionRequest *>(&self->records[index]); }
struct HookLaserOwner
{
    unsigned char unknown000[0x18];
    LaserDataInf *first;
    unsigned char unknown01c[0x464-0x1c];
    LaserDataInf *last;
    int count;
    unsigned int serial;
    unsigned char unknown470[0x18];
    SceneAnimationFileView *file;
    LaserDataInf *cursor;
};
typedef char HookLaserOwnerLayout[(
    offsetof(HookLaserOwner,last)==0x464 && offsetof(HookLaserOwner,count)==0x468 &&
    offsetof(HookLaserOwner,cursor)==0x48c)?1:-1];
__forceinline HookLaserOwner *LaserOwner()
{ return static_cast<HookLaserOwner *>(g_SessionOwner44f4); }
}

int SecondaryActorConstructionState::SplitLaserRecords()
{
    SessionActorEmissionRequest &request=Request(this,0);
    memset(&request,0,sizeof(request));
    request.angle=0.0f;request.speed=0.0f;
    request.descriptor=23;request.unknown1fe=1;request.columns=1;
    request.variant=0;request.rows=1;request.sound=22;request.followupSound=40;request.flags=0x83;
    HookLaserOwner *owner=LaserOwner();
    LaserDataInf *node=owner->first;
    owner->cursor=node;
    if(node)
    {
        float leftSine=sin(0.5890486240386963f),leftCosine=cos(0.5890486240386963f);
        float rightSine=sin(-0.5890486240386963f),rightCosine=cos(-0.5890486240386963f);
        do
        {
            CameraVector &origin=At<CameraVector>(node,0x454);
            float dx=node->position.x-origin.x,dy=node->position.y-origin.y;
            float firstAngle=NormalizeAngle(static_cast<float>(node->angle+0.39269909262657166+0.19634954631328583));
            ActorInstructionPair left={static_cast<float>(static_cast<double>(dx)*leftCosine-static_cast<double>(leftSine)*dy),
                static_cast<float>(static_cast<double>(dx)*leftSine+static_cast<double>(dy)*leftCosine)};
            ActorInstructionPair leftStep;leftStep.SetPolar(firstAngle,14.0f);
            left.x=origin.x+left.x;left.y=origin.y+left.y;
            ActorInstructionPair right={static_cast<float>(static_cast<double>(dx)*rightCosine-static_cast<double>(rightSine)*dy),
                static_cast<float>(static_cast<double>(dx)*rightSine+static_cast<double>(dy)*rightCosine)};
            float secondAngle=NormalizeAngle(static_cast<float>((node->angle-0.39269909262657166)-0.19634954631328583));
            ActorInstructionPair rightStep;rightStep.SetPolar(secondAngle,14.0f);
            right.x=right.x+origin.x;right.y=origin.y+right.y;
            CameraVector position=node->position;
            float distance=0.0f;
            CameraVector step;
            reinterpret_cast<ActorInstructionPair *>(&step)->SetPolar(node->angle,14.0f);
            request.controls[3].type=0x2000;
            request.controls[1].concurrent=1;
            request.controls[1].values[3].integer=0;
            request.controls[1].type=0x400;
            request.controls[1].values[2].integer=180;
            request.controls[0].type=0x200;
            request.controls[0].values[2].integer=1200;
            request.controls[9].values[0].real=firstAngle;
            request.controls[9].values[2].integer=1;
            request.controls[9].values[1].real=At<float>(node,0x74);
            int count=0;
            request.controls[10].values[0].real=origin.x;
            request.controls[10].values[1].real=origin.y;
            if(At<float>(node,0x6c)>0.0)
            {
                do
                {
                    request.controls[2].concurrent=1;
                    request.controls[2].values[2].integer=180;
                    request.controls[2].values[3].integer=9;
                    request.controls[2].type=0x2000000;
                    if(count%2==0)
                    {
                        request.controls[2].values[0].real=left.x;
                        request.controls[2].values[1].real=left.y;
                    }
                    else
                    {
                        request.controls[2].values[0].real=right.x;
                        request.controls[2].values[1].real=right.y;
                    }
                    request.position=position;
                    position.x=step.x+position.x;position.y=step.y+position.y;position.z=step.z+position.z;
                    left.x=leftStep.x+left.x;left.y=left.y+leftStep.y;
                    right.x=right.x+rightStep.x;right.y=right.y+rightStep.y;
                    EmitSessionActorRecords(&request);
                    request.controls[9].values[2].integer=0;
                    distance=static_cast<float>(distance+14.0);
                    count=Add(count,1);
                } while(distance<At<float>(node,0x6c));
            }
            node->Transition(0,0);
            owner=LaserOwner();
            if(!owner->cursor) break;
            node=owner->cursor->next;owner->cursor=node;
        } while(node);
    }
    return 0;
}

int SecondaryActorConstructionState::CreateLinesFromRecords()
{
    SessionActorFileRecordView *record=Records()->records;
    LaserLineInitialDataView settings;
    memset(&settings,0,sizeof(settings));
    SessionActorEmissionControl *controls=reinterpret_cast<SessionActorEmissionControl *>(
        reinterpret_cast<unsigned char *>(&settings)+0x30);
    memset(controls,0,18*sizeof(*controls));
    HookLaserOwner *owner=LaserOwner();
    for(int i=2000;i;--i,++record)
    {
        SessionActorRecordEmissionFields &self=EmissionFields(record);
        if(!(self.flags&1) || self.state!=1 || self.controls[9].values[2].integer!=1) continue;
        settings.angle=self.controls[9].values[0].real;
        settings.position=self.position;
        settings.speed=self.controls[9].values[1].real;
        At<unsigned int>(&settings,0x2c)|=1;
        settings.value010=128.0f;settings.length=128.0f;
        settings.value018=0.0f;settings.value01c=14.0f;
        settings.descriptor=7;settings.variant=6;
        settings.sound=19;settings.followupSound=-1;
        controls[0].type=0x200;controls[0].values[2].integer=1200;
        unsigned int id;
        if(owner->count<256)
        {
            ++owner->serial;
            unsigned int *serial=&owner->serial;
            if(static_cast<int>(*serial)<0x10000) *serial=0x10000;
            LaserLineInf *line=new LaserLineInf;
            At<unsigned int>(line,0x80)=*serial;
            line->previous=owner->last;owner->last->next=line;
            ++owner->count;owner->last=line;
            line->Slot04(&settings);
            id=*serial;owner=LaserOwner();
        }
        else id=0;
        LaserDataInf *found=owner->first;
        if(id)
        {
            while(found && At<unsigned int>(found,0x80)!=id) found=found->next;
        }
        else found=0;
        At<float>(found,0x454)=self.controls[10].values[0].real;
        At<float>(found,0x458)=self.controls[10].values[1].real;
    }
    return 0;
}

int SecondaryActorConstructionState::ScatterLaserRecords()
{
    SessionActorEmissionRequest &request=Request(this,7);
    memset(&request,0,sizeof(request));
    request.angle=0.0f;request.descriptor=7;request.pattern=1;request.columns=1;
    request.variant=0;request.rows=1;request.sound=22;request.followupSound=40;request.flags=0x83;
    HookLaserOwner *owner=LaserOwner();
    LaserDataInf *node=owner->first;
    owner->cursor=node;
    while(node)
    {
        if(Parameter(this,0)<=node->thirdTime.current)
        {
            CameraVector position=node->position;
            float distance=0.0f;
            CameraVector step;
            reinterpret_cast<ActorInstructionPair *>(&step)->SetPolar(node->angle,At<float>(this,0x24c));
            if(At<float>(node,0x6c)>0.0)
            {
                do
                {
                    request.position=position;
                    float angle=node->angle;
                    unsigned int random=RandomNext32(&g_TextRandomState);
                    float unit=static_cast<float>(static_cast<double>(random)*(1.0/2147483648.0)-1.0);
                    float offset=static_cast<float>(unit*3.1415927410125732);
                    request.angle=static_cast<float>(offset/56.0+angle);
                    random=RandomNext32(&g_TextRandomState);
                    unit=static_cast<float>(static_cast<double>(random)*(1.0/4294967296.0));
                    request.speed=At<float>(this,0x250)+unit;
                    position.x=step.x+position.x;position.y=step.y+position.y;position.z=step.z+position.z;
                    EmitSessionActorRecords(&request);
                    distance=At<float>(this,0x24c)+distance;
                } while(distance<At<float>(node,0x6c));
            }
            node->Transition(0,0);
            owner=LaserOwner();
        }
        if(!owner->cursor) break;
        node=owner->cursor->next;owner->cursor=node;
    }
    return 0;
}
