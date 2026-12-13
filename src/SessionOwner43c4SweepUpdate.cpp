#include "SessionOwner43c4Sweep.hpp"
#include "SessionActorRectangleSweep.hpp"
#include "SecondaryReferenceState.hpp"
#include "AnimationVmEvents.hpp"
#include "VmBindings.hpp"
#include "Random.hpp"

void __stdcall SetSecondaryContactGraceTime(int frame);

namespace
{
struct SweepReferenceMovementView
{
    unsigned char unknown000[0x825c];
    float movementScale;
};
__forceinline float SweepRandomOffset()
{
    // The unsigned-to-float conversion is followed by a rounded signed
    // unit value and a second rounded scale, as observed in each edge.
    float unit = static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState)) *
        (1.0 / 2147483648.0) - 1.0);
    return static_cast<float>(unit * 8.0);
}
}

int __stdcall UpdateSessionOwner43c4Sweep(SessionVmOwner43c4View *owner)
{
    SessionOwner43c4SweepFields &fields = *reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch,AnimationVmId(owner->animationIds[0])));
    if (!vm) owner->animationIds[0] = 0;
    SetSecondaryContactGraceTime(40);
    SecondaryReferenceStateView *reference = reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    if (!vm)
    {
        delete owner->bindings;
        owner->bindings = NULL;
        reinterpret_cast<SweepReferenceMovementView *>(g_SecondaryActorReferences)->movementScale = 1.0f;
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[2]),1);
        return -1;
    }
    reinterpret_cast<SweepReferenceMovementView *>(reference)->movementScale = 0.5f;
    fields.position = reference->position;
    vm->offset = reference->position;
    float x = static_cast<float>(fields.position.x - 60.0);
    ResetStageMesh(fields.mesh,x,0.0f,128.0f,448.0f);
    RenderVertex *vertex = fields.mesh->vertices;
    for (int index=0;index<fields.mesh->columns;++index,++vertex)
    {
        vertex[fields.mesh->columns].color = 0xff7070a0u;
        vertex[fields.mesh->columns*2].color = 0xff7070a0u;
        float offset = SweepRandomOffset();
        vertex[fields.mesh->columns].x = static_cast<float>(fields.mesh->positions[fields.mesh->columns+index].x - 16.0 + offset);
        offset = SweepRandomOffset();
        vertex[fields.mesh->columns*2].x = static_cast<float>(fields.mesh->positions[fields.mesh->columns*2+index].x + 16.0 + offset);
    }
    SweepSessionOwner43c4Rectangle(owner);
    return 0;
}
