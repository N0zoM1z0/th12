#include "RuntimeMainLoop.hpp"
#include "ReplaySettingsSnapshot.hpp"
#include "ResourceFile.hpp"
#include "WholeFile.hpp"
#include "ErrorLog.hpp"
#include "MainWindow.hpp"
#include <stdlib.h>
#include <string.h>

namespace
{
struct RuntimeConfigurationFields
{
    unsigned char unknown000[0x1c8];
    ReplaySettingsSnapshotView snapshot;
    unsigned char unknown204[0x57c-0x204];
    int refreshOverride;
};
typedef char RuntimeConfigurationLayout[(offsetof(RuntimeConfigurationFields,snapshot)==0x1c8 &&
    offsetof(RuntimeConfigurationFields,refreshOverride)==0x57c)?1:-1];
}

int __stdcall LoadRuntimeConfiguration(MainRuntimeView *runtime)
{
    RuntimeConfigurationFields &global = *reinterpret_cast<RuntimeConfigurationFields *>(&g_MainRuntime);
    ReplaySettingsSnapshotView &configuration = global.snapshot;
    configuration.Initialize();
    unsigned int size;
    unsigned char *bytes = LoadResourceFile("th12.cfg", &size, 1);
    if (!bytes)
    {
        AppendLog(&g_RuntimeLog.buffer, "\203R\203\223\203t\203B\203O\203f\201[\203^\202\252\214\251\202\302\202\251\202\347\202\310\202\242\202\314\202\305\217\211\212\372\211\273\202\265\202\334\202\265\202\275\r\n");
    }
    else
    {
        // The native copy precedes the file-length and version checks.
        memcpy(&configuration, bytes, sizeof(configuration));
        free(bytes);
        if (configuration.value1a < 2 && configuration.value1b < 3 && configuration.value1c < 2 &&
            configuration.value1d < 4 && configuration.value1e < 3 && configuration.value1f < 3 &&
            configuration.value00 == 0x120001 && size == sizeof(configuration))
        {
            memcpy(&g_JoystickBindings, &configuration.bindings, sizeof(g_JoystickBindings));
            goto configured;
        }
        AppendLog(&g_RuntimeLog.buffer, "\203R\203\223\203t\203B\203O\203f\201[\203^\202\252\210\331\217\355\202\305\202\265\202\275\202\314\202\305\215\304\217\211\212\372\211\273\202\265\202\334\202\265\202\275\r\n");
    }
    configuration.Initialize();
configured:
    RuntimeConfigurationFields &self = *reinterpret_cast<RuntimeConfigurationFields *>(runtime);
    self.refreshOverride = 0;
    if (self.snapshot.flags38 & 4) AppendLog(&g_RuntimeLog.buffer, "\203t\203H\203O\202\314\216g\227p\202\360\227}\220\247\202\265\202\334\202\267\r\n");
    if (self.snapshot.flags38 & 1) AppendLog(&g_RuntimeLog.buffer, "16Bit \202\314\203e\203N\203X\203`\203\203\202\314\216g\227p\202\360\213\255\220\247\202\265\202\334\202\267\r\n");
    if (reinterpret_cast<WindowRuntimeView *>(runtime)->windowed) AppendLog(&g_RuntimeLog.buffer, "\203E\203B\203\223\203h\203E\203\202\201[\203h\202\305\213N\223\256\202\265\202\334\202\267\r\n");
    if (self.snapshot.flags38 & 2) AppendLog(&g_RuntimeLog.buffer, "\203\212\203t\203@\203\214\203\223\203X\203\211\203X\203^\203\211\203C\203U\202\360\213\255\220\247\202\265\202\334\202\267\r\n");
    if (self.snapshot.flags38 & 8) AppendLog(&g_RuntimeLog.buffer, "\203p\203b\203h\201A\203L\201[\203{\201[\203h\202\314\223\374\227\315\202\311 DirectInput \202\360\216g\227p\202\265\202\334\202\271\202\361\r\n");
    if (self.snapshot.flags38 & 0x10) AppendLog(&g_RuntimeLog.buffer, "\202a\202f\202l\202\360\203\201\203\202\203\212\202\311\223\307\202\335\215\236\202\335\202\334\202\267\r\n");
    if (self.snapshot.flags38 & 0x20)
    {
        AppendLog(&g_RuntimeLog.buffer, "\220\202\222\274\223\257\212\372\202\360\216\346\202\350\202\334\202\271\202\361\r\n");
        global.refreshOverride = 1;
    }
    if (self.snapshot.flags38 & 0x40) AppendLog(&g_RuntimeLog.buffer, "\225\266\216\232\225`\211\346\202\314\212\302\213\253\202\360\216\251\223\256\214\237\217o\202\265\202\334\202\271\202\361\r\n");
    if (WriteWholeFile("th12.cfg", &configuration, sizeof(configuration)) != 0)
    {
        AppendErrorLog(&g_RuntimeLog, "\203t\203@\203C\203\213\202\252\217\221\202\253\217o\202\271\202\334\202\271\202\361 %s\r\n", "th12.cfg");
        AppendErrorLog(&g_RuntimeLog, "\203t\203H\203\213\203_\202\252\217\221\215\236\202\335\213\326\216~\221\256\220\253\202\311\202\310\202\301\202\304\202\242\202\351\202\251\201A\203f\203B\203X\203N\202\252\202\242\202\301\202\317\202\242\202\242\202\301\202\317\202\242\202\311\202\310\202\301\202\304\202\334\202\271\202\361\202\251\201H\r\n");
        return -1;
    }
    return 0;
}
