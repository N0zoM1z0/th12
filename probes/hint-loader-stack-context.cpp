#include "HintData.hpp"

// Independent ordinary-COFF caller of the actual stack-argument loader.
// It keeps the native public contract without replacing the loader body.
int __cdecl CallHintTextLoader(HintOwnerView *owner, const char *filename, int primaryOnly)
{
    return LoadHintText(owner, filename, primaryOnly);
}
