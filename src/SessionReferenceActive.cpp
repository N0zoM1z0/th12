#include "SessionReferenceActive.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "SecondaryProgramExtension.hpp"

namespace
{
struct ReferenceMovementFields
{
    unsigned char unknown000[0x990];
    int axisSpeed0, axisSpeed1, diagonalSpeed0, diagonalSpeed1;
    CameraVector velocity, previousVelocity;
    int deltaX, deltaY;
    unsigned char unknown9c0[0xa14-0x9c0];
    int previousX, previousY, direction;
};
typedef char ReferenceMovementLayout[(
    offsetof(ReferenceMovementFields, velocity)==0x9a0 &&
    offsetof(ReferenceMovementFields, previousVelocity)==0x9ac &&
    offsetof(ReferenceMovementFields, deltaX)==0x9b8 &&
    offsetof(ReferenceMovementFields, previousX)==0xa14 &&
    offsetof(ReferenceMovementFields, direction)==0xa1c)?1:-1];

struct ReferenceFocusFields
{
    unsigned char unknown000[0x8258];
    unsigned int animationId;
    float movementScale;
};
typedef char ReferenceFocusLayout[(offsetof(ReferenceFocusFields, animationId)==0x8258 &&
    offsetof(ReferenceFocusFields, movementScale)==0x825c)?1:-1];

__forceinline SceneAnimationVmView *LookupEmitter(unsigned int id)
{
    if (!id) return 0;
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    for (SceneVmNodeView *node = registry->first; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    for (SceneVmNodeView *node = registry->second; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    return 0;
}
__forceinline void PositionEmitter(SceneAnimationVmView *vm, float x, float y)
{
    if (vm)
    {
        vm->offset.x = static_cast<float>(x + 32.0 + 192.0);
        vm->offset.y = static_cast<float>(y + 16.0);
        vm->offset.z = 0.0f;
    }
}
}

int __stdcall UpdateReferenceActiveState(SessionReferencesLifetimePrefixView *self)
{
    ReferenceMovementFields &movement = *reinterpret_cast<ReferenceMovementFields *>(self);
    ReferenceFocusFields &focus = *reinterpret_cast<ReferenceFocusFields *>(self);
    ReferenceEmitterOwnerTailView &tail = *reinterpret_cast<ReferenceEmitterOwnerTailView *>(self);
    ReplayInputRepeatView &input = *reinterpret_cast<ReplayInputRepeatView *>(&g_InputState);

    unsigned int keys = input.current;
    if ((keys & 0x50) == 0x50) movement.direction = 5;
    else if ((keys & 0x60) == 0x60) movement.direction = 7;
    else if ((keys & 0x90) == 0x90) movement.direction = 6;
    else if ((keys & 0xa0) == 0xa0) movement.direction = 8;
    else if (keys & 0x20) movement.direction = 2;
    else if (keys & 0x10) movement.direction = 1;
    else if (keys & 0x40) movement.direction = 3;
    else if (keys & 0x80) movement.direction = 4;
    else movement.direction = 0;

    if (g_SecondaryMaster && g_SecondaryMaster->count && self->secondaryTime.current >= 4)
        tail.offsetSet = (input.current >> 3) & 1;
    else
    {
        tail.offsetSet = 0;
        self->unknownc3fc = 30;
    }

    int dirX = g_ReferenceMoveDirections[movement.direction*2];
    int dirY = g_ReferenceMoveDirections[movement.direction*2+1];
    int dx, dy;
    if (tail.offsetSet)
    {
        if (!focus.animationId)
            focus.animationId = CreateSceneAnimationVmId(g_SecondaryActorFiles->file, 77, 12, 0, 0).value;
        int speedX = movement.direction < 5 ? movement.axisSpeed1 : movement.diagonalSpeed1;
        int speedY = movement.direction < 5 ? movement.axisSpeed1 : movement.diagonalSpeed1;
        dx = speedX * dirX;
        dy = speedY * dirY;
    }
    else
    {
        if (FindAnimationVmById(g_RenderBatch, AnimationVmId(focus.animationId)))
            SignalSecondaryAnimationEvent(AnimationVmId(focus.animationId), 1);
        focus.animationId = 0;
        int speedX = movement.direction < 5 ? movement.axisSpeed0 : movement.diagonalSpeed0;
        int speedY = movement.direction < 5 ? movement.axisSpeed0 : movement.diagonalSpeed0;
        dx = speedX * dirX;
        dy = speedY * dirY;
    }

    dx = static_cast<int>(static_cast<float>(dx) * focus.movementScale);
    dy = static_cast<int>(static_cast<float>(dy) * focus.movementScale);
    SceneAnimationFileView *file = reinterpret_cast<SceneAnimationFileView *>(self->file);
    if (dx < 0 && movement.previousX >= 0)
        file->BindScript(&self->primaryVm, 1);
    if (dx == 0 && movement.previousX < 0)
        file->BindScript(&self->primaryVm, 2);
    int script = 0;
    if (dx > 0 && movement.previousX <= 0)
        script = 3;
    else if (!dx && movement.previousX > 0)
        script = 4;
    if (script)
        file->BindScript(&self->primaryVm, script);
    movement.previousX = dx;
    movement.previousY = dy;
    movement.velocity.x = static_cast<float>(dx) * g_AnimationTimeScale;
    movement.velocity.y = static_cast<float>(dy) * g_AnimationTimeScale;
    if (movement.direction)
        movement.previousVelocity = movement.velocity;

    movement.deltaX = static_cast<int>(movement.velocity.x);
    movement.deltaY = static_cast<int>(movement.velocity.y);
    self->quantizedX += movement.deltaX;
    self->quantizedY += movement.deltaY;
    if (self->quantizedX < -0x5c00) self->quantizedX = -0x5c00;
    else if (self->quantizedX > 0x5c00) self->quantizedX = 0x5c00;
    if (self->quantizedY < 0x1000) self->quantizedY = 0x1000;
    else if (self->quantizedY > 0xd800) self->quantizedY = 0xd800;

    RenderBatchView *renderer = g_RenderBatch;
    self->position.x = static_cast<float>(self->quantizedX * (1.0 / 128.0));
    self->position.y = static_cast<float>(self->quantizedY * (1.0 / 128.0));
    if (!FindAnimationVmById(renderer, AnimationVmId(focus.animationId)))
        focus.animationId = 0;
    else
    {
        CameraVector position = {static_cast<float>(self->position.x + 32.0 + 192.0),
            static_cast<float>(self->position.y + 16.0), self->position.z};
        SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
            FindAnimationVmById(renderer, AnimationVmId(focus.animationId)));
        if (vm) vm->offset = position;
    }

    if (self->flags & 8) ++self->unknownc418;
    ReferenceActiveEmitter *emitter = reinterpret_cast<ReferenceActiveEmitter *>(
        reinterpret_cast<unsigned char *>(self->emitters) + 8);
    for (int remaining = 8; remaining > 0; --remaining, ++emitter)
    {
        if (!emitter->active) continue;
        if (!(self->flags & 8))
        {
            const ReferenceEmitterPair &offset = emitter->offsets[tail.offsetSet ? 1 : 0];
            emitter->position.x = self->quantizedX + offset.x;
            emitter->position.y = self->quantizedY + offset.y;
            if (emitter->update) emitter->update(emitter);
        }
        else
        {
            emitter->position.x = self->quantizedX;
            emitter->position.y = self->quantizedY;
            if (self->unknownc418 >= 30)
            {
                emitter->active = 0;
                SignalSecondaryAnimationEvent(AnimationVmId(emitter->animationId), 1);
                SignalSecondaryAnimationEvent(AnimationVmId(emitter->auxiliaryAnimationId), 1);
                self->unknownc41c = 0;
                continue;
            }
        }
        if (emitter->refresh)
        {
            emitter->refresh = 0;
            emitter->previous = emitter->position;
        }
        else if (static_cast<int>(self->unknownc3fc) >= 30)
        {
            int dx = (emitter->position.x - emitter->previous.x) * static_cast<int>(self->unknownc3fc) / 100;
            int dy = (emitter->position.y - emitter->previous.y) * static_cast<int>(self->unknownc3fc) / 100;
            if (!dx && !dy)
                emitter->previous = emitter->position;
            else
            {
                emitter->previous.x += dx;
                emitter->previous.y += dy;
            }
        }
        float x = static_cast<float>(emitter->previous.x * (1.0 / 128.0));
        float y = static_cast<float>(emitter->previous.y * (1.0 / 128.0));
        PositionEmitter(LookupEmitter(emitter->animationId), x, y);
        PositionEmitter(LookupEmitter(emitter->auxiliaryAnimationId), x, y);
    }
    return 0;
}
