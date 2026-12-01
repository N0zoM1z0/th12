#include "SessionHostState.hpp"

namespace
{
// Two retained animation IDs in the host's transition state.
struct SessionHostTimedAnimationFields
{
    unsigned char unknown000[0x6cac];
    AnimationVmId firstId, secondId;
};
typedef char TimedAnimationIdLayout[(
    offsetof(SessionHostTimedAnimationFields, secondId) == 0x6cb0) ? 1 : -1];
}

void __cdecl ResetSessionHostTimedAnimations()
{
    SessionHostStorageView *self = static_cast<SessionHostStorageView *>(g_SessionOwner43e4);
    SessionHostTimedAnimationFields *ids = reinterpret_cast<SessionHostTimedAnimationFields *>(self);
    SignalSecondaryAnimationEvent(ids->firstId, 1);
    SignalSecondaryAnimationEvent(ids->secondId, 1);
    self->flags &= ~0x200u;
    self->time.SetFrame(-1);
}
