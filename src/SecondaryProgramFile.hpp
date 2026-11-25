#pragma once
#include "SecondaryScriptCore.hpp"

// Only the reviewed base prefix and file-load member are maintained here.
// The native derived extension implementation and concrete allocation are open.
struct SecondaryProgramWithExtensions : SecondaryProgramView
{
    virtual int ProcessExtension(void *data);
    virtual int LoadFile(const char *filename);
};

extern char g_SecondaryProgramFilename[];
