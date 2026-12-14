#include "SecondaryActorRecordTransforms.hpp"
#include "SessionActorEmission.hpp"

// Keep the real record-control caller of positioned sound in the graph.
// A normal object retains the state hook's observed stacked entry.
extern "C" int __stdcall SecondaryRecordTransformsProbe(int operation,
    SecondaryActorConstructionState *state, SessionActorFileRecordView *record)
{
    if (operation == 1)
    {
        UpdateSessionActorRecordControls(record);
        return 0;
    }
    return TransformSecondaryRecordsInMesh(state);
}
