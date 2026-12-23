#include "SecondaryActorStateUpdate.hpp"
#include "SecondaryActorPosition.hpp"
#include "SecondaryActorTween.hpp"
#include "SecondaryActorServices.hpp"
#include "SecondaryActorThresholds.hpp"
#include "SecondaryActorEnding.hpp"
#include "SecondaryMotion.hpp"
#include "SecondaryScriptCalls.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryGraze.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionHostLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "StageSceneObjects.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AngleMath.hpp"
#include "MainRuntime.hpp"
#include <math.h>

namespace
{
struct StateDistortionView
{
    unsigned char unknown000[0x78];
    int frame;
    unsigned int flags;
};
struct StateRuntimeOffsetView
{
    unsigned char unknown000[0x2f4];
    CameraVector offset;
};
struct StateMasterAnimationView
{
    unsigned char unknown000[0x48];
    SceneAnimationFileView *file;
};
typedef char StateGlobalLayouts[(
    offsetof(StateDistortionView,frame)==0x78 &&
    offsetof(StateDistortionView,flags)==0x7c &&
    offsetof(StateRuntimeOffsetView,offset)==0x2f4 &&
    offsetof(StateMasterAnimationView,file)==0x48 &&
    offsetof(SessionHostStorageView,finalVm)+offsetof(SceneAnimationVmView,flags)==0x6c08)?1:-1];

__forceinline StateDistortionView *Distortion()
{ return reinterpret_cast<StateDistortionView *>(g_StageDistortionGate); }
__forceinline SessionVmOwner43c4View *Selection()
{ return static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4); }
__forceinline SecondaryContactOwnerView *Contact()
{ return reinterpret_cast<SecondaryContactOwnerView *>(g_SecondaryActorReferences); }
__forceinline SceneAnimationVmView *Find(unsigned int id)
{ return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,AnimationVmId(id))); }
__forceinline int UpdateActorScripts(SecondaryActorConstructionState *self)
{
    const float delta=*self->frame.scale;
    SecondaryActorConstructionView *actor=self->owner;
    return UpdateSecondaryScripts(actor,delta);
}
__forceinline void SelectScript(SecondaryActorConstructionState *self,const char *name)
{
    SetStageTimer(&self->frame,0);
    ReleaseSecondaryAuxiliaryThreads(self->owner);
    ResetSecondaryMainThread(self->owner);
    SecondaryActorConstructionView *actor=self->owner;
    actor->current->instruction=FindSecondarySubroutine(actor->program,name);
    actor->current->time=0.0f;
}
}

__forceinline int HorizontalDirection(const CameraVector &velocity)
{
    if(velocity.x<static_cast<double>(-0.03f)) return -1;
    if(velocity.x>static_cast<double>(0.03f)) return 1;
    return 0;
}

__forceinline unsigned char *Channels(RenderVertex *vertex)
{ return reinterpret_cast<unsigned char *>(&vertex->color); }

// Call sites test this accessor repeatedly instead of threading one local.
__forceinline int DistortionActive() { return Distortion()->flags&1; }

// The warning thresholds depend on the distortion state.
__forceinline bool BelowWarningLife(const SecondaryActorConstructionState *self,int distorted,int normal)
{
    return !(DistortionActive() && (Distortion()->flags&8)) &&
        ((DistortionActive() && self->owner->state.counter.unknown008<distorted) ||
         (!DistortionActive() && self->owner->state.counter.unknown008<normal));
}

