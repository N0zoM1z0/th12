#include "SessionReferencesDrawing.hpp"
#include "SessionReferenceShotSchedule.hpp"
#include "SecondaryShotConfiguration.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionReferencesInitialization.hpp"
#include "RuntimeSessionStart.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include "SecondaryItemFactory.hpp"
#include "ReplayInputRepeat.hpp"
#include "InputBackend.hpp"
#include "StageTween.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

RenderBatchView *g_RenderBatch;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryMasterView *g_SecondaryMaster;
void *g_SessionOwner43e4, *g_SessionOwner43c4;
ReplaySessionView *g_ReplaySession;
InputStateView g_InputState;
float g_AnimationTimeScale = 1.0f;
extern "C" RuntimeSessionStartSettingsView ReferenceFixtureSettings = {0};
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_ReferenceFixtureSettings")

namespace
{
SessionReferencesLifetimePrefixView *self;
SessionHostStorageView *host;
SecondaryMasterView *master;
SessionVmOwner43c4View *bombOwner;
SceneVmRegistryView *registry;
ReplaySessionView *replay;
unsigned char configurationStorage[0x268 + 8 * 8];
SecondaryShotDescriptor descriptors[8][3];
float halfTime = 0.5f;
int circles, areas, sweeps, transitions, bombs, active, defeat, refreshes,
    drops, result, replayEnd, executions, shots;
int lastFilter, lastEmit, lastProtection;
float radii[2], itemAngles[7];
int shotFrames[32], shotGroups[32];

template<class T> T &At(void *p, int offset)
{
    return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(p) + offset);
}
RuntimeSessionStartSettingsView &Settings() { return ReferenceFixtureSettings; }
ReplayInputRepeatView &Input() { return *reinterpret_cast<ReplayInputRepeatView *>(&g_InputState); }
SessionReferencesInitializationFields &Bounds()
{
    return *reinterpret_cast<SessionReferencesInitializationFields *>(self);
}
SecondaryShotConfiguration *Config()
{
    return reinterpret_cast<SecondaryShotConfiguration *>(configurationStorage);
}
void Near(float a, float b) { assert(fabs(a-b)<0.0005f); }
void Reset(int state, int frame)
{
    memset(self,0,sizeof(*self)); memset(host,0,sizeof(*host));
    memset(master,0,sizeof(*master)); memset(bombOwner,0,sizeof(*bombOwner));
    memset(replay,0,sizeof(*replay)); memset(&g_InputState,0,sizeof(g_InputState));
    memset(&Settings(),0,sizeof(Settings()));
    memset(configurationStorage,0,sizeof(configurationStorage));
    memset(descriptors,0,sizeof(descriptors));
    registry->first=registry->second=0;
    g_AnimationTimeScale=1.0f;
    g_SessionOwner43e4=host; g_SessionOwner43c4=bombOwner;
    g_SecondaryMaster=master; g_ReplaySession=replay;
    master->count=1;
    Settings().lives=2; Settings().bombs=3;
    Settings().step=100; Settings().power=100;
    self->state=state;
    self->position.x=12; self->position.y=400; self->position.z=2;
    SetStageTimer(&self->contactTime,frame);
    SetStageTimer(&self->secondaryTime,0);
    SetStageTimer(&self->graceTime,0);
    SetStageTimer(&self->timeC420,-1);
    At<CameraVector>(self,0xa08)=self->position;
    Bounds().halfExtent0.x=8; Bounds().halfExtent0.y=6; Bounds().halfExtent0.z=4;
    Bounds().halfExtent1.x=20; Bounds().halfExtent1.y=10; Bounds().halfExtent1.z=6;
    Bounds().halfExtent2.x=30; Bounds().halfExtent2.y=40; Bounds().halfExtent2.z=8;
    self->data=configurationStorage;
    At<int>(configurationStorage,0x20)=2;
    for(int g=0;g<8;++g)
    {
        Config()->groups[g].shots=descriptors[g];
        descriptors[g][0].interval=2; descriptors[g][0].unknown001=0;
        descriptors[g][1].interval=3; descriptors[g][1].unknown001=1;
        descriptors[g][2].interval=-1;
    }
    circles=areas=sweeps=transitions=bombs=active=defeat=refreshes=
        drops=result=replayEnd=executions=shots=0;
}
void Step() { assert(UpdateSessionReferences(self)==1); }
void CheckBounds()
{
    Near(Bounds().lower.x,self->position.x-8);
    Near(Bounds().upper.y,self->position.y+6);
    Near(Bounds().lower1.x,self->position.x-10);
    Near(Bounds().upper1.y,self->position.y+5);
    Near(Bounds().lower2.z,self->position.z-8);
    Near(Bounds().retainedUpper2.x,self->position.x+20);
}
}

