#include "SecondaryRibbonEmitter.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

float g_AnimationTimeScale=0.5f;
namespace
{
void Example(int alias,bool unordered)
{
    unsigned char storage[sizeof(SceneAnimationVmView)+16],before[sizeof(storage)];
    memset(storage,0xa5,sizeof(storage));
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(storage);
    CameraVector input={13.25f,-8.5f,-0.0f};
    if(unordered)
    {
        const unsigned int bits[3]={0x7fa12345,0xffc23456,0x80000000};
        memcpy(&input,bits,sizeof(input));
    }
    CameraVector retained=input;vm->generatedVertices=&retained;vm->flags.value|=2;
    const CameraVector *position=&input;
    if(alias==1) { vm->offset=input;position=&vm->offset; }
    if(alias==2)
    {
        vm->generatedVertices=reinterpret_cast<void *>(0x4a000000u);
        position=reinterpret_cast<const CameraVector *>(&vm->generatedVertices);
    }
    memcpy(before,storage,sizeof(storage));
    assert(InitializeSecondaryRibbonEmitter(vm,position)==0 && vm->generatedVertices);
    SceneAnimationVmView *expectedVm=reinterpret_cast<SceneAnimationVmView *>(before);
    expectedVm->generatedVertices=vm->generatedVertices;
    CameraVector expectedPosition=input;
    if(alias==2)memcpy(&expectedPosition,&expectedVm->generatedVertices,sizeof(expectedPosition));
    SecondaryRibbonEmitterView expected;
    memset(&expected,0,sizeof(expected));expected.position=expectedPosition;
    expected.time.previous=-1;expected.time.current=0;expected.time.fraction=0;
    expected.time.scale=&g_AnimationTimeScale;expected.time.flags=1;
    expected.speeds[0]=18;expected.speeds[1]=-18;
    assert(!memcmp(vm->generatedVertices,&expected,sizeof(expected)));
    expectedVm->offset=expectedPosition;expectedVm->flags.value&=~2u;
    assert(!memcmp(storage,before,sizeof(storage)));
    assert(!memcmp(&input,&retained,sizeof(input)));
    free(vm->generatedVertices);
}
}
int main()
{
    Example(0,false);Example(0,true);Example(1,false);Example(2,false);
    return 0;
}
