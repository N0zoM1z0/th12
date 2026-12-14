#include "SessionLaserSteering.hpp"
#include "SecondaryContact.hpp"
#include "AngleMath.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void *g_SessionOwner44f4, *g_SessionOwner43e4;
SecondaryActorReferencesView *g_SecondaryActorReferences;
void __stdcall EnterSecondaryContactState(SecondaryActorReferencesView *) { assert(false); }

namespace
{
LaserInfiniteInf *MakeLaser()
{
    LaserInfiniteInf *laser = static_cast<LaserInfiniteInf *>(calloc(1, sizeof(LaserInfiniteInf)));
    assert(laser);
    laser->unknown010 = 1;
    laser->transitionState = 3;
    laser->length = 100;
    laser->unknown65c = 71;
    laser->firstVm.flags.value = 0x10008;
    laser->firstVm.alternateColor = 0x12345678;
    reinterpret_cast<SessionLaserStartupView *>(laser)->startup = 100;
    return laser;
}
LaserInfiniteInitialDataView &Settings(LaserInfiniteInf *laser)
{
    return *reinterpret_cast<LaserInfiniteInitialDataView *>(laser->extension.bytes);
}
void Close(float actual, float expected)
{
    assert(fabs(actual - expected) < 0.00001f);
}
}

int main()
{
    SessionLaserSteeringListView owner = {0};
    SessionLaserSteeringInputView input = {0};
    g_SessionOwner44f4 = &owner;
    SecondaryContactOwnerView *reference = static_cast<SecondaryContactOwnerView *>(calloc(1, sizeof(*reference)));
    assert(reference);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(reference);
    float *extents = reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(reference) + 0x9e4);
    extents[0] = extents[1] = 1.0f;
    reference->position.x = 1000;
    assert(SteerStartupInfiniteLasers(&input) == 0 && !owner.cursor);

    LaserInfiniteInf *shortTurn = MakeLaser(), *longTurn = MakeLaser(), *late = MakeLaser(), *skip = MakeLaser();
    owner.first = shortTurn; shortTurn->next = longTurn; longTurn->next = late; late->next = skip;
    Settings(shortTurn).angle = 0.03f;
    Settings(longTurn).angle = 1.0f;
    Settings(late).angle = 0.5f; late->firstTime.current = 40;
    Settings(skip).angle = 0.7f; skip->unknown010 = 0;
    input.angleDelta = 0.01f;
    assert(SteerStartupInfiniteLasers(&input) == 0 && !owner.cursor);
    Close(shortTurn->angle, 0.02f); Close(longTurn->angle, 0.099f);
    Close(Settings(shortTurn).angle, 0.02f); Close(Settings(longTurn).angle, 0.99f);
    assert(shortTurn->unknown65c == 0 && longTurn->unknown65c == 0);
    assert(shortTurn->firstVm.flags.value == 8 && longTurn->firstVm.flags.value == 8);
    assert(shortTurn->firstVm.alternateColor == 0x12345678);
    assert(late->unknown65c == 71 && late->angle == 0 && late->firstVm.flags.value == 0x10008);
    assert(late->firstVm.alternateColor == 0xffff4040);
    Close(Settings(late).angle, 0.49f);
    assert(skip->unknown65c == 71 && skip->firstVm.alternateColor == 0x12345678);
    Close(Settings(skip).angle, 0.7f);

    // True contact occurs at the displaced start of the segment (length/10).
    owner.first = shortTurn; shortTurn->next = 0; shortTurn->angle = 0;
    shortTurn->firstTime.current = 39; shortTurn->unknown65c = 71;
    Settings(shortTurn).angle = 0.2f; input.angleDelta = 0;
    reference->position.x = 10; reference->position.y = 0;
    assert(SteerStartupInfiniteLasers(&input) == 0 && !owner.cursor);
    assert(shortTurn->firstVm.alternateColor == 0xffff4040 && shortTurn->unknown65c == 71 && shortTurn->angle == 0);

    // Grazing alone is not contact; a wrapped target takes the short turn.
    reference->position.y = 10; Settings(shortTurn).angle = -3.13f; shortTurn->angle = 3.13f;
    reference->position.x = 1000;
    assert(SteerStartupInfiniteLasers(&input) == 0 && !owner.cursor);
    Close(shortTurn->angle, -3.13f);
    assert(shortTurn->firstVm.flags.value == 8 && shortTurn->unknown65c == 0);

    // A true graze (outside the inner rectangle but within the outer one)
    // leaves the warning bit clear before the cutoff.
    shortTurn->angle = 0; Settings(shortTurn).angle = 0.025f;
    reference->position.x = 10; reference->position.y = 10;
    assert(SteerStartupInfiniteLasers(&input) == 0 && !owner.cursor);
    Close(shortTurn->angle, 0.025f);
    assert(shortTurn->firstVm.flags.value == 8);
    free(shortTurn); free(longTurn); free(late); free(skip); free(reference);
    return 0;
}
