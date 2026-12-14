#include "ReplayMenuSlotRead.hpp"
#include "StageSceneLifecycle.hpp"
#include "FileSystem.hpp"
#include "SharedFile.hpp"
#include "ResourceFile.hpp"
#include "ByteCipher.hpp"
#include "Archive.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned char *__stdcall ReadSharedReplayBytes(unsigned int size);
int __cdecl CloseSharedReplayReader();

int __stdcall ReadReplayMenuSlot(ReplaySessionView *replay,const char *filename)
{
    ReplaySlotReaderFieldsView &self=*reinterpret_cast<ReplaySlotReaderFieldsView *>(replay);
    char path[256];
    unsigned int fileSize;
    unsigned char *packed;
    strcpy(self.filename,filename);
    if(!(g_StageResourceFlags&0x20u))
    {
        sprintf(path,g_ReplaySlotDiskPath,filename);
        if(!FileExists(path) || OpenSharedFileForRead(path))return -1;
        self.metadata=reinterpret_cast<ReplaySlotDiskHeaderView *>(ReadSharedReplayBytes(0x24));
        if(self.metadata->signature!=0x72323174u)
        {CloseSharedReplayReader();return -1;}
        if(self.metadata->version!=4)
        {CloseSharedReplayReader();return -1;}
        packed=ReadSharedReplayBytes(self.metadata->packedSize);
        CloseSharedReplayReader();
    }
    else
    {
        self.metadata=reinterpret_cast<ReplaySlotDiskHeaderView *>(LoadResourceFile(filename,&fileSize,0));
        packed=reinterpret_cast<unsigned char *>(self.metadata)+0x24;
    }
    const unsigned int unpackedSize = self.metadata->unpackedSize;
    unsigned char *unpacked = static_cast<unsigned char *>(malloc(unpackedSize));
    self.unpackedBuffer = unpacked;
    const unsigned int firstPackedSize = self.metadata->packedSize;
    ScatterXorBlocks(packed,firstPackedSize,0x5e,0xe1,0x800,firstPackedSize);
    const unsigned int secondPackedSize = self.metadata->packedSize;
    ScatterXorBlocks(packed,secondPackedSize,0x7d,0x3a,0x40,secondPackedSize);
    DecompressArchiveData(self.metadata->unpackedSize,packed,self.metadata->packedSize,self.unpackedBuffer);
    self.payload=self.unpackedBuffer;
    ReplaySlotStageHeaderView *stage=reinterpret_cast<ReplaySlotStageHeaderView *>(self.payload+0x70);
    for(int i=0;i<(*reinterpret_cast<int *>(self.payload+0x58)>=8?6:*reinterpret_cast<int *>(self.payload+0x58));++i)
    {
        self.cursors[stage->index].header=reinterpret_cast<ReplayPlaybackHeaderView *>(stage);
        self.cursors[stage->index].recordStart=reinterpret_cast<ReplayInputRecordView *>(reinterpret_cast<unsigned char *>(stage)+0xa0);
        self.cursors[stage->index].sampleStart=reinterpret_cast<unsigned char *>(self.cursors[stage->index].recordStart+stage->recordCount);
        stage=reinterpret_cast<ReplaySlotStageHeaderView *>(reinterpret_cast<unsigned char *>(stage)+0xa0+stage->dataBytes);
    }
    if(!(g_StageResourceFlags&0x20u) && packed)free(packed);
    return 0;
}
