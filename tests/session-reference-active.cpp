#include "SessionReferenceActive.hpp"
#include "SessionDistortion.hpp"
#include "RuntimeSessionStart.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionHostLifetime.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
SecondaryMasterView *g_SecondaryMaster;
SecondaryHostFilesView *g_SecondaryActorFiles;
StageDistortionGateView *g_StageDistortionGate;
void *g_SessionOwner43c4, *g_SessionOwner43e4;
InputStateView g_InputState;
float g_AnimationTimeScale=1.0f;
extern "C" RuntimeSessionStartSettingsView ReferenceActiveSettings={0};
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_ReferenceActiveSettings")

namespace
{
SessionReferencesLifetimePrefixView *self;
SessionHostStorageView *host;
SessionVmOwner43c4View *bombOwner;
SessionDistortionFields *gate;
SceneVmRegistryView *registry;
SceneAnimationVmView *vms;
SceneAnimationFileView *file;
SceneVmNodeView nodes[32];
int used, bindings, creates, callbacks;
int boundScripts[16];

template<class T> T &At(void *owner, int offset)
{
    return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(owner)+offset);
}
ReferenceActiveEmitter &Emitter(int i)
{
    return At<ReferenceActiveEmitter>(self,0x8260+i*0xe4);
}
ReplayInputRepeatView &Input() { return *reinterpret_cast<ReplayInputRepeatView *>(&g_InputState); }
ReferenceEmitterOwnerTailView &Tail() { return *reinterpret_cast<ReferenceEmitterOwnerTailView *>(self); }
unsigned int &FocusId() { return At<unsigned int>(self,0x8258); }
void Near(float a,float b) { assert(fabs(a-b)<0.0001f); }

SceneAnimationVmView *MakeVm(bool second)
{
    assert(used<32);
    SceneAnimationVmView *vm=&vms[used];
    vm->id=100+used;
    vm->event=-1;
    vm->drawNode.vm=vm;
    vm->drawNode.previous=&vm->drawNode;
    SceneVmNodeView *node=&nodes[used++];
    node->vm=vm;
    SceneVmNodeView *&head=second?registry->second:registry->first;
    node->next=head; head=node;
    return vm;
}

void __fastcall EmitterCallback(ReferenceActiveEmitter *emitter)
{
    assert(emitter==&Emitter(7));
    ++callbacks;
    emitter->position.x+=16;
}

void Reset()
{
    memset(self,0,sizeof(*self));
    memset(host,0,sizeof(*host));
    memset(bombOwner,0,sizeof(*bombOwner));
    memset(gate,0,sizeof(*gate));
    memset(&ReferenceActiveSettings,0,sizeof(ReferenceActiveSettings));
    memset(g_SecondaryMaster,0,sizeof(*g_SecondaryMaster));
    memset(&g_InputState,0,sizeof(g_InputState));
    memset(vms,0,32*sizeof(*vms));
    memset(nodes,0,sizeof(nodes));
    registry->first=registry->second=0;
    self->file=reinterpret_cast<AnimationFileView *>(file);
    self->quantizedY=12800;
    self->position.y=100;
    self->position.z=3;
    At<int>(self,0x990)=512; At<int>(self,0x994)=256;
    At<int>(self,0x998)=384; At<int>(self,0x99c)=192;
    At<float>(self,0x825c)=1;
    self->unknownc3fc=30;
    self->secondaryTime.current=4;
    g_SecondaryMaster->count=1;
    g_AnimationTimeScale=1;
    used=bindings=creates=callbacks=0;
    for(int i=0;i<8;++i) host->primaryVms[i].event=-1;
}
void Step(unsigned int keys)
{
    Input().current=keys;
    assert(UpdateReferenceActiveState(self)==0);
}
}

AnimationVmId __stdcall CreateSceneAnimationVmId(void *input,int script,int layer,
    const CameraVector *position,unsigned int flags)
{
    assert(input==g_SecondaryActorFiles->file && script==77 && layer==12 && !position && !flags);
    ++creates;
    return AnimationVmId(MakeVm(true)->id);
}
void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm,int script)
{
    assert(this==file && vm==&self->primaryVm && bindings<16);
    boundScripts[bindings++]=script;
    vm->scriptId=static_cast<short>(script);
}
int __stdcall ExecuteAnimationVm(AnimationVmView *) { assert(!"unexpected VM execution"); return 0; }

