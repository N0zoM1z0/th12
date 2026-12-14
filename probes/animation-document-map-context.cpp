#include "AnimationDocumentMap.hpp"
#include "ResourceFile.hpp"

// Preserve the independently used, general resource loader contract.
extern "C" void *__stdcall AnimationDocumentMapProbe(int operation,
    AnimationDocumentView *file, const char *path, unsigned int *size, int fromDisk)
{
    if (operation)
        return LoadResourceFile(path, size, fromDisk);
    LoadAnimationDocumentMap(file, path);
    return file->extraStorage;
}
