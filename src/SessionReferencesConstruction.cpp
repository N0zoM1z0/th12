#include "SessionReferencesLifetime.hpp"
#include <string.h>

SessionReferencesLifetimePrefixView::SessionReferencesLifetimePrefixView()
{
    memset(this, 0, sizeof(*this));
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(this);
}
