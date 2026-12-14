#include "AnimationDocumentMap.hpp"
#include "FileSystem.hpp"
#include "ResourceFile.hpp"
#include <stdio.h>
#include <string.h>

void __stdcall LoadAnimationDocumentMap(AnimationDocumentView *file, const char *path)
{
    unsigned int size;
    char filename[260];
    sprintf(filename, g_AnimationPathFormat, path);
    char *extension = filename + strlen(filename);
    extension[-3] = 'm';
    extension[-2] = 'a';
    extension[-1] = 'p';

    if (FileExists(filename))
    {
        file->extraStorage = LoadResourceFile(filename, &size, 1);
        for (int i = 0; i < file->scriptCount + file->spriteCount; ++i)
        {
            unsigned int *map = static_cast<unsigned int *>(file->extraStorage);
            map[i] += reinterpret_cast<unsigned int>(map);
        }
    }
    else
        file->extraStorage = 0;
}
