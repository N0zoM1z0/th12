#include "SecondaryProgramFile.hpp"
#include "ResourceFile.hpp"
#include <string.h>

int SecondaryProgramWithExtensions::LoadFile(const char *filename)
{
    g_SecondaryProgramFilename[0] = 0;
    strcat(g_SecondaryProgramFilename, filename);
    void *data = LoadResourceFile(g_SecondaryProgramFilename, 0, 0);
    int result = SecondaryProgramView::Install(data);
    return result < 0 ? -1 : 0;
}
