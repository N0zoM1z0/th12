#include "RuntimeSceneStartup.hpp"
#include "PbgResourceSession.hpp"
#include "Archive.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include <stdio.h>

namespace
{
struct RuntimeArchiveFields
{
    unsigned char unknown000[0x9a0];
    unsigned int versionSize;
    unsigned char *version;
};
typedef char RuntimeArchiveLayout[(offsetof(RuntimeArchiveFields,versionSize)==0x9a0 &&
    offsetof(RuntimeArchiveFields,version)==0x9a4)?1:-1];
}

int __cdecl OpenRuntimeGameArchive()
{
    char name[128];
    if (OpenPbgFileSession(reinterpret_cast<PbgResourceSessionView *>(&g_GameArchive), "th12.dat"))
    {
        sprintf(name, "th12_%.4x%c.ver", 0x100, 'b');
        unsigned int size;
        unsigned char *data = LoadResourceFile(name, &size, 0);
        RuntimeArchiveFields &runtime = *reinterpret_cast<RuntimeArchiveFields *>(&g_MainRuntime);
        runtime.version = data;
        runtime.versionSize = size;
        if (data) return 0;
        AppendErrorLog(&g_RuntimeLog, "error : \203f\201[\203^\202\314\203o\201[\203W\203\207\203\223\202\252\210\341\202\242\202\334\202\267\r\n");
    }
    else AppendErrorLog(&g_RuntimeLog, "error : \203f\201[\203^\203t\203@\203C\203\213\202\252\221\266\215\335\202\265\202\334\202\271\202\361\r\n");
    return -1;
}
