#include "SecondaryPulseEffect.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

float g_AnimationTimeScale=0.5f;
namespace
{
float FloatBits(unsigned int bits)
{
    float value;memcpy(&value,&bits,4);return value;
}
void Example(int alias,bool unordered)
{
    unsigned char storage[sizeof(SceneAnimationVmView)+16],before[sizeof(storage)];
    memset(storage,0xa5,sizeof(storage));
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(storage);
    CameraVector input={13.25f,-8.5f,-0.0f},expectedPosition={237.25f,7.5f,-0.0f};
    if(unordered)
    {
        input.x=FloatBits(0x7fc12345);input.y=FloatBits(0x7f800000);input.z=FloatBits(0xff800000);
        expectedPosition=input;
    }
    CameraVector retained=input;
    vm->generatedVertices=&retained;
    const CameraVector *position=&input;
    if(alias==1) { vm->offset=input;position=&vm->offset; }
    if(alias==2)
    {
        vm->generatedVertices=reinterpret_cast<void *>(0x4a000000u);
        position=reinterpret_cast<const CameraVector *>(&vm->generatedVertices);
    }
    memcpy(before,storage,sizeof(storage));
    assert(InitializeSecondaryPulseEffect(vm,position)==0 && vm->generatedVertices);
    if(alias==2)
    {
        expectedPosition.x=static_cast<float>(position->x+32.0+192.0);
        expectedPosition.y=static_cast<float>(position->y+16.0);expectedPosition.z=position->z;
        assert(expectedPosition.x!=2097376.0f); // The old slot is not the copied input.
    }
    SecondaryPulseEffectView expected;
    memset(&expected,0,sizeof(expected));expected.position=expectedPosition;
    expected.time.previous=-1;expected.time.current=0;expected.time.fraction=0;
    expected.time.scale=&g_AnimationTimeScale;expected.time.flags=1;
    expected.radius=128;expected.center.value=0x40ff0000;expected.edge.value=0x00ff00ff;
    assert(!memcmp(vm->generatedVertices,&expected,sizeof(expected)));
    SceneAnimationVmView *expectedVm=reinterpret_cast<SceneAnimationVmView *>(before);
    expectedVm->generatedVertices=vm->generatedVertices;expectedVm->offset=expectedPosition;expectedVm->layer=13;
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
