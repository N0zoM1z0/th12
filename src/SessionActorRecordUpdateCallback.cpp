#include "SessionActorRecordUpdateCallback.hpp"
#include "RuntimeSessionLifetime.hpp"

namespace
{
struct ActorRecordUpdateDialogue
{
    unsigned char unknown000[0x60];
    unsigned int flags;
};
typedef char ActorRecordUpdateDialogueLayout[
    offsetof(ActorRecordUpdateDialogue, flags) == 0x60 ? 1 : -1];
}

int __fastcall SessionActorFilesUpdateCallback(void *context)
{
    const ActorRecordUpdateDialogue *dialogue =
        reinterpret_cast<const ActorRecordUpdateDialogue *>(g_SecondaryDialogueSession);
    if (dialogue)
    {
        unsigned int flags = dialogue->flags;
        if (((flags >> 2) | flags) & 1)
            return 1;
    }
    return UpdateSessionActorRecordPool(static_cast<SessionActorFilesStorageView *>(context));
}
