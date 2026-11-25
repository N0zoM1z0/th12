#include "AnimationDocument.hpp"

// Compile-only dynamic caller. BeginLoad is reached through its actual
// native cache-acquisition caller rather than a forced private ABI.
extern "C" AnimationDocumentView *__stdcall AnimationDocumentAcquireProbe(
    int slot, const char *filename)
{
    return AcquireAnimationDocument(slot, filename);
}
