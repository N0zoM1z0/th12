#include "RuntimeSessionLifetime.hpp"
#include "SecondaryItemUpdate.hpp"

namespace
{
struct DialogueItemUpdateView
{
    unsigned char unknown000[0x60];
    unsigned int flags;
};
}

int __fastcall SessionRetainedPoolUpdateCallback(void *pool)
{
    SecondaryDialogueSessionView *session = g_SecondaryDialogueSession;
    if (session)
    {
        unsigned int flags = reinterpret_cast<const DialogueItemUpdateView *>(session)->flags;
        unsigned int lowPauseBits = flags | (flags >> 2);
        if (lowPauseBits & 1)
            return 1;
        if (flags & 0x400)
            return 1;
    }
    return UpdateSecondaryItemPool(static_cast<SecondaryItemPoolView *>(pool));
}
