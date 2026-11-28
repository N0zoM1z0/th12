#include "SecondaryActorGlobals.hpp"
#include "SecondaryActorGeometry.hpp"
#include "SecondaryReferenceState.hpp"
#include "SceneAnimationVm.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"
#include <assert.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

// Explicit physical inputs, without constructors, game virtual replacements or
// address anchors. Only the actual qualified accessors are executed here.
extern "C" { SecondaryActorGlobalSettingsView ActorGlobalSettingsStorage; }
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_ActorGlobalSettingsStorage")
SecondaryMasterView *g_SecondaryMaster;
SecondaryActorReferencesView *g_SecondaryActorReferences;
RenderBatchView *g_RenderBatch;
MainRuntimeView g_MainRuntime={0};
RandomStateView g_TextRandomState={0};

namespace
{
float Bits(unsigned int bits)
{ float result;memcpy(&result,&bits,4);return result; }
int Integer(SecondaryActorConstructionView *actor,int reference)
{ return actor->SecondaryActorConstructionView::ReadGlobalInt(reference); }
float Real(SecondaryActorConstructionView *actor,int reference)
{ return actor->SecondaryActorConstructionView::ReadGlobalFloat(reference); }
int *IntPointer(SecondaryActorConstructionView *actor,int reference)
{ return actor->SecondaryActorConstructionView::GlobalIntPointer(reference); }
float *FloatPointer(SecondaryActorConstructionView *actor,int reference)
{ return actor->SecondaryActorConstructionView::GlobalFloatPointer(reference); }
void ResetRandom()
{ g_TextRandomState.seed=0x8000;g_TextRandomState.unknown02=0xa5a5;g_TextRandomState.calls=41; }
void CheckRandom()
{ assert(g_TextRandomState.seed==0xbfcf && g_TextRandomState.calls==43 && g_TextRandomState.unknown02==0xa5a5); }
void RandomExamples(SecondaryActorConstructionView *actor)
{
    for(int locked=0;locked<2;++locked)
    {
        g_MainRuntime.flags=locked?0x8000:0;
        ResetRandom();assert(Integer(actor,-10000)==-1327632397);CheckRandom();
        // Native FILD plus unsigned correction returns the integer in extended
        // precision. A float storage boundary, rather than the ABI, rounds it.
        ResetRandom();assert(static_cast<double>(Real(actor,-10000))==2967334899.0);CheckRandom();
        ResetRandom();volatile float stored=Real(actor,-10000);
        assert(stored==2967334912.0f);CheckRandom();
        ResetRandom();assert(Integer(actor,-9999)==0);CheckRandom();
        ResetRandom();assert(Real(actor,-9999)==0.6908864974975586f);CheckRandom();
        ResetRandom();assert(Integer(actor,-9987)==0);CheckRandom();
        ResetRandom();assert(Real(actor,-9987)==0.3817729949951172f);CheckRandom();
        ResetRandom();assert(Real(actor,-9998)==1.1993752717971802f);CheckRandom();
        ResetRandom();assert(Integer(actor,-9998)==0);
        assert(g_TextRandomState.calls==41 && g_TextRandomState.seed==0x8000);
        assert(g_MainRuntime.criticalDepth[10]==0);
    }
    g_MainRuntime.flags=0;
}
void GeometryExamples(SecondaryReferenceStateView *references)
{
    CameraVector from={0,0,Bits(0x7fc00001)},to={3,4,Bits(0x7f800000)};
    assert(SecondaryActorDistanceXY(&from,&to)==5.0f);
    assert(SecondaryActorDistanceXY(&to,&from)==5.0f);
    to.x=1.0e20f;to.y=0;
    assert(SecondaryActorDistanceXY(&from,&to)==Bits(0x7f800000)); // Float squared-distance overflow.
    to.x=Bits(0x7fc00001);
    float result=SecondaryActorDistanceXY(&from,&to);assert(result!=result);
    SecondaryMotionView motion;memset(&motion,0,sizeof(motion));motion.velocity.y=-1;
    assert(SecondaryActorVelocityAngle(&motion)==Bits(0xbfc90fdb));
    motion.velocity.x=Bits(0x80000000);motion.velocity.y=Bits(0x80000000);
    assert(SecondaryActorVelocityAngle(&motion)==Bits(0xc0490fdb));
    references->position.x=3;references->position.y=4;
    to.x=3;to.y=4;to.z=99;
    assert(SecondaryActorReferenceAngle(&to)==Bits(0x3fc90fdb));
    references->position.x=references->position.y=0;
    to.x=to.y=Bits(0x80000000);
    assert(SecondaryActorReferenceAngle(&to)==Bits(0x3fc90fdb));
    references->position.x=16777216.0f;references->position.y=16777216.0f;
    to.x=-1;to.y=0;
    assert(SecondaryActorReferenceAngle(&to)==Bits(0x3f490fdb)); // Deltas round before atan2.
    to.x=Bits(0x7fc00001);
    result=SecondaryActorReferenceAngle(&to);assert(result!=result);
}
void Variables(SecondaryActorConstructionView *actor,SecondaryActorConstructionView *selected)
{
    const int integers[]={7,-9,123456,-17};
    const float reals[]={1.75f,-2.75f,3.125f,-4.5f,5.25f,-6.75f,7.5f,-8.125f};
    for(int i=0;i<4;++i)
    {
        int *own=IntPointer(actor,-9985+i),*other=IntPointer(actor,-9943+i);
        assert(reinterpret_cast<unsigned char *>(own)==reinterpret_cast<unsigned char *>(actor)+0x127c+i*4);
        assert(reinterpret_cast<unsigned char *>(other)==reinterpret_cast<unsigned char *>(selected)+0x127c+i*4);
        *own=integers[i];*other=integers[i]+100;
        assert(Integer(actor,-9985+i)==integers[i] && Real(actor,-9985+i)==static_cast<float>(integers[i]));
        assert(Integer(actor,-9943+i)==integers[i]+100 && Real(actor,-9943+i)==static_cast<float>(integers[i]+100));
    }
    for(int i=0;i<8;++i)
    {
        int reference=i<4?-9981+i:-9939+i;
        float *own=FloatPointer(actor,reference);
        assert(reinterpret_cast<unsigned char *>(own)==reinterpret_cast<unsigned char *>(actor)+0x128c+i*4);
        *own=reals[i];
        assert(Real(actor,reference)==reals[i] && Integer(actor,reference)==static_cast<int>(reals[i]));
        if(i<4)
        {
            float *other=FloatPointer(actor,-9939+i);*other=reals[i]+10;
            assert(reinterpret_cast<unsigned char *>(other)==reinterpret_cast<unsigned char *>(selected)+0x128c+i*4);
            assert(Real(actor,-9939+i)==reals[i]+10);
            assert(Integer(actor,-9939+i)==static_cast<int>(reals[i]+10));
        }
    }
    for(int i=0;i<3;++i)
    {
        int *cell=IntPointer(actor,-9949+i);
        assert(reinterpret_cast<unsigned char *>(cell)==reinterpret_cast<unsigned char *>(g_SecondaryMaster)+0x10+i*4);
        *cell=-100+i;
        assert(Integer(actor,-9949+i)==-100+i && Real(actor,-9949+i)==static_cast<float>(-100+i));
    }
    const int unsupported[]={INT_MIN,INT_MAX,0,-10000,-9998,-9958,-9931};
    for(unsigned int i=0;i<sizeof(unsupported)/sizeof(unsupported[0]);++i)
    {
        assert(!IntPointer(actor,unsupported[i]) && !FloatPointer(actor,unsupported[i]));
    }
}
void ValueExamples(SecondaryActorConstructionView *actor,SecondaryActorConstructionView *selected,
    SecondaryReferenceStateView *references)
{
    actor->state.world.position.x=3;actor->state.world.position.y=4;
    actor->state.local.position.x=-4.75f;actor->state.local.position.y=2.5f;
    actor->state.offset.position.x=6.25f;actor->state.offset.position.y=-7.5f;
    actor->state.frame.current=17;actor->state.frame.fraction=17.75f;
    assert(Integer(actor,-9988)==17 && Real(actor,-9988)==17.75f);
    assert(Integer(actor,-9995)==-4 && Real(actor,-9995)==-4.75f);
    assert(Integer(actor,-9974)==2 && Real(actor,-9974)==2.5f);
    actor->state.local.position.x=Bits(0x7fc00001);assert(Integer(actor,-9995)==INT_MIN);
    actor->state.local.position.x=-4.75f;
    actor->state.world.velocity.x=0;actor->state.world.velocity.y=-1;
    assert(Integer(actor,-9958)==-1 && Real(actor,-9958)==Bits(0xbfc90fdb));
    references->position.x=references->position.y=0;
    assert(Integer(actor,-9944)==5 && Real(actor,-9944)==5.0f);
    assert(Integer(actor,-9989)==0 && Integer(actor,-9956)==0 && Integer(actor,-9955)==0);
    g_SecondaryMaster->slot01c=NULL;
    assert(Real(actor,-9963)==0 && Real(actor,-9962)==128);
    g_SecondaryMaster->slot01c=reinterpret_cast<SecondaryActorDeleteView *>(selected);
    selected->state.world.position.x=-19.5f;selected->state.world.position.y=23.25f;
    assert(Integer(actor,-9963)==-19 && Real(actor,-9963)==-19.5f);
    assert(Integer(actor,-9962)==23 && Real(actor,-9962)==23.25f);
    ActorGlobalSettingsStorage.value050=INT_MAX;ActorGlobalSettingsStorage.value054=1;
    assert(Integer(actor,-9945)==-1 && Real(actor,-9945)==-1.0f);
    g_SecondaryMaster->unknown078=0xffffffff;
    assert(Integer(actor,-9931)==-1 && Real(actor,-9931)==-1.0f);
    for(int difficulty=0;difficulty<4;++difficulty)
    {
        ActorGlobalSettingsStorage.difficulty=difficulty;
        for(int i=0;i<4;++i)
            assert(Integer(actor,-9953+i)==(i==difficulty) && Real(actor,-9953+i)==static_cast<float>(i==difficulty));
    }
    actor->state.flags=0xa5800000;
    assert(Integer(actor,-9986)==1 && Real(actor,-9986)==1);
    actor->state.flags&=~0x800000u;
    assert(Integer(actor,-9986)==0 && Real(actor,-9986)==0);
    actor->state.animationIds[0]=0x9876;
    RenderBatchView *saved=g_RenderBatch;g_RenderBatch=NULL;
    assert(Real(actor,-9961)==0 && actor->state.animationIds[0]==0x9876);
    g_RenderBatch=saved;actor->state.animationIds[0]=7;
    assert(Integer(actor,-9961)==-123 && actor->state.animationIds[0]==7);
    unsigned char before[0x27b8];memcpy(before,actor,sizeof(before));
    assert(Integer(actor,-9957)==1 && Real(actor,-9957)==1);
    assert(Integer(actor,INT_MAX)==0 && Real(actor,INT_MAX)==0);
    assert(!memcmp(before,actor,sizeof(before)));
}
}
int main()
{
    assert(reinterpret_cast<void *>(&g_SessionSettings)==&ActorGlobalSettingsStorage);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    SecondaryActorConstructionView *actor=static_cast<SecondaryActorConstructionView *>(calloc(1,0x27b8));
    SecondaryActorConstructionView *selected=static_cast<SecondaryActorConstructionView *>(calloc(1,0x27b8));
    SecondaryReferenceStateView *references=static_cast<SecondaryReferenceStateView *>(calloc(1,sizeof(*references)));
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(references);
    g_SecondaryMaster=static_cast<SecondaryMasterView *>(calloc(1,sizeof(*g_SecondaryMaster)));
    g_SecondaryMaster->slot01c=reinterpret_cast<SecondaryActorDeleteView *>(selected);
    AnimationBindingListsView *lists=static_cast<AnimationBindingListsView *>(calloc(1,sizeof(*lists)));
    SceneAnimationVmView *vm=static_cast<SceneAnimationVmView *>(calloc(1,0x4b4));
    assert(actor && selected && references && g_SecondaryMaster && lists && vm);
    vm->id=7;vm->scriptId=-123;
    AnimationBindingNodeView node={reinterpret_cast<AnimationBindingVmView *>(vm),NULL};lists->first=&node;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(lists);
    GeometryExamples(references);RandomExamples(actor);Variables(actor,selected);ValueExamples(actor,selected,references);
    free(vm);free(lists);free(g_SecondaryMaster);free(references);free(selected);free(actor);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    return 0;
}
