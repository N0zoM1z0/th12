#include "HintDataSaving.hpp"
#include "SharedFile.hpp"

// Independent real writer inputs preserve the shared service contract.
extern "C" int __stdcall HintDataSavingProbe(int operation, HintOwnerView *owner,
    const char *path, const void *data, unsigned int size)
{
    if (operation == 1) return OpenSharedFileForWrite(path);
    if (operation == 2) return WriteSharedFile(data, size);
    return SaveHintText(owner);
}
