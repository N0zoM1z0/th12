#include "HintData.hpp"
#include "ResourceFile.hpp"
#include "SecondaryEffectList.hpp"
#include <new>

// Preserve the real independent loader and list services as well as the
// complete Hint owner. No diagnostic anchors substitute these providers.
extern "C" int __stdcall HintDataLoadingProbe(int operation, HintOwnerView *owner,
    const char *filename, int primaryOnly, HintDataView *entry,
    unsigned int *size, int fromDisk, SecondaryEffectNodeView *head, SecondaryEffectNodeView *node)
{
    if (operation == 1)
        return reinterpret_cast<int>(new (entry) HintDataView);
    if (operation == 2) { ClearHintLists(owner); return 0; }
    if (operation == 3) return reinterpret_cast<int>(LoadResourceFile(filename, size, fromDisk));
    if (operation == 4) { AppendSecondaryEffectNode(head, node); return 0; }
    return LoadHintText(owner, filename, primaryOnly);
}
