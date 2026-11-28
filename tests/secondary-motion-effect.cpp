#include "SecondaryMotionEffect.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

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
    SecondaryMotionView input;
    input.position.x=13.25f;input.position.y=-0.0f;input.position.z=-7;
    input.velocity.x=2;input.velocity.y=-3;input.velocity.z=4;
    input.speed=1.25f;input.angle=-2;input.radius=3.5f;
    input.radialVelocity=-4.5f;input.tilt=5.25f;input.ellipseRatio=0.5f;input.flags=0xcafebabe;
    if(unordered)
    {
        input.position.x=FloatBits(0x7fc12345);
        input.speed=FloatBits(0x7fc23456);input.ellipseRatio=FloatBits(0xff800000);
    }
    SecondaryMotionView retained=input;
    vm->generatedVertices=&retained;
    const SecondaryMotionView *source=&input;
    if(alias==1)source=reinterpret_cast<const SecondaryMotionView *>(&vm->offset);
    if(alias==2)source=reinterpret_cast<const SecondaryMotionView *>(&vm->generatedVertices);
    memcpy(before,storage,sizeof(storage));
    typedef int (__fastcall *Initializer)(SceneAnimationVmView *,const SecondaryMotionView *);
    Initializer initialize=InitializeSecondaryMotionEffect;
    assert(initialize(vm,source)==0);
    assert(vm->generatedVertices && vm->generatedVertices!=&retained);
    SecondaryMotionView expected;
    memcpy(&expected,source,sizeof(expected));
    assert(!memcmp(vm->generatedVertices,&expected,sizeof(expected)));
    SceneAnimationVmView *expectedVm=reinterpret_cast<SceneAnimationVmView *>(before);
    expectedVm->generatedVertices=vm->generatedVertices;expectedVm->offset=expected.position;
    assert(!memcmp(storage,before,sizeof(storage)));
    assert(!memcmp(&retained,&input,sizeof(input)));
    free(vm->generatedVertices);
}
}
int main()
{
    Example(0,false);Example(0,true);Example(1,false);Example(2,false);
    return 0;
}
