#include "SecondaryActorPosition.hpp"
#include "SecondaryActorLifetime.hpp"
#include "SecondaryReferenceState.hpp"
#include <assert.h>
#include <new>
#include <string.h>

SecondaryActorReferencesView *g_SecondaryActorReferences;
float g_AnimationTimeScale = 1.0f;
typedef char ReferenceTrackingAgreement[
    (offsetof(SecondaryReferenceStateView, tracked) == offsetof(SecondaryActorReferencesView, tracked) &&
     offsetof(SecondaryReferenceStateView, trackingLocked) == offsetof(SecondaryActorReferencesView, trackingLocked)) ? 1 : -1];

namespace
{
void SetPosition(CameraVector &position, float x, float y, float z)
{
    position.x = x; position.y = y; position.z = z;
}
float FloatBits(unsigned int value)
{
    float result;
    memcpy(&result, &value, sizeof(result));
    return result;
}
void ReferenceExamples()
{
    SecondaryReferenceStateView references;
    memset(&references, 0xa5, sizeof(references));
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(&references);
    CameraVector point = { -0.01f, 1.999f, 77.0f };
    QuantizeSecondaryReferencePosition(&point);
    assert(references.quantizedX == -1 && references.quantizedY == 255);
    assert(references.position.x == -0.0078125f && references.position.y == 1.9921875f);
    unsigned int z;
    memcpy(&z, &references.position.z, sizeof(z));
    assert(z == 0xa5a5a5a5); // Input Z and stored Z are both ignored.
    assert(references.refresh0 == 1 && references.refresh1 == 1 && references.refresh2 == 1);
    assert(references.refresh3 == 1 && references.refresh4 == 1 && references.refresh5 == 1);
    assert(references.refresh6 == 1 && references.refresh7 == 1);
    assert(references.unknown990[0] == 0xa5 && references.unknown8974[0] == 0xa5);
    // Source may be the same owner's current position storage.
    references.position.x = 3.5f;
    references.position.y = -2.25f;
    QuantizeSecondaryReferencePosition(&references.position);
    assert(references.quantizedX == 448 && references.quantizedY == -288);
    assert(references.position.x == 3.5f && references.position.y == -2.25f);
    references.refresh0 = references.refresh1 = references.refresh2 = 0x80;
    references.refresh3 = references.refresh4 = references.refresh5 = 0x80;
    references.refresh6 = references.refresh7 = 0x80;
    SetSecondaryReferenceRefreshFlags(&references);
    assert(references.refresh0 == 1 && references.refresh1 == 1 && references.refresh2 == 1);
    assert(references.refresh3 == 1 && references.refresh4 == 1 && references.refresh5 == 1);
    assert(references.refresh6 == 1 && references.refresh7 == 1);
    assert(references.quantizedX == 448 && references.position.x == 3.5f);

    // Tracking only stores pointer identity; it never dereferences the actor.
    unsigned int firstStorage, secondStorage;
    SecondaryActorConstructionView *first = reinterpret_cast<SecondaryActorConstructionView *>(&firstStorage);
    SecondaryActorConstructionView *second = reinterpret_cast<SecondaryActorConstructionView *>(&secondStorage);
    references.tracked = first;
    references.trackingLocked = 0x80;
    TrackSecondaryActor(second);
    assert(references.tracked == first && references.trackingLocked == 0x80);
    references.trackingLocked = 0;
    TrackSecondaryActor(second);
    assert(references.tracked == second);
    TrackSecondaryActor(0);
    assert(references.tracked == 0 && references.trackingLocked == 0);
    references.status = 0; references.flags = 0x80;
    assert(SecondaryActorReferenceStatus() == 0);
    references.flags |= 2;
    assert(SecondaryActorReferenceStatus() == 1);
    references.flags = 0; references.status = -1;
    assert(SecondaryActorReferenceStatus() == 1);
    g_SecondaryActorReferences = 0;
}
void PositionExamples()
{
    unsigned int storage[(sizeof(SecondaryActorConstructionState) + 8) / 4];
    memset(storage, 0xa5, sizeof(storage));
    SecondaryActorConstructionState *state = new (storage + 1) SecondaryActorConstructionState;
    // Actual actor construction clears the full state after member construction.
    memset(state, 0, sizeof(*state));
    SetPosition(state->world.position, 1.0f, 2.0f, 3.0f);
    SetPosition(state->local.position, 4.25f, -1.5f, 8.0f);
    SetPosition(state->offset.position, 1.5f, 3.75f, -2.0f);
    UpdateSecondaryActorPosition(state);
    assert(state->world.position.x == 5.75f && state->world.position.y == 2.25f);
    assert(state->world.position.z == 6.0f && state->world.velocity.x == 4.75f);
    assert(state->world.velocity.y == 0.25f && state->world.velocity.z == 3.0f);
    assert(state->local.position.x == 4.25f && state->local.position.z == 8.0f);

    SetPosition(state->world.position, 1.0f, 2.0f, 3.0f);
    state->world.flags = 1;
    state->world.radius = 3.0f;
    state->world.angle = 0.0f;
    UpdateSecondaryActorPosition(state);
    assert(state->world.position.x == 7.75f && state->world.position.y == 0.25f);
    assert(state->world.position.z == 3.0f && state->world.flags == 1);
    state->world.flags = 0;

    SetPosition(state->world.position, 1.0f, 2.0f, 3.0f);
    SetPosition(state->local.position, 10.0f, -10.0f, 6.0f);
    state->flags = 0x10000;
    state->boundX = 3.0f; state->boundY = 0.0f;
    state->boundWidth = 4.0f; state->boundHeight = 6.0f;
    UpdateSecondaryActorPosition(state);
    assert(state->world.position.x == 5.0f && state->world.position.y == -3.0f);
    assert(state->world.position.z == 4.0f);
    assert(state->world.velocity.x == 10.5f && state->world.velocity.y == -8.25f);
    assert(state->local.position.x == 3.5f && state->local.position.y == -6.75f);
    assert(state->local.position.z == 6.0f && state->flags == 0x10000);

    state->flags = 0x2000; // TH11's clamp bit does not enable the TH12 branch.
    SetPosition(state->local.position, 10.0f, -10.0f, 6.0f);
    UpdateSecondaryActorPosition(state);
    assert(state->world.position.x == 11.5f && state->world.position.y == -6.25f);
    assert(state->local.position.x == 10.0f);
    state->flags = 0x10000;
    SetPosition(state->local.position, 1.5f, -3.75f, 6.0f);
    state->boundWidth = -4.0f; state->boundHeight = -6.0f;
    UpdateSecondaryActorPosition(state);
    assert(state->world.position.x == 5.0f && state->world.position.y == 3.0f);
    state->boundWidth = FloatBits(0x7fc00001);
    state->boundHeight = 6.0f;
    SetPosition(state->local.position, 10.0f, -3.75f, 6.0f);
    UpdateSecondaryActorPosition(state);
    assert(state->world.position.x == 11.5f && state->world.position.y == 0.0f);

    // Preserve float-rounded velocity before world composition. Directly
    // assigning local + offset would incorrectly leave X at 1.25 here.
    state->flags = 0;
    SetPosition(state->world.position, 33554432.0f, 0.0f, 0.0f);
    SetPosition(state->local.position, 1.25f, 0.0f, 0.0f);
    SetPosition(state->offset.position, 0.0f, 0.0f, 0.0f);
    UpdateSecondaryActorPosition(state);
    assert(state->world.position.x == 2.0f);
    assert(storage[0] == 0xa5a5a5a5 && storage[sizeof(storage) / 4 - 1] == 0xa5a5a5a5);
    state->~SecondaryActorConstructionState();
}
}
int main()
{
    ReferenceExamples();
    PositionExamples();
    return 0;
}
