#include "SecondaryShotFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "StageSceneObjects.hpp"
#include "AngleMath.hpp"
#include "SoundEffectEnqueue.hpp"

namespace
{
// The native factory expands both registry walks rather than calling the
// standalone ID lookup. Sample the renderer only for a nonzero ID.
__forceinline SceneAnimationVmView *FindCreatedShotVm(unsigned int id)
{
    if (id)
    {
        SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
        for (SceneVmNodeView *node = registry->first; node; node = node->next)
            if (node->vm->id == id) return node->vm;
        for (SceneVmNodeView *node = registry->second; node; node = node->next)
            if (node->vm->id == id) return node->vm;
    }
    return 0;
}
}

int __stdcall CreateSecondaryShot(SecondaryActorReferencesView *owner,
    const CameraVector *position,SecondaryShotDescriptor *descriptor,int argument)
{
    SecondaryShotOwnerView *self=reinterpret_cast<SecondaryShotOwnerView *>(owner);
    if(descriptor->type==2 && SecondaryShotBeamActive(owner,descriptor->emitter)) return 0;
    SecondaryShotView *shot=self->records;
    int index = 0;
    do
    {
        if (!shot->state) break;
        ++shot;
    } while (++index < 256);
    if (index == 256) return 0;

    shot->state=1;
    shot->descriptor=descriptor;
    reinterpret_cast<SceneVmTimer *>(&shot->time)->SetFrame(-1);
    shot->damage=descriptor->damage;
    shot->width=descriptor->width;
    shot->height=descriptor->height;
    if(!descriptor->emitter) shot->motion.position=*position;
    else
    {
        SecondaryShotEmitterView &emitter=SecondaryShotEmitter(owner,descriptor->emitter);
        CameraVector converted = {static_cast<float>(static_cast<double>(emitter.x)*(1.0/128.0)),
            static_cast<float>(static_cast<double>(emitter.y)*(1.0/128.0)), 0.0f};
        shot->motion.position = converted;
    }
    if(descriptor->type==2) SecondaryShotBeamActive(owner,descriptor->emitter)=1;
    shot->motion.speed=descriptor->speed;
    if(descriptor->angle>=1000.0 && descriptor->emitter)
    {
        float unit=static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState))*(1.0/2147483648.0)-1.0);
        float angle=static_cast<float>(SecondaryShotEmitter(owner,descriptor->emitter).angle+unit*3.1415927410125732/12.0);
        shot->motion.angle=NormalizeAngle(NormalizeAngle(angle));
        unit=static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState))*(1.0/2147483648.0)-1.0);
        shot->motion.speed=static_cast<float>(unit+unit+descriptor->speed);
    }
    else
    {
        if (descriptor->angle >= 995.0 && descriptor->emitter)
            shot->motion.angle = NormalizeAngle(NormalizeAngle(SecondaryShotEmitter(owner,descriptor->emitter).angle));
        else
            shot->motion.angle = NormalizeAngle(NormalizeAngle(descriptor->angle));
    }
    // This is the actual inlined motion protocol. Retained radial/flag state
    // is not replaced with newly constructed motion or zeroed velocity.
    if(!(shot->motion.flags&1))
    {
        reinterpret_cast<SecondaryMotionPair *>(&shot->motion.velocity)->SetPolar(
            shot->motion.angle,shot->motion.speed);
        shot->motion.velocity.z=0;
    }
    else
    {
        shot->motion.radius=shot->motion.radialVelocity+shot->motion.radius;
        shot->motion.angle=NormalizeAngle(NormalizeAngle(shot->motion.speed+shot->motion.angle));
    }
    SceneAnimationFileView *file=self->file;
    shot->motion.position.x=static_cast<float>(static_cast<double>(descriptor->offsetX)-
        shot->motion.velocity.x+shot->motion.position.x);
    shot->motion.position.y=static_cast<float>(static_cast<double>(descriptor->offsetY)-
        shot->motion.velocity.y+shot->motion.position.y);
    AnimationVmId created = CreateSceneAnimationVmId(file,descriptor->script+5,23,NULL,0);
    shot->animationId = created.value;
    SceneAnimationVmView *vm = FindCreatedShotVm(created.value);
    if(!vm) shot->animationId=0;
    if(vm->flags.value&0x20000000u)
    {
        vm->rotation.z=descriptor->angle;
        vm->flags.value|=4;
    }
    if(descriptor->type==2)
    {
        AnimationVmId auxiliary = CreateSceneAnimationVmId(self->file,8,23,NULL,0);
        shot->auxiliaryAnimationId = auxiliary.value;
    }
    else shot->auxiliaryAnimationId=0;
    SecondaryShotCreateCallback create=descriptor->create;
    if(create) create(owner,shot,argument);
    if(descriptor->sound>=0) QueuePositionedSound(descriptor->sound,shot->motion.position.x);
    vm->offset.x=static_cast<float>(shot->motion.position.x+32.0+192.0);
    vm->offset.y=static_cast<float>(shot->motion.position.y+16.0);
    vm->offset.z=shot->motion.position.z;
    return 0;
}
