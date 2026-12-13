#include "ReferenceEmitterMotion.hpp"
#include "ReferenceEmitterCallbacks.hpp"
#include "SessionReferenceActive.hpp"
#include "SecondaryReferenceState.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

SecondaryActorReferencesView *g_SecondaryActorReferences;

namespace
{
ReferenceActiveEmitter emitter;
ReferenceEmitterOwnerTailView *tail;
SecondaryReferenceStateView *reference;
unsigned char *owner;

template <typename T> T &Field(size_t offset)
{
    return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(&emitter) + offset);
}

CameraVector &Velocity(size_t offset)
{
    return *reinterpret_cast<CameraVector *>(owner + offset);
}

void Reset()
{
    memset(owner, 0, sizeof(ReferenceEmitterOwnerTailView));
    memset(&emitter, 0, sizeof(emitter));
    reference->quantizedX = 1000;
    reference->quantizedY = -200;
    emitter.refresh = 7;
    emitter.unknown0d8 = 0x20;
}

void CheckAngle(float expected, float actual)
{
    assert(fabs(static_cast<double>(expected) - actual) < 0.000002);
}

void Orbit()
{
    Reset();
    UpdateReferenceOrbitingEmitter(&emitter);
    assert(emitter.position.x == 9192 && emitter.position.y == -200);
    CheckAngle(0.10471975803375244f, Field<float>(0xa8));
    assert(emitter.refresh == 7 && emitter.unknown0d8 == 0x20);

    Reset();
    tail->offsetSet = 1;
    UpdateReferenceOrbitingEmitter(&emitter);
    assert(emitter.position.x == 4072 && emitter.position.y == -200);

    Reset();
    reference->quantizedX = -0x6600 - 8192 - 1;
    UpdateReferenceOrbitingEmitter(&emitter);
    assert(emitter.position.x == 0x6600 - 1);
    assert(emitter.refresh == 1 && emitter.unknown0d8 == 0x21);

    Reset();
    reference->quantizedX = 0x6600 - 8192 + 1;
    UpdateReferenceOrbitingEmitter(&emitter);
    assert(emitter.position.x == -0x6600 + 1);
    assert(emitter.refresh == 1 && emitter.unknown0d8 == 0x21);

    Reset();
    reference->quantizedX = 0x6600 - 8192;
    emitter.unknown0d8 = 0x21;
    UpdateReferenceOrbitingEmitter(&emitter);
    assert(emitter.position.x == 0x6600 && emitter.refresh == 1);
    assert(emitter.unknown0d8 == 0x20);

    Reset();
    reference->quantizedX = -0x6600 - 8192;
    UpdateReferenceOrbitingEmitter(&emitter);
    assert(emitter.position.x == -0x6600 && emitter.refresh == 7);
    assert(emitter.unknown0d8 == 0x20);
}

void Moving(float angle)
{
    tail->angle = angle;
    Velocity(0x9a0).x = 0.002f;
    Velocity(0x9ac).x = 1.0f;
    Field<float>(0x20) = 3.0f;
}

void Trailing()
{
    Reset();
    Field<float>(0x20) = 3.0f;
    UpdateReferenceTrailingEmitter(&emitter);
    assert(emitter.position.x == 1384 && emitter.position.y == -200);
    assert(tail->angle == 0 && Field<float>(0xa8) == 0);
    assert(emitter.refresh == 7 && emitter.unknown0d8 == 0x20);

    Reset();
    Moving(0.1f);
    UpdateReferenceTrailingEmitter(&emitter);
    assert(tail->angle == 0);
    assert(emitter.position.x == 1384);

    Reset();
    Moving(0.6f);
    UpdateReferenceTrailingEmitter(&emitter);
    CheckAngle(0.4f, tail->angle);
    CheckAngle(tail->angle, Field<float>(0xa8));

    Reset();
    Moving(-0.6f);
    UpdateReferenceTrailingEmitter(&emitter);
    CheckAngle(-0.4f, tail->angle);

    Reset();
    Moving(1.0f);
    UpdateReferenceTrailingEmitter(&emitter);
    CheckAngle(0.8f, tail->angle);

    Reset();
    Moving(0.5f);
    Field<int>(0xd0) = 1;
    UpdateReferenceTrailingEmitter(&emitter);
    assert(tail->angle == 0.5f);

    Reset();
    Moving(0.5f);
    tail->offsetSet = 1;
    Field<float>(0x24) = -0.5f;
    Field<float>(0x28) = 2.0f;
    UpdateReferenceTrailingEmitter(&emitter);
    assert(tail->angle == 0.5f && Field<float>(0xa8) == 0);
    assert(emitter.position.x == 1256 && emitter.position.y == -200);

    Reset();
    Moving(0.5f);
    Velocity(0x9a0).x = 0.001f;
    Velocity(0x9a0).y = -0.001f;
    UpdateReferenceTrailingEmitter(&emitter);
    assert(tail->angle == 0.5f);
    assert(emitter.refresh == 7 && emitter.unknown0d8 == 0x20);
}
}

int main()
{
    owner = static_cast<unsigned char *>(calloc(1, sizeof(ReferenceEmitterOwnerTailView)));
    assert(owner);
    tail = reinterpret_cast<ReferenceEmitterOwnerTailView *>(owner);
    reference = reinterpret_cast<SecondaryReferenceStateView *>(owner);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(owner);
    Orbit();
    Trailing();
    Reset();
    assert(InvokeReferenceOrbitingEmitter(&emitter) == 0);
    assert(emitter.position.x == 9192 && emitter.position.y == -200);
    CheckAngle(0.10471975803375244f, Field<float>(0xa8));
    Reset();
    Moving(0.6f);
    assert(InvokeReferenceTrailingEmitter(&emitter) == 0);
    CheckAngle(0.4f, tail->angle);
    CheckAngle(tail->angle, Field<float>(0xa8));

    free(owner);
    return 0;
}
