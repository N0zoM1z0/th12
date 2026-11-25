#include "SecondaryProgramExtension.hpp"
#include "AnimationDocument.hpp"
#include "ErrorLog.hpp"
#include <string.h>

namespace
{
struct SecondaryExtensionHeader
{
    unsigned int magic, count;
};
}

int SecondaryProgramWithExtensions::ProcessExtension(void *data)
{
    SecondaryExtensionHeader *header = static_cast<SecondaryExtensionHeader *>(data);
    if (header->magic != 0x4d494e41)
        return 0;
    char *name = reinterpret_cast<char *>(header + 1);
    for (unsigned int index = 0; index < header->count; ++index)
    {
        AnimationDocumentView *document = AcquireAnimationDocument(index + 8, name);
        reinterpret_cast<AnimationDocumentView **>(
            reinterpret_cast<unsigned char *>(g_SecondaryMaster) + 0x44)[index] = document;
        if (!document)
        {
            AppendLog(&g_RuntimeLog.buffer, g_SecondaryAnimationLoadError);
            return -1;
        }
        name += strlen(name) + 1;
    }
    if (static_cast<int>(name - static_cast<char *>(data)) % 4)
        name += 4 - static_cast<int>(name - static_cast<char *>(data)) % 4;
    header = reinterpret_cast<SecondaryExtensionHeader *>(name);
    if (header->magic == 0x494c4345)
    {
        name += sizeof(SecondaryExtensionHeader);
        for (unsigned int index = 0; index < header->count; ++index)
        {
            LoadFile(name);
            name += strlen(name) + 1;
        }
    }
    return 0;
}
