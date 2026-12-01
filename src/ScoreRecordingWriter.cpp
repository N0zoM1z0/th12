#include "ScoreRecordingWorkspace.hpp"
#include "ScoreRecordingFile.hpp"
#include "ReplayPayloadChecksum.hpp"
#include "ByteCipher.hpp"
#include "SharedFile.hpp"
#include "ErrorLog.hpp"
#include <stdlib.h>
#include <string.h>

extern const char g_StoredScoreFilename[], g_StoredScoreWriteError[];

int __cdecl SaveReplayRecording()
{
    ScoreRecordingWorkspaceView *self =
        static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace);
    if (!self->header)
        return -1;

    unsigned char *scratch = static_cast<unsigned char *>(malloc(0x200000));
    *reinterpret_cast<StoredScoreFileHeaderView *>(scratch) =
        *static_cast<StoredScoreFileHeaderView *>(self->header);
    unsigned int appendOffset = sizeof(StoredScoreFileHeaderView);
    for (unsigned int index = 0; index < 7; ++index)
    {
        StoredCharacterRecordView *record = &self->records[index];
        if (record->signature == 0x5243)
        {
            record->unknown00c = index;
            record->unknown004 = reinterpret_cast<ReplayPayloadChecksumView *>(record)->
                SumPayloadBytes(sizeof(*record));
            memcpy(scratch + appendOffset, record, sizeof(*record));
            appendOffset += sizeof(*record);
        }
    }
    unsigned int checksum = 0;
    const unsigned char *metadataBytes =
        reinterpret_cast<const unsigned char *>(&self->metadata);
    for (unsigned int index = 8; index < sizeof(self->metadata); ++index)
        checksum += metadataBytes[index];
    self->metadata.unknown004 = checksum;
    *reinterpret_cast<StoredScoreMetadataView *>(scratch + appendOffset) = self->metadata;
    static_cast<StoredScoreFileHeaderView *>(self->header)->decodedBytes =
        appendOffset + sizeof(self->metadata) - sizeof(StoredScoreFileHeaderView);
    unsigned char *packed = CompressReplayData(scratch + sizeof(StoredScoreFileHeaderView),
        static_cast<StoredScoreFileHeaderView *>(self->header)->decodedBytes,
        &static_cast<StoredScoreFileHeaderView *>(self->header)->packedBytes);
    static_cast<StoredScoreFileHeaderView *>(self->header)->fileBytes =
        static_cast<StoredScoreFileHeaderView *>(self->header)->packedBytes +
        sizeof(StoredScoreFileHeaderView);
    GatherXorBlocks(packed,
        static_cast<StoredScoreFileHeaderView *>(self->header)->packedBytes,
        0xac, 0x35, 16,
        static_cast<StoredScoreFileHeaderView *>(self->header)->packedBytes);
    if (OpenSharedFileForWrite(g_StoredScoreFilename) != 0)
    {
        AppendErrorLog(&g_RuntimeLog, g_StoredScoreWriteError);
        if (packed)
            free(packed);
        free(scratch);
        return -1;
    }
    WriteSharedFile(self->header, sizeof(StoredScoreFileHeaderView));
    WriteSharedFile(packed,
        static_cast<StoredScoreFileHeaderView *>(self->header)->packedBytes);
    CloseSharedFile();
    if (packed)
        free(packed);
    free(scratch);
    return 0;
}
