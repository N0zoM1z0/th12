#pragma once
#include "SessionActorEmissionFields.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SecondaryActorGeometry.hpp"
#include "SoundEffectEnqueue.hpp"

// Keep the private producer shared as one no-inline COMDAT body.  Its
// callers enter with the request live in the register selected by VC9 LTCG.
__declspec(noinline) inline int __cdecl EmitSessionActorRecords(
    const SessionActorEmissionRequest *request)
{
    SessionActorFilesStorageView *owner =
        reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles);
    struct EmissionScratch { float referenceAngle; int column; } scratch;
    scratch.column = 0;
    scratch.referenceAngle = SecondaryActorReferenceAngle(&request->position);
    for (int row = 0; row < request->rows; ++row)
    {
        for (; scratch.column < request->columns; ++scratch.column)
        {
            int result = CreateSessionActorRecord(owner, request, scratch.column, row, scratch.referenceAngle);
            if (result != 0)
                if (result == 1) goto Sound;
        }
        scratch.column = 0;
    }
Sound:
    if (request->flags & 0x80) QueuePositionedSound(request->sound, request->position.x);
    return 0;
}