int __stdcall UpdateSecondaryActorState(SecondaryActorStateView *state)
{
    SecondaryActorConstructionState *self=reinterpret_cast<SecondaryActorConstructionState *>(state);
    if(self->flags&0x20000) return 0;
    self->flags|=0x20000;
    const SecondaryConstructionMotion &worldMotion=self->world;
    self->snapshot.position=worldMotion.position;
    self->snapshot.velocity=worldMotion.velocity;
    self->snapshot.speed=worldMotion.speed;
    self->snapshot.angle=worldMotion.angle;
    self->snapshot.radius=worldMotion.radius;
    self->snapshot.radialVelocity=worldMotion.radialVelocity;
    self->snapshot.tilt=worldMotion.tilt;
    self->snapshot.ellipseRatio=worldMotion.ellipseRatio;
    self->snapshot.flags=worldMotion.flags;

    if(self->pairTweens[0].duration)
    {
        AnimationFloatPair value=StepSecondaryActorPairTween(reinterpret_cast<AnimationFloatPairTween *>(&self->pairTweens[0]));
        if(!(self->local.flags&3)) self->local.angle=NormalizeAngle(NormalizeAngle(value.x));
        self->local.speed=value.y;
    }
    if(self->pairTweens[2].duration)
    {
        AnimationFloatPair value=StepSecondaryActorPairTween(reinterpret_cast<AnimationFloatPairTween *>(&self->pairTweens[2]));
        self->local.radius=value.x; self->local.radialVelocity=value.y;
    }
    if(self->pairTweens[1].duration)
    {
        AnimationFloatPair value=StepSecondaryActorPairTween(reinterpret_cast<AnimationFloatPairTween *>(&self->pairTweens[1]));
        if(!(self->offset.flags&1)) self->offset.angle=NormalizeAngle(NormalizeAngle(value.x));
        self->offset.speed=value.y;
    }
    if(self->pairTweens[3].duration)
    {
        AnimationFloatPair value=StepSecondaryActorPairTween(reinterpret_cast<AnimationFloatPairTween *>(&self->pairTweens[3]));
        self->offset.radius=value.x; self->offset.radialVelocity=value.y;
    }
    // Capture the motion position address before stepping, not its coordinates.
    if(self->localTween.duration)
    {
        const CameraVector &position=self->local.position;
        CameraVector value=StepStageVectorTween(reinterpret_cast<StageVectorTween *>(&self->localTween));
        CameraVector velocity={value.x-position.x,value.y-position.y,value.z-position.z};
        self->local.velocity=velocity;
    }
    else AdvanceSecondaryMotion(reinterpret_cast<SecondaryMotionView *>(&self->local));
    if(self->offsetTween.duration)
    {
        const CameraVector &position=self->offset.position;
        CameraVector value=StepStageVectorTween(reinterpret_cast<StageVectorTween *>(&self->offsetTween));
        CameraVector velocity={value.x-position.x,value.y-position.y,value.z-position.z};
        self->offset.velocity=velocity;
    }
    else AdvanceSecondaryMotion(reinterpret_cast<SecondaryMotionView *>(&self->offset));
    ComposeSecondaryMotion(reinterpret_cast<SecondaryMotionView *>(&self->local));
    if(self->flags&0x2000000)
    {
        CameraVector &offset=reinterpret_cast<StateRuntimeOffsetView *>(&g_MainRuntime)->offset;
        self->offset.position.x+=offset.x;
        self->offset.position.y+=offset.y;
        self->offset.position.z+=offset.z;
    }
    ComposeSecondaryMotion(reinterpret_cast<SecondaryMotionView *>(&self->offset));
    UpdateSecondaryActorPosition(self);
    SceneAnimationVmView *vm=Find(self->animationIds[0]);
    if(!vm) self->animationIds[0]=0;
    else
    {
        float height=vm->height*vm->scaleY;
        self->hitWidth=static_cast<float>(fabs(height));
        float width=vm->width*vm->scaleX;
        self->hitHeight=static_cast<float>(fabs(width));
    }
    double halfWidth=self->hitWidth*0.5;
    if(worldMotion.position.x+halfWidth < -192.0 || worldMotion.position.x-halfWidth > 192.0)
    {
        if((self->flags&0x8000) && !(self->flags&4)) return -1;
    }
    else
    {
        double halfHeight=self->hitHeight*0.5;
        if(worldMotion.position.y+halfHeight < 0.0 || worldMotion.position.y-halfHeight > 448.0)
        {
            if((self->flags&0x8000) && !(self->flags&8)) return -1;
        }
        else self->flags|=0x8000;
    }
    if(self->flags&0x8000000)
    {
        if(Selection()->selectionGate)
        {
            if(!(self->flags&0x10000000))
            {
                self->scriptBase=self->script16bc;
                RebindSecondaryAnimation(&self->animationIds[0],self->script16bc);
                self->flags|=0x10000001;
            }
        }
        else if(self->flags&0x10000000)
        {
            self->scriptBase=self->script16c0;
            RebindSecondaryAnimation(&self->animationIds[0],self->script16c0);
            self->flags&=~0x10000001u;
        }
    }
    if(UpdateActorScripts(self)) return -1;
    if(self->hook1768 && (self->*self->hook1768)()) return -1;
    if((self->flags&0x400000) && !(self->flags&0x20))
    {
        if((Distortion()->flags&1) && Distortion()->frame>=103 && Distortion()->frame<=112 &&
            Selection()->selectionGate && !(Contact()->flags&4))
        {
            unsigned int *animation = &self->animationIds[15];
            if(!ValidateSecondaryAnimationId(animation))
            {
                SceneAnimationFileView *file = reinterpret_cast<StateMasterAnimationView *>(g_SecondaryMaster)->file;
                const AnimationVmId id = file->CreateVmId(50, NULL, 10, 0);
                *animation = id.value;
            }
            PositionSecondaryAnimationById(animation,&worldMotion.position);
            self->extentX=self->extentY=192.0f;
        }
        else if(ValidateSecondaryAnimationId(&self->animationIds[15]))
        {
            SignalSecondaryAnimationEvent(AnimationVmId(self->animationIds[15]),1);
            self->extentX=self->extentY=48.0f;
            self->animationIds[15]=0;
        }
    }
    self->flags&=~0x100000u;
    if(!(self->flags&0x21))
    {
        int damage=self->hook176c ? (self->*self->hook176c)() :
            ComputeSecondaryDamage(&worldMotion.position,reinterpret_cast<CameraVector *>(&self->extentX));
        if(Contact()->state==2 || Contact()->state==0) damage/=5;
        if(static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->animations) damage=0;
        const int distortionActive=DistortionActive();
        if(distortionActive && Distortion()->frame>=93 && Distortion()->frame<=99 &&
            (Selection()->selectionGate || SecondaryActorReferenceStatus()) && !(Contact()->flags&4)) damage/=5;
        if(!(distortionActive && Distortion()->frame>=103 && Distortion()->frame<=112 &&
            Selection()->selectionGate && (self->flags&0x400000) && !(Contact()->flags&4)) && damage)
        {
            if(SecondaryActorDistortionStatus()) damage/=30;
            if(!(self->flags&0x10) && self->timer1690.current<=0) self->counter.Subtract(damage);
            const char *name=SelectSecondaryActorThresholdScript(self->owner);
            if(name)
            {
                SelectScript(self,name);
                if(UpdateActorScripts(self)) return -1;
            }
            if(((self->counter.value<=0) & (~(self->flags>>7)&1)) &&
                EndSecondaryActor(self->owner)) return 1;
            self->flags|=0x100000;
        }
    }
    if((self->counter.flags&2) && EndSecondaryActor(self->owner)) return 1;
    const char *name=SelectSecondaryActorThresholdScript(self->owner);
    if(name) SelectScript(self,name);
    if(!(self->flags&0x22) && self->timer16a4.current<=0 && !(self->flags&0x2000000))
    {
        if(self->hook1770) (self->*self->hook1770)();
        else
        {
            float radius=static_cast<float>(self->extentZ*0.5);
            int contact=ClassifySecondaryContact(&worldMotion.position,radius);
            if((self->flags&0x200) && contact==2 && self->frame.current%3==0)
                RegisterSecondaryGraze(&Contact()->position);
        }
    }
    if(self->flags&0x80000)
    {
        int direction=HorizontalDirection(self->world.velocity);
        if(self->direction!=direction)
        {
            int scriptOffset=0;
            switch(self->direction)
            {
            case -1: scriptOffset=direction ? 2 : 3; break;
            case 0: scriptOffset=(direction!=-1)+1; break;
            case 1: scriptOffset=direction ? 1 : 4; break;
            }
            SceneAnimationFileView *file=static_cast<SceneAnimationFileView *>(
                reinterpret_cast<SceneAnimationVmView *>(ClearMissingAnimationId(&self->animationIds[0]))->file);
            CameraVector position=reinterpret_cast<SceneAnimationVmView *>(ClearMissingAnimationId(&self->animationIds[0]))->position;
            self->direction=direction;
            ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[0]));
            self->animationIds[0]=0;
            int script=self->scriptBase+scriptOffset;
            if(g_MainRuntime.flags&0x8000)
            {
                EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
                ++g_MainRuntime.criticalDepth[9];
            }
            ++file->unknown130;
            SceneAnimationVmView *created=AllocateSceneAnimationVm();
            created->flags2|=1;
            created->offset=position;
            created->layer=8;
            file->BindScriptAtPosition(created,script,&position);
            unsigned int id=PublishSceneVmPrimaryBack(created).value;
            if(g_MainRuntime.flags&0x8000)
            {
                LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
                --g_MainRuntime.criticalDepth[9];
            }
            self->animationIds[0]=id;
        }
    }
    if(!(self->flags&0x2000000))
    {
        SecondaryStateAnimationOffsets *offsets=reinterpret_cast<SecondaryStateAnimationOffsets *>(self->unknown120);
        for(int i=0;i<14;++i)
        {
            vm=Find(self->animationIds[i]);
            if(!vm) self->animationIds[i]=0;
            else
            {
                CameraVector position={offsets->positions[i].x+worldMotion.position.x,
                    worldMotion.position.y+offsets->positions[i].y,worldMotion.position.z+offsets->positions[i].z};
                int parent=static_cast<int>(self->values1e0[i]);
                if(parent>=0)
                {
                    SceneAnimationVmView *parentVm=Find(self->animationIds[parent]);
                    if(!parentVm) self->animationIds[parent]=0;
                    position.x=position.x+parentVm->position.x;
                    position.y=parentVm->position.y+position.y;
                    position.z=parentVm->position.z+position.z;
                }
                vm->offset.x=static_cast<float>(position.x+32.0+192.0);
                vm->offset.y=static_cast<float>(position.y+16.0);
                vm->offset.z=position.z;
                if(vm->flags.value&0x20000000)
                { vm->rotation.z=worldMotion.angle; vm->flags.value|=4; }
            }
        }
    }
    else
        for(int i=0;i<14;++i)
        {
            vm=Find(self->animationIds[i]);
            if(vm) vm->offset=worldMotion.position;
        }
    SecondaryReferenceStateView *references=reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    if(!(self->flags&0x21) && !(self->flags&0x6000000) &&
        (!references->tracked ||
        fabs(static_cast<float>(references->tracked->state.world.position.x-references->position.x)) <
        fabs(static_cast<float>(worldMotion.position.x-references->position.x))))
    {
        TrackSecondaryActor(self->owner);
        references->trackingLocked=1;
    }
    vm=Find(self->animationIds[0]);
    if(!vm) self->animationIds[0]=0;
    else if(!self->flashFrames)
    {
        if(self->flags&0x40000000)
        {
            if(self->frame.current%4==0)
            { vm->flags.value|=0x10000; vm->alternateColor=0xffff00ff; }
            else vm->flags.value&=~0x10000u;
        }
        if(self->flags&0x100000)
        {
            vm->flags.value|=0x10000;
            vm->alternateColor=0xff0000ff;
            self->flashFrames=4;
            if(self->unknown168c<0)
            {
                if((self->flags&0x20400000) && BelowWarningLife(self,200,900))
                    QueuePositionedSound(36,worldMotion.position.x);
                else QueuePositionedSound(35,worldMotion.position.x);
            }
            else QueuePositionedSound(self->unknown168c,worldMotion.position.x);
        }
        else if(self->frame.current%4) vm->flags.value&=~0x10000u;
        else if((self->flags&0x20400000) &&
            BelowWarningLife(self,100,500))
        { vm->flags.value|=0x10000; vm->alternateColor=0xff0000ff; }
    }
    else
    {
        vm->flags.value&=~0x10000u;
        if(self->flags&0x400000)
            static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->finalVm.flags.value&=~0x10000u;
        --self->flashFrames;
    }
    if(self->mesh)
    {
        float phaseX=self->meshPhaseX,phaseY=self->meshPhaseY;
        float radius=self->meshProgress;
        StageMeshView *mesh=reinterpret_cast<StageMeshView *>(self->mesh);
        CameraVector *position=mesh->positions;
        float amplitude=Distortion()->frame==111 ? 1.0f : 8.0f;
        if(self->meshProgress<self->meshLimit) self->meshProgress=static_cast<float>(self->meshProgress+2.0);
        unsigned char alpha=255;
        if(self->meshProgress<32.0f) alpha=0;
        else if(self->meshProgress<64.0f)
            alpha=static_cast<unsigned char>((self->meshProgress-32.0)*255.0*0.03125);
        const CameraVector &world=worldMotion.position;
        // Mesh reset uses the pre-call position; displacement uses the live one.
        CameraVector center=world;
        float diameter=static_cast<float>(radius*2.0+40.0);
        ResetStageMesh(mesh,static_cast<float>(center.x-radius-20.0),
            static_cast<float>(center.y-radius-20.0),diameter,diameter);
        center.x=static_cast<float>(world.x+32.0+192.0);
        center.y=static_cast<float>(world.y+16.0);
        center.z=world.z;
        RenderVertex *vertex=reinterpret_cast<StageMeshView *>(self->mesh)->vertices;
        for(int row=0;row<reinterpret_cast<StageMeshView *>(self->mesh)->rows;++row)
        {
            int column=0;
            // No per-row radius calculation until the row has a vertex.
            if(reinterpret_cast<StageMeshView *>(self->mesh)->columns<=0) continue;
            double radiusSquared=static_cast<double>(radius)*radius;
            do
            {
                CameraVector delta={position->x-center.x,position->y-center.y,position->z-center.z};
                CameraVector displacement=delta;
                float distanceSquared=delta.x*delta.x+delta.y*delta.y;
                float remaining=static_cast<float>(radiusSquared-distanceSquared);
                // Unordered values also take the transparent branch.
                if(remaining>=0.0f)
                {
                    float factor=static_cast<float>(remaining/radiusSquared);
                    vertex->color=self->meshColor;
                    Channels(vertex)[2]=static_cast<unsigned char>(255.0-factor*(255-Channels(vertex)[2]));
                    Channels(vertex)[1]=static_cast<unsigned char>(255.0-(255-Channels(vertex)[1])*factor);
                    Channels(vertex)[0]=static_cast<unsigned char>(255.0-(255-Channels(vertex)[0])*factor);
                    float amount;
                    if(Distortion()->frame==111)
                    { Channels(vertex)[3]=static_cast<unsigned char>(alpha*factor); amount=static_cast<float>(factor*4.0); }
                    else { Channels(vertex)[3]=255; amount=static_cast<float>(factor*32.0); }
                    D3DXVec3Normalize(&displacement,&displacement);
                    displacement.x=amount*displacement.x;
                    displacement.y=displacement.y*amount;
                    displacement.z=amount*displacement.z;
                    float wave=static_cast<float>(sin(static_cast<double>(phaseX)));
                    displacement.x=wave*factor*amplitude+displacement.x;
                    wave=static_cast<float>(sin(static_cast<double>(phaseY)));
                    displacement.y=wave*factor*amplitude+displacement.y;
                    vertex->x=displacement.x+vertex->x;
                    vertex->y=vertex->y+displacement.y;
                    vertex->z=0.0f; position->z=0.0f;
                }
                else Channels(vertex)[3]=0;
                phaseX=NormalizeAngle(static_cast<float>(phaseX+0.09817477315664291));
                phaseY=NormalizeAngle(static_cast<float>(phaseY-0.04908738657832146));
                ++position; ++column; ++vertex;
            } while(column<reinterpret_cast<StageMeshView *>(self->mesh)->columns);
        }
        self->meshPhaseX=NormalizeAngle(static_cast<float>(self->meshPhaseX+0.19634954631328583));
        self->meshPhaseY=NormalizeAngle(static_cast<float>(self->meshPhaseY+0.09817477315664291));
    }
    if(self->timer1690.current>0) AddStageTimerOffset(&self->timer1690,-1.0f);
    if(self->timer16a4.current>0) AddStageTimerOffset(&self->timer16a4,-1.0f);
    self->frame.previous=self->frame.current;
    if(*self->frame.scale>static_cast<double>(0.99f) && *self->frame.scale<1.01f)
    { ++self->frame.current; self->frame.fraction=static_cast<float>(self->frame.fraction+1.0); }
    else
    {
        float next=*self->frame.scale+self->frame.fraction;
        self->frame.fraction=next;
        self->frame.current=static_cast<int>(next);
    }
    return 0;
}
