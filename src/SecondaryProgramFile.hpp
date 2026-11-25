#pragma once
#include "SecondaryScriptCore.hpp"

// Reviewed derived virtual interface and observed 1098h allocation. Original
// nominal class identity and production translation-unit organization are open.
struct SecondaryProgramWithExtensions : SecondaryProgramView
{
    SecondaryProgramWithExtensions() {}
    virtual int ProcessExtension(void *data);
    virtual int LoadFile(const char *filename);
};

typedef char SecondaryProgramDerivedSize[
    (sizeof(SecondaryProgramWithExtensions) == 0x1098) ? 1 : -1];

extern char g_SecondaryProgramFilename[];
