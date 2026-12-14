#pragma once
#include "ReplayInputPlayback.hpp"

struct ReplaySlotDiskHeaderView
{
    unsigned int signature;
    unsigned short version;
    unsigned char unknown006[0x0c-6];
    unsigned int userBlockOffset;
    unsigned char unknown010[0x1c-0x10];
    unsigned int packedSize,unpackedSize;
};
struct ReplaySlotStageHeaderView
{
    short index;
    unsigned short unknown002;
    int recordCount;
    unsigned int dataBytes;
    unsigned char unknown00c[0xa0-0x0c];
};
struct ReplaySlotReaderFieldsView
{
    unsigned char unknown000[0x18];
    ReplaySlotDiskHeaderView *metadata;
    unsigned char *payload;
    unsigned char unknown020[0xa8-0x20];
    ReplayPlaybackCursorView cursors[8];
    unsigned char *unpackedBuffer;
    unsigned char unknown1cc[0x1e0-0x1cc];
    char filename[256];
};
typedef char ReplaySlotReaderLayout[(sizeof(ReplaySlotDiskHeaderView)==0x24 &&
    offsetof(ReplaySlotDiskHeaderView,userBlockOffset)==0x0c &&
    sizeof(ReplaySlotStageHeaderView)==0xa0 &&
    sizeof(ReplaySlotReaderFieldsView)==sizeof(ReplaySessionView) &&
    offsetof(ReplaySlotReaderFieldsView,unpackedBuffer)==0x1c8 &&
    offsetof(ReplaySlotReaderFieldsView,filename)==0x1e0)?1:-1];
extern const char g_ReplaySlotDiskPath[];
int __stdcall ReadReplayMenuSlot(ReplaySessionView *replay,const char *filename);
