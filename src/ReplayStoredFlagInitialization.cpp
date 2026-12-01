#include "GameplaySceneLifetime.hpp"
#include <string.h>

namespace
{
struct ReplayStoredFlagCell
{
    unsigned char unknown000, flag, unknown002[6];
};
struct ReplayStoredFlagRecord
{
    unsigned char unknown000[0x5b0];
    ReplayStoredFlagCell cells[4][6];
    unsigned char unknown670[0x45f4 - 0x670];
};
struct ReplayStoredFlagFields
{
    ReplayStoredFlagRecord records[6];
    unsigned char unknown1a3b8[0x1e9ca - 0x1a3b8];
    unsigned char initialFlags[16];
};
typedef char ReplayStoredFlagLayout[(
    sizeof(ReplayStoredFlagCell) == 8 &&
    sizeof(ReplayStoredFlagRecord) == 0x45f4 &&
    offsetof(ReplayStoredFlagRecord, cells) + offsetof(ReplayStoredFlagCell, flag) == 0x5b1 &&
    offsetof(ReplayStoredFlagFields, initialFlags) == 0x1e9ca) ? 1 : -1];
}

void __cdecl InitializeReplayStoredFlags()
{
    ReplayStoredFlagFields *self = reinterpret_cast<ReplayStoredFlagFields *>(g_ReplayRecordingWorkspace);
    memset(self->initialFlags, 0x11, sizeof(self->initialFlags));
    for (int record = 0; record < 6; ++record)
        for (int group = 0; group < 4; ++group)
            for (int cell = 0; cell < 6; ++cell)
                self->records[record].cells[group][cell].flag = 1;
}
