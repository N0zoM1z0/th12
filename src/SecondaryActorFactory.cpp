#include "SecondaryActorFactory.hpp"
#include "SecondaryActorStateUpdate.hpp"
#include "SecondaryActorEnding.hpp"
#include "RuntimeSessionLifetime.hpp"

namespace
{
struct CreationDifficultyView
{
    unsigned char unknown000[0x68];
    unsigned int index;
};
struct CreationAnimationView
{
    int unknown220,mode,index;
};
union CreationFlags
{
    unsigned int value;
    struct
    {
        unsigned int unknownLow:18,flag18:1,unknownMiddle:6,flag25:1,unknownHigh:6;
    } bits;
};
typedef char CreationViews[(
    offsetof(CreationDifficultyView,index)==0x68 &&
    sizeof(CreationAnimationView)==sizeof(((SecondaryActorConstructionState *)0)->unknown220) &&
    sizeof(CreationFlags)==4 &&
    offsetof(SecondaryActorConstructionView,main)+offsetof(SecondaryVm,difficulty)==0x1024 &&
    sizeof(((SecondaryActorConstructionState *)0)->unknown23c)==sizeof(((SecondaryActorCreationParameters *)0)->values))?1:-1];
}

SecondaryActorConstructionView *__stdcall CreateSecondaryActor(const char *name,
    const SecondaryActorCreationParameters *parameters)
{
    SecondaryMasterView *master=g_SecondaryMaster;
    SecondaryActorConstructionView *actor=new SecondaryActorConstructionView(name);
    SecondaryActorConstructionState &state=actor->state;
    state.local.position=parameters->position;
    state.unknown1604=parameters->value1604;
    state.counter.value=parameters->counterValue;
    state.counter.unknown004=parameters->counterValue;
    state.effect.id=parameters->primaryDrop;
    reinterpret_cast<CreationFlags *>(&state.flags)->bits.flag18=parameters->flag18;
    actor->main.difficulty=static_cast<unsigned char>(1u <<
        (reinterpret_cast<CreationDifficultyView *>(&g_SessionSettings)->index&31));
    memcpy(state.unknown23c,parameters->values,sizeof(parameters->values));
    StageTimerView &time=state.timer1690;
    if(!(time.flags&1))
    {
        time.fraction=0.0f;time.current=0;time.previous=-999999;
        time.scale=&g_AnimationTimeScale;time.flags|=1;
    }
    time.current=2;time.fraction=2.0f;time.previous=1;
    state.unknown234=0;
    reinterpret_cast<CreationFlags *>(&state.flags)->bits.flag25=parameters->flag25;
    if(parameters->counterValue>=1000) state.flags|=0x20000000;
    // Scripts run once while this actor is still absent from the master list.
    // Native ignores the update result and publishes the node afterwards.
    UpdateSecondaryActorState(reinterpret_cast<SecondaryActorStateView *>(&state));
    actor->unknown27b4=master->unknown074;
    SecondaryActorEndingSettings *ending=reinterpret_cast<SecondaryActorEndingSettings *>(state.unknown1678);
    ending->sound=(master->unknown074&1)+3;
    ending->script=84;
    CreationAnimationView *animation=reinterpret_cast<CreationAnimationView *>(state.unknown220);
    if(animation->mode==1)
        switch(animation->index)
        {
        case 0: case 54: ending->script=84;break;
        case 5: case 55: ending->script=81;break;
        case 15: case 57: ending->script=90;break;
        case 10: case 56: ending->script=87;break;
        }
    ending->fileIndex=0;
    SecondaryConstructionNode *node=&state.node;
    if(!master->first) master->first=reinterpret_cast<SecondaryMasterActorNodeView *>(node);
    else
    {
        SecondaryConstructionNode *tail=reinterpret_cast<SecondaryConstructionNode *>(master->last);
        if(tail->next)
        {
            node->next=tail->next;
            tail->next->previous=node;
        }
        tail->next=node;
        node->previous=tail;
    }
    master->count=static_cast<int>(static_cast<unsigned int>(master->count)+1);
    master->last=reinterpret_cast<SecondaryMasterActorNodeView *>(node);
    master->unknown078=master->unknown074;
    if(++master->unknown074==0) master->unknown074=1;
    return actor;
}
