#include "SecondaryActorRecordEmissionHook.hpp"
#include "SessionActorEmissionDispatch.hpp"

extern "C" int __stdcall SecondaryActorRecordEmissionHookProbe(int operation,
    SecondaryActorConstructionState *state, const SessionActorEmissionRequest *request,
    SessionActorFilesStorageView *owner, int column, int row, float angle)
{
    switch (operation)
    {
    case 0: return EmitSecondaryRecordsFromMatchingActors(state);
    case 1: return EmitSessionActorRecords(request);
    default: return CreateSessionActorRecord(owner, request, column, row, angle);
    }
}
