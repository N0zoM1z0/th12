#include "SecondaryActorRecordEmissionHook.hpp"
#include "SecondaryActorGlobals.hpp"
#include "SecondaryActorInstructionFields.hpp"
#include "SessionActorEmissionDispatch.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

SecondaryHostFilesView *g_SecondaryActorFiles;
LaserAnimationDescriptorView g_LaserAnimationDescriptors[4];

namespace
{
SessionActorFilesStorageView *first, *replacement;
SessionActorEmissionRequest *expectedRequest;
int angleCalls, creationCalls;
bool replaceOnCreation;
CameraVector positions[2];

SessionActorEmissionHostFields &Host(SessionActorFilesStorageView *owner)
{
    return *reinterpret_cast<SessionActorEmissionHostFields *>(owner);
}

void SetRecord(SessionActorFilesStorageView *owner, int index, unsigned int flags,
    unsigned short state, short descriptor, float x, float y, float z)
{
    SessionActorRecordEmissionFields &record = EmissionFields(owner->records + index);
    record.flags = flags;
    record.state = state;
    record.descriptor = descriptor;
    record.position.x = x;
    record.position.y = y;
    record.position.z = z;
}
}

float __fastcall SecondaryActorReferenceAngle(const CameraVector *position)
{
    assert(angleCalls < 2);
    assert(position == &expectedRequest->position);
    positions[angleCalls++] = *position;
    SessionActorFilesStorageView *owner = reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles);
    assert(Host(owner).minimumDistanceSquared == 144.0f);
    return 1.5f;
}

int __stdcall CreateSessionActorRecord(SessionActorFilesStorageView *owner,
    const SessionActorEmissionRequest *request, int column, int row, float referenceAngle)
{
    assert(request == expectedRequest && column == 0 && row == 0 && referenceAngle == 1.5f);
    assert(owner == reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles));
    assert(creationCalls < 2 && Host(owner).minimumDistanceSquared == 144.0f);
    if (replaceOnCreation && creationCalls == 0)
        g_SecondaryActorFiles = reinterpret_cast<SecondaryHostFilesView *>(replacement);
    ++creationCalls;
    return 0;
}

void __stdcall QueuePositionedSound(int, float)
{
    assert(false); // The fixture's request has no sound flag.
}

int main()
{
    first = static_cast<SessionActorFilesStorageView *>(calloc(1, sizeof(*first)));
    replacement = static_cast<SessionActorFilesStorageView *>(calloc(1, sizeof(*replacement)));
    SecondaryActorConstructionState *state = static_cast<SecondaryActorConstructionState *>(calloc(1, sizeof(*state)));
    assert(first && replacement && state);
    g_SecondaryActorFiles = reinterpret_cast<SecondaryHostFilesView *>(first);
    SecondaryActorVariables &variables = *reinterpret_cast<SecondaryActorVariables *>(state->unknown23c);
    variables.integers[1] = 2;
    SecondaryInstructionRecordVectors &vectors = *reinterpret_cast<SecondaryInstructionRecordVectors *>(state->unknown152c);
    vectors.values[1].x = 3.0f; vectors.values[1].y = -4.0f; vectors.values[1].z = 5.0f;
    *reinterpret_cast<float *>(&state->unknown16c8) = 144.0f;
    expectedRequest = reinterpret_cast<SessionActorEmissionRequest *>(&state->records[1]);
    expectedRequest->columns = 1; expectedRequest->rows = 1;
    g_LaserAnimationDescriptors[1].script = 161;
    g_LaserAnimationDescriptors[2].script = 160;
    SetRecord(first, 0, 1, 1, 1, 10, 20, 30);
    SetRecord(first, 1, 0, 1, 1, 0, 0, 0);
    SetRecord(first, 2, 1, 2, 1, 0, 0, 0);
    SetRecord(first, 3, 1, 1, 2, 0, 0, 0);
    SetRecord(first, 1999, 5, 1, 1, -10, -20, -30);
    SetRecord(first, 2000, 1, 1, 1, 100, 200, 300);
    Host(first).minimumDistanceSquared = 17.0f;
    state->frame.current = 5;
    assert(EmitSecondaryRecordsFromMatchingActors(state) == 0);
    assert(!angleCalls && !creationCalls && Host(first).minimumDistanceSquared == 17.0f);

    unsigned char *before = static_cast<unsigned char *>(malloc(sizeof(*first)));
    assert(before);
    memcpy(before, first, sizeof(*first));
    state->frame.current = 6;
    assert(EmitSecondaryRecordsFromMatchingActors(state) == 0);
    assert(angleCalls == 2 && creationCalls == 2);
    assert(positions[0].x == 13 && positions[0].y == 16 && positions[0].z == 35);
    assert(positions[1].x == -7 && positions[1].y == -24 && positions[1].z == -25);
    assert(!memcmp(&expectedRequest->position, &positions[1], sizeof(CameraVector)));
    assert(Host(first).minimumDistanceSquared == 0.0f);
    // Aside from the temporary host threshold, the traversal does not write records.
    assert(!memcmp(before + offsetof(SessionActorFilesStorageView, records),
        first->records, sizeof(first->records)));

    angleCalls = creationCalls = 0;
    replaceOnCreation = true;
    Host(replacement).minimumDistanceSquared = 99.0f;
    assert(EmitSecondaryRecordsFromMatchingActors(state) == 0);
    assert(angleCalls == 2 && creationCalls == 2);
    assert(positions[1].x == -7 && positions[1].y == -24 && positions[1].z == -25);
    assert(g_SecondaryActorFiles == reinterpret_cast<SecondaryHostFilesView *>(replacement));
    // Native traversal keeps its original record cursor, but resets the reloaded host.
    assert(Host(first).minimumDistanceSquared == 144.0f);
    assert(Host(replacement).minimumDistanceSquared == 0.0f);
    assert(!memcmp(before + offsetof(SessionActorFilesStorageView, records),
        first->records, sizeof(first->records)));
    free(before); free(first); free(replacement); free(state);
    return 0;
}
