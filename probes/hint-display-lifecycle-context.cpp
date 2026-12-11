#include "HintDisplayLifecycle.hpp"
#include "HintDataSaving.hpp"
#include "ChainRegistration.hpp"
#include "AnimationVmBindings.hpp"
#include "SharedFile.hpp"
#include <new>

// Preserve independent real services and both deletion contracts. This
// diagnostic image is not an executable game.
extern "C" int __stdcall HintDisplayLifecycleProbe(int operation, HintDisplayOwnerView *owner,
    ChainElement *element, ChainManagerView *manager, int priority, const char *path,
    int primaryOnly, const void *bytes, unsigned int size)
{
    switch (operation)
    {
    case 0: return reinterpret_cast<int>(CreateHintDisplayOwner());
    case 1: return InitializeHintDisplayOwner(owner);
    case 2: DestroyHintDisplayOwner(owner); return 0;
    case 3: return reinterpret_cast<int>(DestroyAndFreeHintDisplayOwner(owner));
    case 4: DeleteHintDisplayOwner(owner); return 0;
    case 5: return reinterpret_cast<int>(new (owner) HintDisplayOwnerView);
    case 6: return AddToUpdateChain(element, priority);
    case 7: return AddToDrawChain(element, priority);
    case 8: UnregisterChainElement(manager, element); return 0;
    case 9: return LoadHintText(reinterpret_cast<HintOwnerView *>(owner), path, primaryOnly);
    case 10: return SaveHintText(reinterpret_cast<HintOwnerView *>(owner));
    case 11: return OpenSharedFileForWrite(path);
    case 12: return WriteSharedFile(bytes, size);
    default: ClearHintLists(reinterpret_cast<HintOwnerView *>(owner)); return 0;
    }
}
