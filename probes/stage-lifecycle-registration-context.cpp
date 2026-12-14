#include "StageSceneStorage.hpp"
#include "ChainRegistration.hpp"
#include "ResourceFile.hpp"

// Retain the full ordinary registration and resource-loading contracts
// alongside the Stage factory, without assigning private argument registers.
extern "C" void *__stdcall StageLifecycleRegistrationProbe(int operation,
    const char *filename, ChainElement *element, int priority,
    unsigned int *size, int mode)
{
    if (operation == 1)
    {
        AddToUpdateChain(element, priority);
        return element;
    }
    if (operation == 2)
    {
        AddToDrawChain(element, priority);
        return element;
    }
    if (operation == 3)
        return LoadResourceFile(filename, size, mode);
    return CreateStageSceneStorage(filename);
}
