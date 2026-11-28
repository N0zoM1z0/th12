#include "SecondaryShots.hpp"
#include "SessionLowerCleanup.hpp"
#include "AngleMath.hpp"
#include <math.h>

// Recomputes the polar form after a velocity change. The inline boundary is
// why the native reloads both velocity words instead of reusing the new X.
static __forceinline void RecomputeMotionFromVelocity(SecondaryMotionView *motion)
{
    motion->angle = NormalizeAngle(NormalizeAngle(static_cast<float>(
        atan2(static_cast<double>(motion->velocity.y), static_cast<double>(motion->velocity.x)))));
    motion->speed = sqrtf(motion->velocity.x * motion->velocity.x +
        motion->velocity.y * motion->velocity.y);
}

// Shot update table entry 4AEBE8: gravity depends on the 43C4 owner's
// selection gate; the 70h word is the horizontal acceleration.
int __fastcall UpdateSecondaryArcShot(SecondaryActorReferencesView *,
    SecondaryShotView *shot)
{
    if (shot->state == 2) return 0;
    SessionVmOwner43c4View *owner = static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4);
    if (owner->selectionGate)
        shot->motion.velocity.y = static_cast<float>(shot->motion.velocity.y - static_cast<double>(0.6f));
    else
        shot->motion.velocity.y = static_cast<float>(shot->motion.velocity.y - static_cast<double>(0.38f));
    shot->motion.velocity.x = *reinterpret_cast<float *>(&shot->unknown070) + shot->motion.velocity.x;
    RecomputeMotionFromVelocity(&shot->motion);
    return 0;
}
