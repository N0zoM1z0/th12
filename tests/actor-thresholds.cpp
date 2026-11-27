#include "SecondaryActorThresholds.hpp"
#include "SessionHostState.hpp"
#include "SessionLowerCleanup.hpp"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

SecondaryMasterView *g_SecondaryMaster;
StageDistortionGateView *g_StageDistortionGate;
void *g_SessionOwner43e4,*g_SessionOwner43c4;
float g_AnimationTimeScale=1.0f;

namespace
{
const char life[]="life",timed[]="timed",later[]="later";
float alternateScale=0.5f;
// Prepared physical receiver inputs; no actor construction/game execution claim.
SecondaryActorConstructionView *Input()
{
    SecondaryActorConstructionView *out=static_cast<SecondaryActorConstructionView *>(calloc(1,sizeof(*out)));
    assert(out);
    for(int i=0;i<8;++i)
    {out->state.slots[i].lifeThreshold=-1;out->state.slots[i].frameLimit=-1;}
    out->state.counter.value=200;return out;
}
void Arm(SecondaryActorConstructionView *actor,int threshold=0,int limit=125)
{
    actor->state.slots[0].lifeThreshold=threshold;actor->state.slots[0].frameLimit=limit;
    actor->state.slots[0].lifeScript=life;actor->state.slots[0].frameScript=timed;
}
void LifeCases()
{
    SecondaryActorConstructionView *actor=Input();
    actor->state.frame.current=17;actor->state.flags=0x800040;
    assert(!SelectSecondaryActorThresholdScript(actor));
    assert(actor->state.counter.unknown008==200 && actor->state.counter.baseline==0 && actor->state.frame.current==17);
    Arm(actor,100,-1);actor->state.slots[1].lifeThreshold=250;actor->state.slots[1].lifeScript=later;
    assert(!SelectSecondaryActorThresholdScript(actor));
    assert(actor->state.counter.unknown008==100 && actor->state.counter.baseline==100 && actor->state.slots[1].lifeThreshold==250);
    actor->state.counter.value=90;actor->state.frame.flags=0x80;
    assert(SelectSecondaryActorThresholdScript(actor)==life);
    assert(actor->state.counter.value==100 && actor->state.counter.unknown008==-10 && actor->state.counter.baseline==100);
    assert(actor->state.slots[0].lifeThreshold==-1 && actor->state.slots[1].lifeThreshold==250 && actor->state.flags==0x40);
    assert(actor->state.frame.previous==-1 && actor->state.frame.current==0 && actor->state.frame.fraction==0);
    assert(actor->state.frame.flags==0x81 && actor->state.frame.scale==&g_AnimationTimeScale);
    free(actor);
    actor=Input();Arm(actor,1,-1);actor->state.counter.value=INT_MIN;
    assert(SelectSecondaryActorThresholdScript(actor)==life && actor->state.counter.unknown008==INT_MAX);
    free(actor);
    actor=Input();Arm(actor,100,-1);actor->state.counter.value=90;actor->state.slots[0].lifeScript=0;
    assert(!SelectSecondaryActorThresholdScript(actor) && actor->state.counter.value==100 && actor->state.slots[0].lifeThreshold==-1);
    free(actor);
}
void CountdownCases(SessionHostLoadedFieldsView &host,unsigned int *gate,SecondaryMasterView &master)
{
    SecondaryActorConstructionView *actor=Input();Arm(actor);actor->state.frame.current=3;
    actor->state.slots[1].lifeThreshold=50;actor->state.slots[1].frameLimit=1;actor->state.slots[1].frameScript=later;
    host.stateIndex1=77;
    assert(!SelectSecondaryActorThresholdScript(actor));
    assert(host.stateIndex0==2 && host.unknown6d3c==3 && host.stateIndex1==77);
    assert(actor->state.frame.current==3 && actor->state.slots[0].lifeThreshold==0 && actor->state.slots[1].lifeThreshold==50);
    actor->state.slots[0].frameLimit=7000;actor->state.frame.current=1;
    assert(!SelectSecondaryActorThresholdScript(actor) && host.stateIndex0==99 && host.unknown6d3c==99);
    actor->state.slots[0].frameLimit=125;actor->state.frame.current=126;
    actor->state.frame.flags=0x81;actor->state.frame.scale=&alternateScale;actor->state.flags=0x40;
    gate[0x7c/4]=8;master.value018=91;
    assert(SelectSecondaryActorThresholdScript(actor)==timed);
    assert(host.stateIndex0==0 && host.unknown6d3c==0xffffffffu && host.stateIndex1==77);
    assert(actor->state.counter.value==0 && actor->state.slots[0].lifeThreshold==-1 && actor->state.flags==0x800040);
    assert(actor->state.frame.previous==-1 && actor->state.frame.current==0 && actor->state.frame.scale==&alternateScale);
    assert(master.value018==91 && gate[0x7c/4]==8);
    free(actor);
}
void DistortionCase(SessionVmOwner43c4View &selection,unsigned int *gate,SecondaryMasterView &master,
    unsigned int flags,int age,int selectionValue,unsigned int expected,bool resetWord)
{
    SecondaryActorConstructionView *actor=Input();Arm(actor,20,1);actor->state.frame.current=1;
    gate[0x7c/4]=flags;gate[0x28/4]=static_cast<unsigned int>(age);gate[0x80/4]=91;
    selection.selectionGate=selectionValue;master.value018=92;
    assert(SelectSecondaryActorThresholdScript(actor)==timed);
    assert(gate[0x7c/4]==expected && gate[0x80/4]==(resetWord?0u:91u) && master.value018==0);
    free(actor);
}
}
int main()
{
    LifeCases(); // Neither session pointer is needed on the life-only path.
    SessionHostLoadedFieldsView *host=static_cast<SessionHostLoadedFieldsView *>(calloc(1,sizeof(*host)));
    SessionVmOwner43c4View *selection=static_cast<SessionVmOwner43c4View *>(calloc(1,sizeof(*selection)));
    assert(host && selection);g_SessionOwner43e4=host;g_SessionOwner43c4=selection;
    unsigned int gate[0xc0/4]={0};g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(gate);
    SecondaryMasterView master;
    CountdownCases(*host,gate,master);
    DistortionCase(*selection,gate,master,0x63,60,0,0x41,true);
    DistortionCase(*selection,gate,master,1,59,1,0x21,false);
    DistortionCase(*selection,gate,master,1,59,0,1,false);
    DistortionCase(*selection,gate,master,0x40,60,1,0x40,false);
    free(selection);free(host);return 0;
}
