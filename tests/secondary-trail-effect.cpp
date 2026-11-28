#include "SecondaryTrailEffect.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"
#include <assert.h>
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
    const CameraVector &input,bool alias)
{
    unsigned char storage[sizeof(SceneAnimationVmView)+16],before[sizeof(storage)];
    memset(storage,0xa5,sizeof(storage));
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(storage);
    if(alias)vm->offset=input;
    const CameraVector *position=alias?&vm->offset:&input;
    memcpy(before,storage,sizeof(storage));
    g_TextRandomState.seed=seed;g_TextRandomState.calls=11;
    SecondaryEffectInitializer initialize=InitializeSecondaryTrailEffect;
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
    assert(!memcmp(effect,&expected,sizeof(expected)));
    assert(!g_MainRuntime.criticalDepth[10]);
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
        position.x=FloatBits(0x7fc12345);position.y=-0.0f;position.z=FloatBits(0x7f800000);
        Example(0x8000,0xbfcf,0x3f998521,position,false);
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    return 0;
}