// Observation boundaries for the independently unreconstructed owners and
// large transitive resource/actor services. The maintained update, scheduler,
// timers, area factory, motion, shot loop, registry and refresh leaf run.
int __cdecl BeginSessionBombAction() { ++bombs; return 0; }
int __stdcall UpdateReferenceActiveState(SessionReferencesLifetimePrefixView *input)
{ assert(input==self); ++active; return 0; }
void __stdcall BeginReferenceDefeatState(SessionReferencesLifetimePrefixView *input)
{ assert(input==self); ++defeat; self->state=2; SetStageTimer(&self->contactTime,0); }
void __cdecl SpendSessionBomb() { --Settings().bombs; }
void ResetSessionBombStock(SessionSettingsPrefixView *settings)
{ assert(settings==&g_SessionSettings); Settings().bombs=2; }
int __stdcall ReduceSessionSettingValue(int amount)
{
    Settings().power-=amount;
    if(Settings().power<Settings().step) Settings().power=Settings().step;
    return 0;
}
void __stdcall RefreshSecondaryReferenceEmitters(SecondaryActorReferencesView *input)
{ assert(input==g_SecondaryActorReferences); ++refreshes; }
int __stdcall CleanupSessionActorRecordsInCircle(const CameraVector *center,float radius,int emit,int filter)
{
    assert(center==&At<CameraVector>(self,0xa08) && circles<2 && !emit);
    assert(filter==(circles==0?1:0));
    radii[circles++]=radius;
    return 0;
}
int __stdcall ApplyAreaToSessionObjects(const CameraVector *center,float radius,unsigned int flags,int protect)
{
    assert(center==&At<CameraVector>(self,0xa08) && areas<2 && !flags);
    assert(protect==(areas==0?1:0)); Near(radius,radii[areas]); ++areas;
    return 0;
}
void __stdcall SweepSessionActorRecords(int filter) { ++sweeps; lastFilter=filter; }
int __stdcall TransitionSessionObjects(int emit,int protect)
{ ++transitions; lastEmit=emit; lastProtection=protect; return 0; }
SecondaryItemView *__stdcall CreateSecondaryItem(int type,const CameraVector *position,float angle,float speed)
{
    assert(type==1 && position==&self->position && speed==3 && drops<7);
    itemAngles[drops++]=angle; return 0;
}
void __cdecl ShowReplayEndMenu() { ++replayEnd; }
void __cdecl OpenReplayResultMenu() { ++result; }
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{ assert(vm==reinterpret_cast<AnimationVmView *>(&self->primaryVm)); ++executions; return 0; }
int __stdcall CreateSecondaryShot(SecondaryActorReferencesView *owner,const CameraVector *pos,
    SecondaryShotDescriptor *descriptor,int frame)
{
    assert(owner==g_SecondaryActorReferences && pos==&self->position && shots<32);
    assert(frame%descriptor->interval==static_cast<signed char>(descriptor->unknown001));
    int group=-1;
    for(int i=0;i<8;++i)
        if(descriptor==descriptors[i] || descriptor==descriptors[i]+1) group=i;
    assert(group>=0);
    shotFrames[shots]=frame; shotGroups[shots++]=group;
    return 0;
}

