#include "SecondaryActorTween.hpp"
#include "SecondaryActorConstruction.hpp"
#include <assert.h>
#include <new>
#include <string.h>

float g_AnimationTimeScale=1.0f;

namespace
{
float inputScale=1.0f;
AnimationFloatPairTween Input(int mode,int duration)
{
    AnimationFloatPairTween value;
    memset(&value,0,sizeof(value));
    value.initial=AnimationFloatPair(2,-4);value.target=AnimationFloatPair(10,4);
    value.time.scale=&inputScale;value.time.flags=1;value.duration=duration;value.mode=mode;
    return value;
}
void Equal(const AnimationFloatPair &value,float x,float y)
{assert(value.x==x && value.y==y);}
void Ordinary()
{
    AnimationFloatPairTween value=Input(0,4);
    Equal(StepSecondaryActorPairTween(&value),4,-2);
    assert(value.time.previous==0 && value.time.current==1 && value.time.fraction==1 && value.duration==4);
    Equal(value.initial,2,-4);Equal(value.target,10,4);
    value=Input(1,4);Equal(StepSecondaryActorPairTween(&value),2.5f,-3.5f);
    inputScale=0.5f;value=Input(0,4);
    Equal(StepSecondaryActorPairTween(&value),3,-3);
    assert(value.time.current==0 && value.time.fraction==0.5f);
    Equal(StepSecondaryActorPairTween(&value),4,-2);
    assert(value.time.previous==0 && value.time.current==1 && value.time.fraction==1);
    inputScale=1.0f;
}
void Completion()
{
    AnimationFloatPairTween value=Input(0,2);value.time.current=1;value.time.fraction=1;
    Equal(StepSecondaryActorPairTween(&value),10,4);
    assert(value.duration==0 && value.time.previous==1 && value.time.current==2 && value.time.fraction==2);
    assert(value.time.scale==&inputScale);
    value=Input(7,1);value.time.flags=0x80;
    Equal(StepSecondaryActorPairTween(&value),2,-4);
    assert(value.duration==0 && value.time.flags==0x81 && value.time.scale==&g_AnimationTimeScale);
    assert(value.time.current==1 && value.time.previous==0 && value.time.fraction==1);
    value=Input(17,1);value.control2=AnimationFloatPair(3,4);
    Equal(StepSecondaryActorPairTween(&value),10,4);Equal(value.control2,3,4);
}
void Accumulation()
{
    AnimationFloatPairTween value=Input(7,0);value.time.current=19;value.time.fraction=19;
    Equal(StepSecondaryActorPairTween(&value),12,0);
    Equal(StepSecondaryActorPairTween(&value),22,4);
    assert(value.time.current==19 && value.time.fraction==19);
    value=Input(17,0);value.initial=AnimationFloatPair(1,2);
    value.target=AnimationFloatPair(0.5f,-1);value.control2=AnimationFloatPair(3,4);
    Equal(StepSecondaryActorPairTween(&value),4,6);Equal(value.control2,3.5f,3);
    Equal(StepSecondaryActorPairTween(&value),7.5f,9);Equal(value.control2,4,2);
}
void HermiteAndFactor()
{
    AnimationFloatPairTween value=Input(8,4);
    value.initial=AnimationFloatPair(0,8);value.target=AnimationFloatPair(8,0);
    value.control1=AnimationFloatPair(4,-4);value.control2=AnimationFloatPair(2,6);
    Equal(StepSecondaryActorPairTween(&value),1.71875f,5.90625f);
    Equal(value.initial,0,8);Equal(value.control1,4,-4);Equal(value.control2,2,6);
    value=Input(0,4);value.time.fraction=1;
    assert(SecondaryActorPairTweenFactor(&value)==0.25f);
    value.mode=1;assert(SecondaryActorPairTweenFactor(&value)==0.0625f);
    value.mode=15;assert(SecondaryActorPairTweenFactor(&value)==0);
    value.mode=16;assert(SecondaryActorPairTweenFactor(&value)==1);
    value.mode=-1;assert(SecondaryActorPairTweenFactor(&value)==0.25f);
    value.mode=18;assert(SecondaryActorPairTweenFactor(&value)==0.25f);
}
void StateStorage()
{
    typedef char SamePairLayout[(sizeof(SecondaryConstructionPairTween)==sizeof(AnimationFloatPairTween) &&
        offsetof(SecondaryConstructionPairTween,time)==offsetof(AnimationFloatPairTween,time) &&
        offsetof(SecondaryConstructionPairTween,duration)==offsetof(AnimationFloatPairTween,duration))?1:-1];
    union Storage {double alignment;unsigned char bytes[sizeof(SecondaryActorConstructionState)];} input;
    memset(input.bytes,0,sizeof(input.bytes));
    SecondaryActorConstructionState *state=new(input.bytes) SecondaryActorConstructionState;
    AnimationFloatPairTween *pair=reinterpret_cast<AnimationFloatPairTween *>(&state->pairTweens[0]);
    *pair=Input(7,2);state->pairTweens[1].duration=77;state->local.position.x=91;
    Equal(StepSecondaryActorPairTween(pair),12,0);
    assert(state->pairTweens[0].time.current==1 && state->pairTweens[1].duration==77 && state->local.position.x==91);
    Equal(StepSecondaryActorPairTween(pair),12,0);
    assert(state->pairTweens[0].duration==0 && state->pairTweens[0].time.previous==1);
}
}
int main()
{
    Ordinary();Completion();Accumulation();HermiteAndFactor();StateStorage();return 0;
}
