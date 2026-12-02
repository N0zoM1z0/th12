#include "SessionReferencesDrawing.hpp"

int __fastcall SessionReferencesUpdateCallback(void *context)
{
    return UpdateSessionReferences(static_cast<SessionReferencesLifetimePrefixView *>(context));
}
