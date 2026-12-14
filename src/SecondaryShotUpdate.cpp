#include "SecondaryShotUpdate.hpp"
#include "SecondaryShotFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationGeometryMode.hpp"
#include "StageTween.hpp"
#include "AngleMath.hpp"

namespace
{
__forceinline SceneAnimationVmView *FindShotAnimation(RenderBatchView *renderer,
    unsigned int id)
{
    if (id)
    {
        SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(renderer);
        for (SceneVmNodeView *node = registry->first; node; node = node->next)
            if (node->vm->id == id) return node->vm;
        for (SceneVmNodeView *node = registry->second; node; node = node->next)
            if (node->vm->id == id) return node->vm;
    }
    return 0;
}

__forceinline void MarkAuxiliaryForRelease(RenderBatchView *renderer, unsigned int id)
{
    AnimationBindingVmView *vm = reinterpret_cast<AnimationBindingVmView *>(
        FindAnimationVmById(renderer, AnimationVmId(id)));
    if (vm)
    {
        vm->flags |= 0x10000000u;
        if (!vm->marker018)
            for (AnimationBindingNodeView *node = vm->related; node; node = node->next)
                node->vm->flags |= 0x10000000u;
    }
}

// The target tests the four rendered corners individually. Edge coordinates
// are outside; an unordered comparison does not reject an individual bound.
__forceinline bool CornerInPlayfield(const CameraVector &corner)
{
    // Each ordered edge rejection leaves unordered coordinates eligible.
    if (corner.x <= 32.0f || corner.x >= 416.0) return false;
    if (corner.y <= 16.0f || corner.y >= 464.0) return false;
    return true;
}

__forceinline void UpdateShotAnimationPosition(SceneAnimationVmView *vm,
    const CameraVector &position)
{
    vm->offset.x = static_cast<float>(position.x + 32.0 + 192.0);
    vm->offset.y = static_cast<float>(position.y + 16.0);
    vm->offset.z = position.z;
}
}

int __stdcall UpdateSecondaryShots(SecondaryActorReferencesView *owner)
{
    SecondaryShotView *shot = reinterpret_cast<SecondaryShotOwnerView *>(owner)->records;
    // The native traversal advances the fixed record bank and decrements
    // its count at the common tail, including every skipped record.
    int remaining = 256;
    do
    {
        if (!shot->state) continue;
        shot->hit = 0;
        SecondaryShotUpdateCallback update = shot->descriptor->update;
        if (update) update(owner, shot);

        SecondaryMotionView &motion = shot->motion;
        if (!(motion.flags & 1))
        {
            reinterpret_cast<SecondaryMotionPair *>(&motion.velocity)->SetPolar(
                motion.angle, motion.speed);
            motion.velocity.z = 0.0f;
        }
        else
        {
            motion.radius = motion.radialVelocity + motion.radius;
            motion.angle = NormalizeAngle(NormalizeAngle(motion.speed + motion.angle));
        }
        ComposeSecondaryMotion(&motion);

        RenderBatchView *renderer = g_RenderBatch;
        SceneAnimationVmView *vm = FindShotAnimation(renderer, shot->animationId);
        if (!vm)
        {
            shot->state = 0;
            MarkAuxiliaryForRelease(renderer, shot->auxiliaryAnimationId);
            shot->animationId = 0;
            shot->auxiliaryAnimationId = 0;
            continue;
        }

        if (shot->descriptor->type != 2)
        {
            CameraVector corners[4];
            BuildAnimationQuadForMode(reinterpret_cast<AnimationVmView *>(vm), corners);
            if (shot->time.current >= 10 &&
                !CornerInPlayfield(corners[0]) && !CornerInPlayfield(corners[1]) &&
                !CornerInPlayfield(corners[2]) && !CornerInPlayfield(corners[3]) &&
                !(shot->descriptor->type == 3 && !(motion.position.x <= -224.0) &&
                    !(motion.position.x >= 224.0) && !(motion.position.y < -64.0f)))
            {
                ReleaseSecondaryAnimation(AnimationVmId(shot->animationId));
                shot->animationId = 0;
                shot->state = 0;
                continue;
            }
            renderer = g_RenderBatch;
        }

        UpdateShotAnimationPosition(vm, motion.position);
        if (shot->auxiliaryAnimationId)
        {
            SceneAnimationVmView *auxiliary = reinterpret_cast<SceneAnimationVmView *>(
                FindAnimationVmById(renderer, AnimationVmId(shot->auxiliaryAnimationId)));
            if (!auxiliary) shot->auxiliaryAnimationId = 0;
            else UpdateShotAnimationPosition(auxiliary, motion.position);
        }
        if (vm->flags.value & 0x20000000u)
        {
            vm->rotation.z = motion.angle;
            vm->flags.value |= 4u;
        }
        AdvanceStageTimer(&shot->time);
    } while (++shot, --remaining);
    return 0;
}
