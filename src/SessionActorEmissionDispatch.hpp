#pragma once
#include "SessionActorEmissionFields.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SecondaryActorGeometry.hpp"
#include "SoundEffectEnqueue.hpp"

// Shared no-inline C++ body keeps all producer call sites on one COMDAT owner.
__declspec(noinline) inline int __cdecl EmitSessionActorRecords(
    const SessionActorEmissionRequest *request)
{
    SessionActorFilesStorageView *owner =
        reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles);
    struct EmissionScratch { float referenceAngle; int column; } scratch;
    scratch.referenceAngle = SecondaryActorReferenceAngle(&request->position);
    for (int row = 0; row < request->rows; ++row)
    {
        scratch.column = 0;
        for (; scratch.column < request->columns; ++scratch.column)
        {
            int result = CreateSessionActorRecord(owner, request, scratch.column, row, scratch.referenceAngle);
            if (result != 0)
                if (result == 1) goto Sound;
        }
    }
Sound:
    if (request->flags & 0x80) QueuePositionedSound(request->sound, request->position.x);
    return 0;
}
