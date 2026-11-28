#include "SecondaryTrailEffect.hpp"
#include "SecondaryGreenTrailEffect.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime={0};
RandomStateView g_TextRandomState={0,0xbeef,11};
float g_AnimationTimeScale=0.5f;

namespace
{
float FloatBits(unsigned int bits)
{
    float value;memcpy(&value,&bits,4);return value;
}
void Example(unsigned short seed,unsigned short finalSeed,unsigned int angleBits,
    const CameraVector &input,bool alias,bool green=false)
{
    unsigned char storage[sizeof(SceneAnimationVmView)+16],before[sizeof(storage)];
    memset(storage,0xa5,sizeof(storage));
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(storage);
    if(alias)vm->offset=input;
    const CameraVector *position=alias?&vm->offset:&input;
    memcpy(before,storage,sizeof(storage));
    g_TextRandomState.seed=seed;g_TextRandomState.calls=11;
    SecondaryEffectInitializer initialize=green?InitializeSecondaryGreenTrailEffect:InitializeSecondaryTrailEffect;
    assert(initialize(vm,position)==0);
    assert(g_TextRandomState.seed==finalSeed && g_TextRandomState.calls==13);
    assert(g_TextRandomState.unknown02==0xbeef);
    SecondaryTrailEffectView *effect=static_cast<SecondaryTrailEffectView *>(vm->generatedVertices);
    assert(effect && vm->layer==13);
    SceneAnimationVmView *expectedVm=reinterpret_cast<SceneAnimationVmView *>(before);
    expectedVm->generatedVertices=effect;expectedVm->offset=input;expectedVm->layer=13;
    assert(!memcmp(storage,before,sizeof(storage)));
    SecondaryTrailEffectView expected;
    memset(&expected,0,sizeof(expected));
    expected.points[0].x=input.x;expected.points[0].y=input.y;
    expected.angle=FloatBits(angleBits);
    expected.time.previous=0;expected.time.current=1;expected.time.fraction=1;
    expected.time.scale=&g_AnimationTimeScale;expected.time.flags=1;
    const unsigned int colors[16]={
        0xffff40ff,0xffdf40ff,0xffbf40ff,0xff9f40ff,
        0xff7f40ff,0xff5f40ff,0xff3f40ff,0xff1f40ff,
        0xff0040ff,0xef0040ff,0xdf0040ff,0xcf0040ff,
        0xbf0040ff,0xaf0040ff,0x9f0040ff,0x8f0040ff};
    memcpy(expected.colors,colors,sizeof(colors));
    const unsigned int greenColors[16]={
        0xff40ffff,0xff40ffdf,0xff40ffbf,0xff40ff9f,
        0xff40ff7f,0xff40ff5f,0xff40ff3f,0xff40ff1f,
        0xff40ff00,0xef40ff00,0xdf40ff00,0xcf40ff00,
        0xbf40ff00,0xaf40ff00,0x9f40ff00,0x8f40ff00};
    if(green)memcpy(expected.colors,greenColors,sizeof(greenColors));
    assert(!memcmp(effect,&expected,sizeof(expected)));
    assert(!g_MainRuntime.criticalDepth[10]);
    free(effect);
}
void Updates()
{
    unsigned char vmStorage[sizeof(SceneAnimationVmView)];
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(vmStorage);
    SecondaryTrailEffectView effect;
    memset(&effect,0,sizeof(effect));
    vm->generatedVertices=&effect;
    effect.points[0].x=2;effect.points[0].y=3;
    SetStageTimer(&effect.time,1);g_AnimationTimeScale=0.5f;
    effect.colors[0].value=0x0f123456;
    effect.colors[1].value=0x07123456;
    SecondaryTrailEffectView expected=effect;
    g_TextRandomState.seed=0x5678;g_TextRandomState.calls=11;
    assert(UpdateSecondaryTrailEffect(vm)==0);
    expected.points[1].x=12.842479705810547f;expected.points[1].y=3;
    expected.angle=0.03719204664230347f;
    expected.colors[0].bytes.alpha=0;
    expected.time.previous=1;expected.time.current=1;expected.time.fraction=1.5f;
    assert(!memcmp(&effect,&expected,sizeof(effect)));
    assert(g_TextRandomState.calls==15 && g_TextRandomState.seed==0x156d);
    // Same integer frame advances the fraction without fading or sampling RNG.
    assert(UpdateSecondaryTrailEffect(vm)==0);
    expected.time.current=2;expected.time.fraction=2;
    assert(!memcmp(&effect,&expected,sizeof(effect)) && g_TextRandomState.calls==15);

    // A frozen clock still generates once on an initially new frame.
    memset(&effect,0,sizeof(effect));SetStageTimer(&effect.time,1);
    g_AnimationTimeScale=0;g_TextRandomState.seed=0x5678;g_TextRandomState.calls=0;
    assert(UpdateSecondaryTrailEffect(vm)==0 && g_TextRandomState.calls==4);
    expected=effect;
    for(int frozen=0;frozen<3;++frozen)
        assert(UpdateSecondaryTrailEffect(vm)==0 && !memcmp(&effect,&expected,sizeof(effect)));

    // Unit-rate current and fraction advance independently; neither is repaired.
    memset(&effect,0,sizeof(effect));SetStageTimer(&effect.time,5);
    effect.time.previous=5;effect.time.fraction=40.25f;g_AnimationTimeScale=1;
    unsigned int calls=g_TextRandomState.calls;
    assert(UpdateSecondaryTrailEffect(vm)==0 && effect.time.previous==5);
    assert(effect.time.current==6 && effect.time.fraction==41.25f && g_TextRandomState.calls==calls);

    // Last permitted point updates once; alpha clamps and later completion is inert.
    memset(&effect,0,sizeof(effect));SetStageTimer(&effect.time,15);
    effect.points[14].x=2;effect.points[14].y=3;
    for(int index=0;index<16;++index)effect.colors[index].value=0xff123456;
    effect.colors[0].bytes.alpha=0;effect.colors[1].bytes.alpha=15;effect.colors[2].bytes.alpha=16;
    expected=effect;g_TextRandomState.seed=0x5678;g_TextRandomState.calls=0;
    assert(UpdateSecondaryTrailEffect(vm)==0);
    expected.points[15].x=12.842479705810547f;expected.points[15].y=3;
    expected.angle=0.03719204664230347f;
    for(int alpha=0;alpha<15;++alpha)
        expected.colors[alpha].bytes.alpha=alpha<3?0:239;
    expected.time.previous=15;expected.time.current=16;expected.time.fraction=16;
    assert(!memcmp(&effect,&expected,sizeof(effect)) && g_TextRandomState.calls==4);
    effect.time.scale=0;expected=effect;
    assert(UpdateSecondaryTrailEffect(vm)==1 && !memcmp(&effect,&expected,sizeof(effect)));
    assert(g_TextRandomState.calls==4);
}
void Lifetime(float scale,int expectedTicks,bool green=false)
{
    unsigned char vmStorage[sizeof(SceneAnimationVmView)];
    memset(vmStorage,0xa5,sizeof(vmStorage));
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(vmStorage);
    CameraVector position={2,3,4};
    g_TextRandomState.seed=0x8000;g_TextRandomState.calls=0;g_AnimationTimeScale=scale;
    SecondaryEffectInitializer initialize=green?InitializeSecondaryGreenTrailEffect:InitializeSecondaryTrailEffect;
    assert(initialize(vm,&position)==0);
    SecondaryTrailEffectView *effect=static_cast<SecondaryTrailEffectView *>(vm->generatedVertices);
    int ticks=0;
    while(UpdateSecondaryTrailEffect(vm)==0)assert(++ticks<=expectedTicks);
    assert(ticks==expectedTicks && effect->time.current==16 && effect->time.previous==15);
    assert(effect->time.fraction==16 && g_TextRandomState.calls==62);
    assert(effect->points[0].x==2 && effect->points[0].y==3);
    for(int index=1;index<16;++index)
    {
        double dx=static_cast<double>(effect->points[index].x)-effect->points[index-1].x;
        double dy=static_cast<double>(effect->points[index].y)-effect->points[index-1].y;
        double length=sqrt(dx*dx+dy*dy);
        assert(length>=7.99999 && length<=16.00001);
    }
    assert(effect->colors[0].value==(green?0x0f40ffffu:0x0fff40ffu));
    assert(effect->colors[15].value==(green?0x8f40ff00u:0x8f0040ffu));
    SecondaryTrailEffectView before=*effect;
    assert(UpdateSecondaryTrailEffect(vm)==1 && !memcmp(&before,effect,sizeof(before)));
    assert(g_TextRandomState.calls==62 && !g_MainRuntime.criticalDepth[10]);
    free(effect);
}
}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    for(int locking=0;locking<2;++locking)
    {
        g_MainRuntime.flags=locking?0x8000:0;
        CameraVector position={13.25f,-8.5f,-0.0f};
        Example(0x5678,0x624a,0xbf68bbb4,position,false);
        Example(0x8000,0xbfcf,0x3f998521,position,true);
        Example(0x5678,0x624a,0xbf68bbb4,position,false,true);
        Example(0x8000,0xbfcf,0x3f998521,position,true,true);
        position.x=FloatBits(0x7fc12345);position.y=-0.0f;position.z=FloatBits(0x7f800000);
        Example(0x8000,0xbfcf,0x3f998521,position,false);
        Example(0x8000,0xbfcf,0x3f998521,position,false,true);
        Updates();
        Lifetime(1.0f,15);Lifetime(0.5f,30);
        Lifetime(1.0f,15,true);Lifetime(0.5f,30,true);
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    return 0;
}
