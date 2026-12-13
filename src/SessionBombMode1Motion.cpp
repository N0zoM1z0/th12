#include "SessionBombMode1Records.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryActorNearest.hpp"
#include "SecondaryActorTrackingFlags.hpp"
#include "SecondaryActorPositionAngle.hpp"
#include "SecondaryActorPairLength.hpp"
#include "SecondaryInstructionPresentation.hpp"
#include "AngleDifferenceCopies.hpp"
#include "AngleMath.hpp"
#include "AnimationVmBindings.hpp"
#include "SceneAnimationVm.hpp"
#include "StageTween.hpp"
#include <math.h>

int __fastcall IsPositionOutsideCenteredRectangle(const CameraVector *,float,float,float,float);

int __stdcall UpdateSessionBombMode1Record(SessionBombMode1Record *record)
{
    SecondaryMotionView &motion=record->motion;
    StageTimerView *time=&record->time;
    if(time->current!=time->previous)
    {
        if(time->current<90)
        {
            motion.velocity=reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position;
            motion.radius=static_cast<float>(motion.radius+1.0);
            motion.angle=NormalizeAngle(static_cast<float>(motion.angle+static_cast<double>(0.10471975803375244f)));
        }
        else
        {
            int launch=(record->index+9)*10;
            if(time->current<launch)
            {
                motion.velocity=reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position;
                motion.angle=NormalizeAngle(static_cast<float>(motion.angle+static_cast<double>(0.10471975803375244f)));
            }
            else if(time->current==launch)
            {
                motion.flags&=~3u;
                float angle=static_cast<float>(atan2(static_cast<double>(record->displacement.y),
                    static_cast<double>(record->displacement.x)));
                motion.angle=NormalizeAngle(NormalizeAngle(angle));
                motion.speed=SecondaryActorPairLength(reinterpret_cast<const SecondaryMotionPair *>(&record->displacement));
            }
            else
            {
                if(g_SecondaryMaster)
                    record->target=FindNearestSecondaryActor(&motion.position,512.0f);
                SecondaryActorConstructionView *target=record->target;
                if(target)
                {
                    if(!SecondaryActorHasTrackingExclusionFlags(target))
                    {
                        float angle=motion.angle;
                        float delta=SecondaryDamageAngleDifference(
                            SecondaryActorPositionAngle(&motion.position,&target->state.world.position),angle);
                        float speed=motion.speed;
                        float absolute=static_cast<float>(fabs(delta));
                        if(!(absolute>=static_cast<double>(0.7853981852531433f)))
                        {
                            if(absolute<0.2617993950843811f)
                            {
                                speed=static_cast<float>(speed+static_cast<double>(0.20000000298023224f));
                                if(speed>8.0f) speed=8.0f;
                            }
                        }
                        else
                        {
                            speed=static_cast<float>(speed-static_cast<double>(0.699999988079071f));
                            if(speed<1.0f) speed=1.0f;
                        }
                        float turn=static_cast<float>(delta*static_cast<double>(0.10000000149011612f));
                        SetActorInstructionMotionAngle(&motion,NormalizeAngle(static_cast<float>(turn+motion.angle)));
                        motion.speed=speed;
                    }
                }
                else if(IsPositionOutsideCenteredRectangle(&motion.position,0.0f,224.0f,320.0f,384.0f))
                    motion.speed=static_cast<float>(motion.speed*static_cast<double>(0.8999999761581421f));
            }
        }
    }
    CameraVector previous=motion.position;
    AdvanceSecondaryMotion(&motion);
    ComposeSecondaryMotion(&motion);
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch,AnimationVmId(record->animationId)));
    if(vm)
    {
        vm->offset.x=static_cast<float>(motion.position.x+32.0+192.0);
        vm->offset.y=static_cast<float>(motion.position.y+16.0);
        vm->offset.z=motion.position.z;
    }
    CameraVector displacement={motion.position.x-previous.x,motion.position.y-previous.y,motion.position.z-previous.z};
    record->displacement=displacement;
    return AdvanceStageTimer(time);
}
