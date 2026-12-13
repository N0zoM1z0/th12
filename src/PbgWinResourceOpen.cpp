#include "PbgWinResourceMemoryFile.hpp"
#include <stdlib.h>
#include <string.h>

unsigned char PbgWinResourceMemoryFileView::OpenResource(const char *name, const char *)
{
    typedef void (__thiscall *Reset)(PbgWinResourceMemoryFileView *);
    reinterpret_cast<Reset>(vtable[1])(this);
    HRSRC resource = FindResourceA(0, name, RT_RCDATA);
    if (resource)
    {
        HGLOBAL loaded = LoadResource(0, resource);
        if (loaded)
        {
            void *data = LockResource(loaded);
            if (!data)
            {
                // The original frees the null lock result on this path.
                FreeResource(static_cast<HGLOBAL>(data));
                reinterpret_cast<Reset>(vtable[1])(this);
                return 1;
            }
            size = SizeofResource(0, resource);
            buffer = static_cast<unsigned char *>(malloc(size));
            if (buffer)
            {
                memcpy(buffer, data, size);
                cursor = buffer;
                FreeResource(loaded);
                return 1;
            }
        }
    }
    reinterpret_cast<Reset>(vtable[1])(this);
    // All native exits return one, even on missing or failed resources.
    return 1;
}
