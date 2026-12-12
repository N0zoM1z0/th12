#include "SessionReferencesDrawing.hpp"
#include "SecondaryReferenceState.hpp"

// Real caller plus independent reference/position inputs.
extern "C" int __stdcall ReferenceRefreshUpdateProbe(int operation,
    SessionReferencesLifetimePrefixView *owner, SecondaryReferenceStateView *state,
    const CameraVector *position)
{
    if (operation == 0) return UpdateSessionReferences(owner);
    if (operation == 1) SetSecondaryReferenceRefreshFlags(state);
    else QuantizeSecondaryReferencePosition(position);
    return 0;
}
