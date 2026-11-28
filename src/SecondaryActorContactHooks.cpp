#include "SecondaryActorInstructionHooks.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryGraze.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionScore.hpp"
#include "AsciiTextQueue.hpp"
#include "LaserLineInitialization.hpp"
#include "AnimationVmBindings.hpp"
#include "AngleMath.hpp"
#include "Random.hpp"
#include <math.h>

namespace
{
template<class T> __forceinline T &At(void *value,int offset)
{ return *reinterpret_cast<T *>(static_cast<unsigned char *>(value)+offset); }
__forceinline int Add(int a,int b)
{ return static_cast<int>(static_cast<unsigned int>(a)+b); }
__forceinline int &Parameter(SecondaryActorConstructionState *self,int index)
{ return At<int>(self,0x23c+index*4); }
__forceinline SessionActorFilesStorageView *Records()
{ return reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles); }
__forceinline SceneAnimationVmView *Find(unsigned int id)
{ return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,AnimationVmId(id))); }
}

int SecondaryActorConstructionState::ComputeRingDamage()
{
    CameraVector size;
    size.x=16.0f;size.y=16.0f;
    SceneAnimationVmView *vm=Find(animationIds[0]);
    if(!vm) animationIds[0]=0;
    vm->flags.value|=4;
    At<float>(vm,0x24)=static_cast<float>((counter.value*5.890486240386963)/counter.unknown004+0.39269909262657166);
    float angle=NormalizeAngle(static_cast<float>(At<float>(vm,0x2c)-At<float>(vm,0x24)*0.5+At<float>(vm,0x24)*0.015625));
    int damage=0;
    for(int i=31;i;--i)
    {
        CameraVector point;
        reinterpret_cast<ActorInstructionPair *>(&point)->SetPolar(angle,At<float>(vm,0x44));
        point.x=world.position.x+point.x;
        point.y=point.y+world.position.y;
        point.z=world.position.z+point.z;
        damage=Add(damage,ComputeSecondaryDamage(&point,&size));
        float step=static_cast<float>(At<float>(vm,0x24)*0.03125);
        angle=NormalizeAngle(step+angle);
    }
    if(damage>=30)
    {
        int numerator=static_cast<int>(static_cast<unsigned int>(damage)*3u-90u);
        damage=Add(numerator/5,30);
        if(damage>=70)
        {
            damage=Add(Add(damage,-50)/5,50);
            if(damage>=80) damage=80;
        }
    }
    return damage;
}

int SecondaryActorConstructionState::CheckHookContact()
{
    SceneAnimationVmView *vm=Find(animationIds[0]);
    if(!vm) animationIds[0]=0;
    CameraVector point;
    reinterpret_cast<ActorInstructionPair *>(&point)->SetPolar(At<float>(vm,0x2c),24.0f);
    point.x=world.position.x+point.x;
    point.y=world.position.y+point.y;
    point.z=world.position.z+point.z;
    int classification=ClassifySecondaryContact(&point,40.0f);
    if((flags&0x200) && classification==2 && frame.current%3==0)
        RegisterSecondaryGraze(&reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position);
    classification=ClassifyRotatedSecondaryContact(&world.position,At<float>(vm,0x2c),
        At<float>(this,0x24c),At<float>(this,0x250));
    if((flags&0x200) && classification==2 && frame.current%3==0)
        RegisterSecondaryGraze(&reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position);
    return 0;
}
