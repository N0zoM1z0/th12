#include "SecondaryShotBurstUpdate.hpp"
#include "SecondaryShotFactory.hpp"
#include "SecondaryDamageAreas.hpp"
#include "AnimationVmEvents.hpp"
#include "AnimationVmExecutionState.hpp"
#include "StageSceneObjects.hpp"
#include "MainRuntime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

SecondaryActorReferencesView *g_SecondaryActorReferences;
RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale=0.75f;
MainRuntimeView g_MainRuntime={0};
AsciiSceneView *g_AsciiScene;
SecondaryHostFilesView *g_SecondaryActorFiles;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
RandomStateView g_PrimaryRandomState={0x1234,0,0},g_TextRandomState={0x5678,0,0};
CameraVector g_AnimationExternalVector={0,0,0};
RenderVertex g_AnimationQuad[4];

namespace
{
SecondaryDamageAreasView *areas,*before;
AnimationBindingListsView *lists;
AnimationEventVmView mainVm,child,decoy;
AnimationEventNodeView childNode;
AnimationBindingNodeView first,second;
SecondaryShotUpdateCallback update=UpdateSecondaryBurstShot;

float FloatBits(unsigned int bits)
{
    float value;memcpy(&value,&bits,4);return value;
}
void Reset(int freeSlot,bool marker)
{
    memset(areas,0xa5,sizeof(*areas));
    for(int i=0;i<128;++i)areas->records[i].flags=1;
    if(freeSlot>=0)areas->records[freeSlot].flags=2;
    memcpy(before,areas,sizeof(*areas));g_SecondaryActorReferences=&areas->references;
    memset(&mainVm,0,sizeof(mainVm));memset(&child,0,sizeof(child));memset(&decoy,0,sizeof(decoy));
    mainVm.id=7;mainVm.event=-99;child.id=9;child.event=-88;decoy.id=7;decoy.event=-77;
    childNode.vm=&child;childNode.next=NULL;mainVm.related=&childNode;
    mainVm.marker018=marker?&mainVm:NULL;
    first.vm=reinterpret_cast<AnimationBindingVmView *>(&mainVm);first.next=NULL;
    second.vm=reinterpret_cast<AnimationBindingVmView *>(&decoy);second.next=NULL;
    lists->first=&first;lists->second=&second;
}
SecondaryShotView Shot(int state,float speed,unsigned int id)
{
    SecondaryShotView shot;memset(&shot,0xa5,sizeof(shot));
    shot.state=state;shot.motion.speed=speed;shot.animationId=id;
    shot.motion.position.x=1.5f;shot.motion.position.y=-2.5f;shot.motion.position.z=-0.0f;
    return shot;
}
void CheckArea(int index,const CameraVector &position)
{
    const SecondaryDamageAreaView &area=areas->records[index];
    assert(area.radius==12 && area.scalar==1.4f && area.flags==3);
    assert(!memcmp(&area.motion.position,&position,sizeof(position)));
    assert(area.time.current==15 && area.time.previous==14 && area.time.fraction==15);
    assert(area.time.flags==1 && area.time.scale==&g_AnimationTimeScale);
    assert(area.damage==4 && !area.accumulated && area.limit==999999 && area.period==4);
    const unsigned int start=0x8988+index*sizeof(area),end=start+sizeof(area);
    assert(!memcmp(before,areas,start));
    assert(!memcmp(reinterpret_cast<unsigned char *>(before)+end,
        reinterpret_cast<unsigned char *>(areas)+end,sizeof(*areas)-end));
}
void Activate(float speed,int freeSlot,bool marker,unsigned int id)
{
    Reset(freeSlot,marker);
    SecondaryShotView shot=Shot(1,speed,id),expected=shot;expected.state=2;
    assert(update(NULL,&shot)==0 && !memcmp(&shot,&expected,sizeof(shot)));
    if(freeSlot>=0)CheckArea(freeSlot,shot.motion.position);
    else assert(!memcmp(before,areas,sizeof(*areas)));
    assert(mainVm.event==(id==7?2:-99));
    assert(child.event==(id==7 && !marker?2:-88) && decoy.event==-77);
    // State2 must prevent another event or damage-area attempt.
    mainVm.event=-11;child.event=-12;
    memcpy(before,areas,sizeof(*areas));
    assert(update(NULL,&shot)==0 && !memcmp(&shot,&expected,sizeof(shot)));
    assert(!memcmp(before,areas,sizeof(*areas)) && mainVm.event==-11 && child.event==-12);
}
}
int main()
{
    areas=static_cast<SecondaryDamageAreasView *>(malloc(sizeof(*areas)));
    before=static_cast<SecondaryDamageAreasView *>(malloc(sizeof(*before)));
    lists=static_cast<AnimationBindingListsView *>(calloc(1,sizeof(*lists)));
    assert(areas && before && lists);g_RenderBatch=reinterpret_cast<RenderBatchView *>(lists);
    Reset(0,false);
    SecondaryShotView shot=Shot(2,FloatBits(0x7fc12345),7),expected=shot;
    g_SecondaryActorReferences=NULL;
    assert(update(NULL,&shot)==0 && !memcmp(&shot,&expected,sizeof(shot)));
    assert(!memcmp(before,areas,sizeof(*areas)) && mainVm.event==-99);

    const float input[]={1.0f,0.05f,FloatBits(0x7f800000)};
    const float output[]={0.9f,-0.05f,FloatBits(0x7f800000)};
    for(unsigned int i=0;i<sizeof(input)/sizeof(input[0]);++i)
    {
        Reset(0,false);shot=Shot(1,input[i],7);expected=shot;expected.motion.speed=output[i];
        assert(update(NULL,&shot)==0 && !memcmp(&shot,&expected,sizeof(shot)));
        assert(!memcmp(before,areas,sizeof(*areas)) && mainVm.event==-99 && child.event==-88);
        if(i==1)
        {
            assert(update(NULL,&shot)==0 && shot.state==2);
            CheckArea(0,shot.motion.position);assert(mainVm.event==2 && child.event==2);
        }
    }
    Activate(0,0,false,7);Activate(-0.0f,127,true,7);
    Activate(-1,0,false,99);Activate(FloatBits(0xff800000),0,false,0);
    Activate(FloatBits(0x7fc12345),0,false,7);Activate(-1,-1,false,7);
    assert(g_AnimationTimeScale==0.75f);
    free(lists);free(before);free(areas);return 0;
}