int main()
{
    self=static_cast<SessionReferencesLifetimePrefixView *>(calloc(1,sizeof(*self)));
    host=static_cast<SessionHostStorageView *>(calloc(1,sizeof(*host)));
    bombOwner=static_cast<SessionVmOwner43c4View *>(calloc(1,sizeof(*bombOwner)));
    gate=static_cast<SessionDistortionFields *>(calloc(1,sizeof(*gate)));
    g_SecondaryMaster=static_cast<SecondaryMasterView *>(calloc(1,sizeof(*g_SecondaryMaster)));
    g_SecondaryActorFiles=static_cast<SecondaryHostFilesView *>(calloc(1,sizeof(*g_SecondaryActorFiles)));
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    vms=static_cast<SceneAnimationVmView *>(calloc(32,sizeof(*vms)));
    file=static_cast<SceneAnimationFileView *>(calloc(1,sizeof(*file)));
    assert(self && host && bombOwner && gate && g_SecondaryMaster &&
        g_SecondaryActorFiles && registry && vms && file);
    g_SecondaryActorFiles->file=reinterpret_cast<AnimationFileView *>(file);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(gate);
    g_SessionOwner43c4=bombOwner; g_SessionOwner43e4=host;
    assert(reinterpret_cast<void *>(&g_SessionSettings)==&ReferenceActiveSettings);

    Reset();
    Step(0xf0); // Up-left has priority when all four directions are set.
    assert(At<int>(self,0xa1c)==5 && self->quantizedX==-384 && self->quantizedY==12416);
    assert(bindings==1 && boundScripts[0]==1);
    Step(0x10);
    assert(bindings==2 && boundScripts[1]==2);
    Step(0x80);
    assert(bindings==3 && boundScripts[2]==3);
    Step(0);
    assert(bindings==4 && boundScripts[3]==4);
    Near(At<CameraVector>(self,0x9ac).x,512);
    assert(At<int>(self,0x9b8)==0);

    Reset();
    self->secondaryTime.current=3;
    self->unknownc3fc=72;
    Step(0x88);
    assert(!Tail().offsetSet && !creates && self->unknownc3fc==30 && self->quantizedX==512);
    self->secondaryTime.current=4;
    g_AnimationTimeScale=0.5f; At<float>(self,0x825c)=0.5f;
    Step(0x88);
    assert(Tail().offsetSet==1 && creates==1 && FocusId()==100);
    assert(At<int>(self,0xa14)==128 && At<int>(self,0x9b8)==64);
    assert(self->quantizedX==576);
    Near(vms[0].offset.x,228.5f); Near(vms[0].offset.y,116); Near(vms[0].offset.z,3);
    Step(0x88);
    assert(creates==1 && FocusId()==100);
    Step(0x80);
    assert(!Tail().offsetSet && !FocusId() && vms[0].event==1);
    self->quantizedX=0x5bff; self->quantizedY=0x1001;
    Step(0x90);
    assert(self->quantizedX==0x5c00 && self->quantizedY==0x1000);

    Reset();
    ReferenceActiveEmitter &emitter=Emitter(7);
    emitter.active=2; emitter.offsets[0].x=128; emitter.offsets[0].y=-256;
    emitter.offsets[1].x=256; emitter.offsets[1].y=128;
    emitter.update=EmitterCallback; emitter.refresh=1;
    SceneAnimationVmView *mainVm=MakeVm(false), *auxVm=MakeVm(true);
    emitter.animationId=mainVm->id; emitter.auxiliaryAnimationId=auxVm->id;
    Step(0);
    assert(callbacks==1 && !emitter.refresh && emitter.previous.x==144 &&
        emitter.previous.y==12544);
    Near(mainVm->offset.x,225.125f); Near(auxVm->offset.y,114); Near(auxVm->offset.z,0);
    emitter.previous.x=0; emitter.previous.y=0;
    self->unknownc3fc=30;
    Step(0);
    assert(emitter.previous.x==43 && emitter.previous.y==3763);
    self->unknownc3fc=29;
    Step(0);
    assert(emitter.previous.x==43 && emitter.previous.y==3763);
    self->unknownc3fc=30; emitter.previous.x=143; emitter.previous.y=12543;
    Step(0);
    assert(emitter.previous.x==144 && emitter.previous.y==12544);
    emitter.refresh=1; Step(8);
    assert(Tail().offsetSet==1 && emitter.previous.x==272 && emitter.previous.y==12928);
    self->flags|=8; self->unknownc418=28; self->unknownc41c=4;
    int before=callbacks;
    Step(0);
    assert(emitter.active && self->unknownc418==29 && callbacks==before);
    Step(0);
    assert(!emitter.active && self->unknownc418==30 && !self->unknownc41c);
    assert(mainVm->event==1 && auxVm->event==1 && emitter.animationId==mainVm->id);

    Reset();
    ReferenceActiveSettings.lives=3; ReferenceActiveSettings.lifeFragments=2;
    ReferenceActiveSettings.adjustment=100;
    self->unknownc41c=5;
    self->contactTime.flags=0;
    self->graceTime.flags=0;
    gate->flags=0x23; gate->rawScore=200; gate->time.current=60;
    for(int i=0;i<8;++i)
    {
        Emitter(i).active=2;
        Emitter(i).animationId=MakeVm(false)->id;
        Emitter(i).auxiliaryAnimationId=MakeVm(true)->id;
    }
    BeginReferenceDefeatState(self);
    assert(ReferenceActiveSettings.lives==2 && ReferenceActiveSettings.adjustment==-924);
    assert(host->primaryVms[0].event==2 && host->primaryVms[1].event==2 &&
        host->primaryVms[2].event==9 && host->primaryVms[7].event==3);
    assert(self->state==2 && self->contactTime.current==0 && self->contactTime.previous==-1 &&
        self->graceTime.current==180 && self->graceTime.previous==179 &&
        self->graceTime.fraction==180 && self->graceTime.scale==&g_AnimationTimeScale);
    assert(bindings==1 && boundScripts[0]==0 && !self->unknownc41c);
    assert(gate->flags==1 && !gate->rawScore);
    for(int i=0;i<8;++i) assert(!Emitter(i).active);
    for(int i=0;i<16;++i) assert(vms[i].event==1);

    Reset();
    ReferenceActiveSettings.lives=0; ReferenceActiveSettings.adjustment=-1000;
    gate->flags=1; gate->time.current=59; gate->rawScore=20;
    bombOwner->selectionGate=1;
    BeginReferenceDefeatState(self);
    assert(ReferenceActiveSettings.lives==-1 && ReferenceActiveSettings.adjustment==-1024);
    assert(host->primaryVms[0].event==-1 && gate->flags==0x21 && gate->rawScore==20);

    free(file); free(vms); free(registry); free(g_SecondaryActorFiles);
    free(g_SecondaryMaster); free(gate); free(bombOwner); free(host); free(self);
    return 0;
}
