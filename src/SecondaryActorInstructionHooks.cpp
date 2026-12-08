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
#include <stddef.h>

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
// This cursor is anchored at position.y; the preceding float is position.x.
struct SecondaryActorRecordMotionCursorView
{
    float positionY, positionZ;
    CameraVector velocity;
    float speed, angle, width, height;
    SceneVmTimer firstTime, secondTime;
    int value50c;
    unsigned char unknown510[0x10];
    int protection, cleanupScript;
    unsigned int controlFlags, initialControlFlags;
    short unknown530;
    unsigned short state;
    __forceinline CameraVector &Position()
    {
        return *reinterpret_cast<CameraVector *>(
            reinterpret_cast<unsigned char *>(this) - sizeof(float));
    }
};
typedef char SecondaryActorRecordMotionCursorLayout[(
    offsetof(SecondaryActorRecordMotionCursorView, velocity) == 8 &&
    offsetof(SecondaryActorRecordMotionCursorView, angle) == 0x18 &&
    offsetof(SecondaryActorRecordMotionCursorView, state) == 0x72 &&
    sizeof(SecondaryActorRecordMotionCursorView) == 0x74) ? 1 : -1];
__forceinline SceneAnimationVmView *Find(unsigned int id)
{ return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,AnimationVmId(id))); }
}

int SecondaryActorConstructionState::PullNearbyRecords()
{
    const CameraVector &origin=world.position;
    int remaining=2000;
    unsigned char *recordFlags=reinterpret_cast<unsigned char *>(Records()->records);
    SecondaryActorRecordMotionCursorView *motion =
        reinterpret_cast<SecondaryActorRecordMotionCursorView *>(
            recordFlags + offsetof(SessionActorRecordEmissionFields, position) + sizeof(float));
    for(;remaining;--remaining,
        recordFlags+=sizeof(SessionActorFileRecordView),
        motion=reinterpret_cast<SecondaryActorRecordMotionCursorView *>(
            reinterpret_cast<unsigned char *>(motion)+sizeof(SessionActorFileRecordView)))
    {
        if(!(*recordFlags&1) || motion->state!=1) continue;
        CameraVector &position=motion->Position();
        double dy=static_cast<double>(position.y)-origin.y;
        double dx=static_cast<double>(position.x)-origin.x;
        float squared=static_cast<float>(dx*dx+dy*dy);
        float distance=sqrt(squared);
        if(distance<128.0f)
        {
            ActorInstructionPair direction={origin.x-position.x,origin.y-position.y};
            D3DXVec2Normalize(&direction,&direction);
            float strength=static_cast<float>((128.0-distance)/4800.0);
            motion->velocity.x=motion->velocity.x+strength*direction.x;
            motion->velocity.y=motion->velocity.y+direction.y*strength;
            motion->angle=atan2(motion->velocity.y,motion->velocity.x);
        }
    }
    return 0;
}

int SecondaryActorConstructionState::PublishHookScore()
{
    AsciiSceneView *ascii=g_AsciiScene;
    At<int>(ascii,0x18f98)=5;
    if(Parameter(this,0)==1)
    {
        SecondaryMasterView *master=g_SecondaryMaster;
        SecondaryActorConstructionView *parent=reinterpret_cast<SecondaryActorConstructionView *>(master->slot01c);
        Parameter(this,1)=Parameter(&parent->state,3);
        Parameter(&parent->state,3)=Add(Parameter(&parent->state,3),1);
        parent=reinterpret_cast<SecondaryActorConstructionView *>(master->slot01c);
        if(Parameter(&parent->state,3)>=15) Parameter(&parent->state,3)=0;
        reinterpret_cast<SessionScoreView *>(&g_SessionSettings)->AddRawScore(g_SecondaryHookScoreValues[Parameter(this,1)]);
    }
    CameraVector position={static_cast<float>(world.position.x+32.0+192.0),
        static_cast<float>(world.position.y+16.0),world.position.z};
    ascii->selectedIndex=0xd0ffffff;
    ascii->mode=0;ascii->alignment=0;
    ascii->scaleX=2.0f;At<int>(ascii,0x18f9c)=1;ascii->scaleY=2.0f;
    ascii->QueueTextFormat(&position,g_SecondaryHookScoreFormat,g_SecondaryHookScoreValues[Parameter(this,1)]);
    ascii=g_AsciiScene;
    ascii->scaleX=ascii->scaleY=1.0f;
    ascii->mode=ascii->alignment=1;
    At<int>(ascii,0x18f98)=0;At<int>(ascii,0x18f9c)=0;
    ascii->selectedIndex=-1;
    return 0;
}

int SecondaryActorConstructionState::TrackRecordScale()
{
    SessionActorFileRecordView *record=Records()->records;
    for(int i=0;i<2000;++i,++record)
    {
        SessionActorRecordEmissionFields &self=EmissionFields(record);
        if(!(self.flags&1) || self.state!=1 || Parameter(this,2)!=self.value50c) continue;
        const CameraVector &position=self.position;
        double dy=static_cast<double>(world.position.y)-position.y;
        double dx=static_cast<double>(world.position.x)-position.x;
        float squared=static_cast<float>(dx*dx+dy*dy);
        float distance=sqrt(squared);
        SceneAnimationVmView *vm=Find(animationIds[0]);
        if(!vm) animationIds[0]=0;
        vm->flags.value|=8;
        At<float>(vm,0x58)=distance;
        return 0;
    }
    return frame.current>=20;
}
