#include "SecondaryRotatedContactGeometry.hpp"
#include "SecondaryContact.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostLifetime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

SecondaryActorReferencesView *g_SecondaryActorReferences;
void *g_SessionOwner43e4;

namespace
{
SecondaryContactOwnerView *globalOwner, *explicitOwner;
SessionHostStorageView *host;
SessionRetentionAnimationsPrefixView retention = {0};
SecondaryActorReferencesView *lastContact;
int contacts;

SecondaryActorReferencesView *Reference(SecondaryContactOwnerView *owner)
{
    return reinterpret_cast<SecondaryActorReferencesView *>(owner);
}
void Reset(SecondaryContactOwnerView *owner, float x, float y)
{
    memset(owner, 0, sizeof(*owner));
    owner->position.x = x;
    owner->position.y = y;
    owner->position.z = 87;
    owner->state = 1;
    float *extents = reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(owner) + 0x9e4);
    extents[0] = 1.0f;
    extents[1] = 2.0f;
    contacts = 0;
    lastContact = 0;
    host->animations = 0;
    g_SessionOwner43e4 = host;
}
float NaN()
{
    unsigned int bits = 0x7fc12345;
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}
void Geometry(float x, float y, float angle, int expected)
{
    Reset(globalOwner, x, y);
    // The pure test ignores every gameplay contact gate.
    globalOwner->state = 4;
    globalOwner->flags = 2;
    globalOwner->graceTime.current = INT_MAX;
    host->animations = &retention;
    CameraVector point = {0, 0, NaN()};
    unsigned char snapshot[sizeof(*globalOwner)];
    memcpy(snapshot, globalOwner, sizeof(snapshot));
    assert(ClassifyRotatedSecondaryContactGeometry(&point, angle, 4, 10) == expected);
    assert(!memcmp(snapshot, globalOwner, sizeof(snapshot)) && !contacts && !lastContact);
}
void Centered(float x, float y, float angle, int expected)
{
    Reset(explicitOwner, x, y);
    CameraVector point = {0, 0, NaN()};
    unsigned char snapshot[sizeof(*explicitOwner)];
    memcpy(snapshot, explicitOwner, sizeof(snapshot));
    assert(ClassifyCenteredSecondaryContact(Reference(explicitOwner), &point, angle, 4, 10) == expected);
    assert(contacts == (expected == 1 ? 1 : 0));
    assert(lastContact == (expected == 1 ? Reference(explicitOwner) : 0));
    assert(!memcmp(snapshot, explicitOwner, sizeof(snapshot)));
}
void GateCases()
{
    CameraVector point = {0, 0, 0};
    const int blocked[] = {2, 4, 3};
    for (unsigned int i = 0; i < sizeof(blocked) / sizeof(blocked[0]); ++i)
    {
        Reset(explicitOwner, 0, 0);
        explicitOwner->state = blocked[i];
        assert(ClassifyCenteredSecondaryContact(Reference(explicitOwner), &point, 0, 4, 10) == 0);
        explicitOwner->position.x = 7;
        assert(ClassifyCenteredSecondaryContact(Reference(explicitOwner), &point, 0, 4, 10) == 2);
        assert(!contacts);
    }
    Reset(explicitOwner, 0, 0);
    explicitOwner->flags = 2;
    assert(ClassifyCenteredSecondaryContact(Reference(explicitOwner), &point, 0, 4, 10) == 0);
    Reset(explicitOwner, 0, 0);
    host->animations = &retention;
    assert(ClassifyCenteredSecondaryContact(Reference(explicitOwner), &point, 0, 4, 10) == 0);
    Reset(explicitOwner, 0, 0);
    explicitOwner->graceTime.current = 1;
    assert(ClassifyCenteredSecondaryContact(Reference(explicitOwner), &point, 0, 4, 10) == 0);
    assert(!contacts);
    explicitOwner->graceTime.current = -1;
    g_SessionOwner43e4 = 0;
    assert(ClassifyCenteredSecondaryContact(Reference(explicitOwner), &point, 0, 4, 10) == 1);
    assert(contacts == 1 && lastContact == Reference(explicitOwner));
}
}

// Observe only the state-transition boundary. The actual transition is
// maintained in SecondaryContact.cpp and tested in the contact fixtures.
void __stdcall EnterSecondaryContactState(SecondaryActorReferencesView *owner)
{
    ++contacts;
    lastContact = owner;
}

int main()
{
    globalOwner = static_cast<SecondaryContactOwnerView *>(calloc(1, sizeof(*globalOwner)));
    explicitOwner = static_cast<SecondaryContactOwnerView *>(calloc(1, sizeof(*explicitOwner)));
    host = static_cast<SessionHostStorageView *>(calloc(1, sizeof(*host)));
    assert(globalOwner && explicitOwner && host);
    g_SecondaryActorReferences = Reference(globalOwner);

    Geometry(-1, 0, 0, 1); Geometry(11, 0, 0, 1);
    Geometry(-1.125f, 0, 0, 2); Geometry(11.125f, 0, 0, 2);
    Geometry(-16, 0, 0, 2); Geometry(26, 0, 0, 2);
    Geometry(-16.125f, 0, 0, 0); Geometry(26.125f, 0, 0, 0);
    Geometry(5, 4, 0, 1); Geometry(5, -4, 0, 1);
    Geometry(5, 4.125f, 0, 2); Geometry(5, -4.125f, 0, 2);
    Geometry(5, 34, 0, 2); Geometry(5, -34, 0, 2);
    Geometry(5, 34.125f, 0, 0); Geometry(5, -34.125f, 0, 0);
    Geometry(0, 8, 1.5707963705062866f, 1);
    Geometry(8, 0, 1.5707963705062866f, 2);
    Geometry(0, -8, -1.5707963705062866f, 1);
    Geometry(NaN(), 0, 0, 1); Geometry(0, 0, NaN(), 1);

    // The explicit owner is distinct from the global reference.
    globalOwner->position.x = 1000;
    Centered(-6, 0, 0, 1); Centered(6, 0, 0, 1);
    Centered(-6.125f, 0, 0, 2); Centered(6.125f, 0, 0, 2);
    Centered(-21, 0, 0, 2); Centered(21, 0, 0, 2);
    Centered(-21.125f, 0, 0, 0); Centered(21.125f, 0, 0, 0);
    Centered(0, -4, 0, 1); Centered(0, 4, 0, 1);
    Centered(0, -4.125f, 0, 2); Centered(0, 4.125f, 0, 2);
    Centered(0, -34, 0, 2); Centered(0, 34, 0, 2);
    Centered(0, -34.125f, 0, 0); Centered(0, 34.125f, 0, 0);
    Centered(0, 5, 1.5707963705062866f, 1);
    Centered(5, 0, 1.5707963705062866f, 2);
    Centered(NaN(), 0, 0, 1); Centered(0, 0, NaN(), 1);
    GateCases();
    assert(globalOwner->position.x == 1000);

    free(host); free(explicitOwner); free(globalOwner);
    return 0;
}
