#include "ReferenceEmitterRefresh.hpp"
#include "AnimationVmEvents.hpp"
#include "AnimationVmBindings.hpp"
#include "SceneAnimationFactory.hpp"
#include "SecondaryActorAnimation.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SessionSettingsPrefixView g_SessionSettings;
RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale=1;
const int g_ReferenceEmitterOffsetRows[][16]={
    {0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30},
    {1,3,5,7,9,11,13,15,17,19,21,23,25,27,29,31},
    {2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,32},
    {3,5,7,9,11,13,15,17,19,21,23,25,27,29,31,33},
    {4,6,8,10,12,14,16,18,20,22,24,26,28,30,32,34},
    {5,7,9,11,13,15,17,19,21,23,25,27,29,31,33,35}};
int __stdcall ExecuteAnimationVm(AnimationVmView *){assert(false);throw 90;}
namespace
{
struct Configuration {unsigned char prefix[0x28];AnimationFloatPair pairs[120];} data[2];
AnimationBindingListsView *renderer;
AnimationEventVmView vms[16],children[16];AnimationEventNodeView childNodes[16];AnimationBindingNodeView nodes[16];
SessionReferencesLifetimePrefixView *owner;
unsigned char before[0xc59c],expected[0xc59c];
struct Call {bool auxiliary;void *file;int script;} calls[16];
int callCount,signalCount,throwCall,mutation,cases;
void *FirstFile(){return reinterpret_cast<void *>(0x12340000);}
void *SecondFile(){return reinterpret_cast<void *>(0x56780000);}
SessionReferenceSettingsView &Settings(){return *reinterpret_cast<SessionReferenceSettingsView *>(&g_SessionSettings);}
ReferenceEmitterOwnerTailView &Tail(){return *reinterpret_cast<ReferenceEmitterOwnerTailView *>(owner);}
ReferenceEmitterRefreshView *Emitters(){return reinterpret_cast<ReferenceEmitterRefreshView *>(owner->emitters);}
ReferenceEmitterRefreshView *WantedEmitters(){return reinterpret_cast<ReferenceEmitterRefreshView *>(expected+0x8258);}
ReferenceEmitterOwnerTailView &WantedTail(){return *reinterpret_cast<ReferenceEmitterOwnerTailView *>(expected);}
unsigned int &Flags(AnimationEventVmView &vm){return reinterpret_cast<AnimationBindingVmView *>(&vm)->flags;}
void SetSelector(int selector){Settings().primarySelection=selector/2;Settings().secondarySelection=selector%2;}
void __fastcall Event(AnimationEventVmView *,int event)
{
    assert(event==1);++signalCount;
    if(mutation==1 && signalCount==1)
    {SetSelector(5);owner->file=reinterpret_cast<AnimationFileView *>(SecondFile());owner->data=&data[1];}
}
void Reset(int selector,int power,int oldLevel,int limit,bool secondOffsets)
{
    memset(owner,0xa5,0xc59c);memset(&g_SessionSettings,0,sizeof(g_SessionSettings));
    SetSelector(selector);Settings().power=power;Settings().step=100;Settings().powerLimit=limit;
    owner->file=reinterpret_cast<AnimationFileView *>(FirstFile());owner->data=&data[0];owner->quantizedX=1000;owner->quantizedY=-2000;
    Tail().level=oldLevel;Tail().angle=1.25f;Tail().offsetSet=secondOffsets?1:0;
    for(int d=0;d<2;++d)for(int i=0;i<120;++i){data[d].pairs[i].x=i+0.25f+d*100;data[d].pairs[i].y=-i-0.75f-d*100;}
    memset(vms,0,sizeof(vms));memset(children,0,sizeof(children));
    for(int i=0;i<16;++i)
    {
        vms[i].id=i+1;Flags(vms[i])=0x22;vms[i].callback=Event;vms[i].event=-3;
        Flags(children[i])=0x44;children[i].event=-5;childNodes[i].vm=&children[i];childNodes[i].next=0;vms[i].related=&childNodes[i];
        nodes[i].vm=reinterpret_cast<AnimationBindingVmView *>(&vms[i]);nodes[i].next=i==15?0:&nodes[i+1];
    }
    renderer->first=&nodes[0];renderer->second=0;
    if(secondOffsets)
    {
        renderer->first=&nodes[1];renderer->second=&nodes[0];
        for(int i=0;i<16;++i)nodes[i].next=i+2<16?&nodes[i+2]:0;
    }
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
    for(int i=0;i<8;++i){Emitters()[i].animationId=i+1;Emitters()[i].auxiliaryAnimationId=i+9;}
    memcpy(before,owner,0xc59c);memcpy(expected,before,0xc59c);
    callCount=signalCount=throwCall=mutation=0;
}
void Run(){RefreshSecondaryReferenceEmitters(reinterpret_cast<SecondaryActorReferencesView *>(owner));}
void CheckOwner()
{
    if(memcmp(owner,expected,0xc59c))
        for(unsigned int i=0;i<0xc59c;++i)if(reinterpret_cast<unsigned char *>(owner)[i]!=expected[i])
        {fprintf(stderr,"Owner mismatch at%x: %x vs%x\n",i,reinterpret_cast<unsigned char *>(owner)[i],expected[i]);break;}
    assert(!memcmp(owner,expected,0xc59c));++cases;
}
unsigned int NewId(int call){return 100+call;}
void CheckCall(int call,bool auxiliary,int selector,void *file)
{
    int auxScripts[]={21,22,13,14,17,18},mainScripts[]={18,19,11,12,15,16};
    assert(calls[call].auxiliary==auxiliary && calls[call].file==file && calls[call].script==(auxiliary?auxScripts[selector]:mainScripts[selector]));
}
void Changed(int selector,bool secondOffsets,bool full)
{
    Reset(selector,300,1,full?300:400,secondOffsets);Run();
    assert(callCount==(full?6:3) && signalCount==(full?5:13));
    ReferenceEmitterRefreshView *wanted=WantedEmitters();
    for(int i=0;i<8;++i)
    {
        if(full && i<3){wanted[i].auxiliaryAnimationId=NewId(i);CheckCall(i,true,selector,FirstFile());assert(Flags(vms[i+8])==0x10000022 && Flags(children[i+8])==0x10000044);}
        else if(!full)assert(vms[i+8].event==1 && children[i+8].event==1);
        if(i<3)
        {
            int j=g_ReferenceEmitterOffsetRows[selector][2]+i;
            wanted[i].offsets[0].x=128*j+32;wanted[i].offsets[0].y=-128*j-96;
            wanted[i].offsets[1].x=128*(j+10)+32;wanted[i].offsets[1].y=-128*(j+10)-96;
            ReferenceEmitterPair delta=wanted[i].offsets[secondOffsets?1:0];
            wanted[i].position.x=1000+delta.x;wanted[i].position.y=-2000+delta.y;wanted[i].previous=wanted[i].position;
            int call=(full?3:0)+i;wanted[i].animationId=NewId(call);wanted[i].index=i;wanted[i].active=2;
            CheckCall(call,false,selector,FirstFile());assert(Flags(vms[i])==0x10000022 && Flags(children[i])==0x10000044);
        }
        else {wanted[i].active=0;assert(vms[i].event==1 && children[i].event==1);}
        wanted[i].refresh=1;
    }
    WantedTail().level=3;CheckOwner();
}
void Equal(bool full)
{
    Reset(0,200,2,full?200:400,false);Run();
    assert(callCount==(full?2:0) && signalCount==(full?0:8));
    if(full)for(int i=0;i<2;++i)WantedEmitters()[i].auxiliaryAnimationId=NewId(i);
    CheckOwner();
}
void Nonpositive(int power,int oldLevel)
{
    Reset(0,power,oldLevel,400,false);Run();int level=power/100;
    assert(!callCount && signalCount==(oldLevel==level?8:16));
    if(!oldLevel)WantedTail().angle=0;
    if(oldLevel!=level){WantedTail().level=level;for(int i=0;i<8;++i){WantedEmitters()[i].active=0;WantedEmitters()[i].refresh=1;}}
    CheckOwner();
}
void CallbackReplacement()
{
    Reset(0,200,1,400,false);mutation=1;Run();assert(callCount==2 && signalCount==14);
    ReferenceEmitterRefreshView *wanted=WantedEmitters();
    reinterpret_cast<SessionReferencesLifetimePrefixView *>(expected)->file=reinterpret_cast<AnimationFileView *>(SecondFile());
    reinterpret_cast<SessionReferencesLifetimePrefixView *>(expected)->data=&data[1];
    for(int i=0;i<8;++i)
    {
        if(i<2)
        {
            // The row was captured from selector0, while the new selector5 and
            // replacement data/file are read after the notification callback.
            int j=2+i;
            wanted[i].offsets[0].x=128*(j+100)+32;wanted[i].offsets[0].y=-128*(j+100)-96;
            wanted[i].offsets[1].x=128*(j+110)+32;wanted[i].offsets[1].y=-128*(j+110)-96;
            wanted[i].position.x=1000+wanted[i].offsets[0].x;wanted[i].position.y=-2000+wanted[i].offsets[0].y;wanted[i].previous=wanted[i].position;
            wanted[i].animationId=NewId(i);wanted[i].index=i;wanted[i].active=2;CheckCall(i,false,5,SecondFile());
        }
        else wanted[i].active=0;
        wanted[i].refresh=1;
    }
    WantedTail().level=2;CheckOwner();
}
void Throwing(bool auxiliary)
{
    Reset(2,300,0,auxiliary?300:400,false);throwCall=2;bool caught=false;
    try{Run();}catch(int code){assert(code==51);caught=true;}assert(caught && callCount==2);
    if(auxiliary)
    {
        assert(!signalCount);WantedEmitters()[0].auxiliaryAnimationId=100;WantedEmitters()[1].auxiliaryAnimationId=0;
    }
    else
    {
        assert(signalCount==8);WantedTail().angle=0;
        for(int i=0;i<2;++i)
        {
            ReferenceEmitterRefreshView &e=WantedEmitters()[i];int j=6+i;
            e.offsets[0].x=128*j+32;e.offsets[0].y=-128*j-96;e.offsets[1].x=128*(j+10)+32;e.offsets[1].y=-128*(j+10)-96;
            e.position.x=1000+e.offsets[0].x;e.position.y=-2000+e.offsets[0].y;e.previous=e.position;e.index=i;e.animationId=i?0:100;
            if(!i)e.active=2;
        }
    }
    // Cached level and the final all-emitter refresh stores are not committed.
    CheckOwner();
}
}
AnimationVmId __stdcall CreateActorAnimationVmId(SceneAnimationFileView *file,int script,int layer)
{
    assert(layer==12 && callCount<16);int call=callCount++;calls[call].auxiliary=true;calls[call].file=file;calls[call].script=script;
    if(callCount==throwCall)throw 51;return AnimationVmId(NewId(call));
}
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file,int script,int layer,const CameraVector *position,unsigned int flags)
{
    assert(layer==12 && !position && !flags && callCount<16);int call=callCount++;calls[call].auxiliary=false;calls[call].file=file;calls[call].script=script;
    if(callCount==throwCall)throw 51;return AnimationVmId(NewId(call));
}
int main()
{
    _set_error_mode(_OUT_TO_STDERR);_set_abort_behavior(0,_CALL_REPORTFAULT);
    renderer=static_cast<AnimationBindingListsView *>(calloc(1,sizeof(*renderer)));owner=static_cast<SessionReferencesLifetimePrefixView *>(malloc(0xc59c));assert(renderer && owner);
    for(int selector=0;selector<6;++selector)for(int second=0;second<2;++second){Changed(selector,second!=0,false);Changed(selector,second!=0,true);}
    Equal(false);Equal(true);Nonpositive(0,0);Nonpositive(0,3);Nonpositive(-250,3);Nonpositive(-50,0);CallbackReplacement();Throwing(false);Throwing(true);
    free(owner);free(renderer);printf("Reference emitter refresh protocols passed (%d cases)\n",cases);return 0;
}