int main()
{
    self=static_cast<SessionReferencesLifetimePrefixView *>(calloc(1,sizeof(*self)));
    host=static_cast<SessionHostStorageView *>(calloc(1,sizeof(*host)));
    master=static_cast<SecondaryMasterView *>(calloc(1,sizeof(*master)));
    bombOwner=static_cast<SessionVmOwner43c4View *>(calloc(1,sizeof(*bombOwner)));
    replay=static_cast<ReplaySessionView *>(calloc(1,sizeof(*replay)));
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    assert(self && host && master && bombOwner && replay && registry);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(self);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    assert(reinterpret_cast<void *>(&g_SessionSettings)==&ReferenceFixtureSettings);

    Reset(0,15);
    At<int>(self,0xa20)=42; At<int>(self,0xa24)=12;
    Step();
    assert(self->state==0 && circles==2 && areas==2 && !sweeps && !active);
    Near(radii[0],320); Near(radii[1],80); Near(self->position.y,460);
    assert(!At<int>(self,0xa20) && !At<int>(self,0xa24));
    for(int i=0;i<8;++i) assert(self->emitters[i].refresh==1);
    assert(self->contactTime.current==16 && executions==1);
    CheckBounds();

    Reset(0,60);
    Step();
    assert(self->state==1 && self->contactTime.current==1 && active==1);
    assert(sweeps==2 && transitions==2 && lastFilter==1 && !lastEmit && lastProtection==1);

    Reset(1,59);
    Input().current=2; Settings().adjustment=1023;
    Step();
    assert(active==1 && bombs==1 && refreshes==1 && Settings().bombs==2);
    assert(Settings().adjustment==1024);
    self->contactTime.current=119; self->contactTime.fraction=119;
    Step(); assert(Settings().adjustment==1024);

    Reset(4,7); Input().current=2;
    Step(); assert(self->state==1 && self->contactTime.current==61 && bombs==1 && !defeat);
    Reset(4,8); master->value018=17;
    Step(); assert(defeat==1 && self->state==2 && At<unsigned int>(master,0x10)==1 && !master->value018);

    Reset(2,3); Settings().power=350;
    Step(); assert(drops==7 && refreshes==1 && Settings().power==250);
    for(int i=1;i<7;++i) Near(itemAngles[i]-itemAngles[i-1],static_cast<float>(3.141592653589793/28.0));

    Reset(2,30); Settings().lives=0; Settings().bombs=0;
    Step();
    assert(self->state==0 && self->contactTime.current==1 && Settings().bombs==2);
    assert(self->quantizedY==0xf000 && self->position.y==480 && self->position.x==0);
    Near(At<CameraVector>(self,0xa08).y,400);
    assert(self->graceTime.current==279 && self->areas[0].time.current==29 &&
        self->areas[0].damage==150 && self->areas[0].flags==3);
    Near(self->areas[0].radius,48);

    Reset(2,30); Settings().lives=-1;
    Step(); assert(result==1 && !replayEnd);
    Reset(2,30); Settings().lives=-1; At<int>(replay,0x10)=1;
    Step(); assert(!result && replayEnd==1);

    Reset(3,15);
    Step(); assert(sweeps==1 && transitions==1 && !lastFilter && lastEmit==1 && !lastProtection);

    Reset(1,3);
    SetStageTimer(&self->graceTime,5);
    SessionReferenceDamageAreaStorage &area=self->areas[127];
    area.flags=3; area.radius=10; area.scalar=2; area.angle=1;
    area.motion.speed=3;
    SetStageTimer(&area.time,1);
    Step();
    assert(self->primaryVm.flags.value&0x10000u);
    assert(self->primaryVm.alternateColor==0xff0000ff && self->graceTime.current==4);
    assert(area.flags==2 && area.time.current==0);
    Near(area.radius,12); Near(area.scalar,3); Near(area.motion.position.x,3);

    Reset(1,5); host->flags=0x10;
    self->tracked=reinterpret_cast<SecondaryActorConstructionView *>(1);
    self->trackingLocked=1; Input().current=1;
    self->timeC420.flags=0;
    Step();
    assert(!shots && !self->tracked && !self->trackingLocked);
    assert(self->timeC420.current==-1 && self->timeC420.previous==-2 &&
        self->timeC420.scale==&g_AnimationTimeScale);

    Reset(1,0); Input().current=1;
    At<int>(self,0xa20)=99;
    assert(UpdateSecondaryShotSchedule(self)==0 && !shots);
    At<int>(self,0xa20)=0;
    assert(UpdateSecondaryShotSchedule(self)==0 && shots==1 && shotFrames[0]==0 && shotGroups[0]==1);
    assert(self->timeC420.current==1);
    At<int>(self,0xc598)=1;
    assert(EmitScheduledSecondaryShots(self,4)==0 && shots==3 &&
        shotGroups[1]==4 && shotGroups[2]==4);
    SetStageTimer(&self->timeC420,14);
    assert(UpdateSecondaryShotSchedule(self)==0 && self->timeC420.current==0);
    SetStageTimer(&self->timeC420,14); Input().current=0;
    assert(UpdateSecondaryShotSchedule(self)==0 && self->timeC420.current==-1);
    SetStageTimer(&self->timeC420,5);
    self->timeC420.previous=5; self->timeC420.scale=&halfTime;
    int before=shots;
    assert(UpdateSecondaryShotSchedule(self)==0 && shots==before);
    Near(self->timeC420.fraction,5.5f);
    self->state=3; self->trackingLocked=1;
    assert(UpdateSecondaryShotSchedule(self)==0 && !self->trackingLocked);

    CameraVector point=self->position;
    Near(SessionReferenceAngleTo(self,&point),1.57079632679f);
    point.x+=10; Near(SessionReferenceAngleTo(self,&point),0);
    point=self->position; point.y-=10;
    Near(SessionReferenceAngleTo(self,&point),-1.57079632679f);

    free(registry); free(replay); free(bombOwner); free(master); free(host); free(self);
    return 0;
}
