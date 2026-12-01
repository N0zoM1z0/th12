#include "ScoreRecordingWorkspace.hpp"
#include "ReplayPayloadChecksum.hpp"
#include "ByteCipher.hpp"
#include "Archive.hpp"
#include <stdlib.h>
#include <string.h>

namespace
{
struct StoredScoreFileHeaderView
{
    unsigned int signature, unknown004;
    unsigned short version, unknown00a;
    unsigned int unknown00c;
    int packedBytes, decodedBytes;
};
struct StoredScoreChunkHeaderView
{
    unsigned short signature, version;
    unsigned int checksum, bytes;
};
typedef char StoredScoreReaderLayout[(
    sizeof(StoredScoreFileHeaderView) == 0x18 &&
    offsetof(StoredScoreFileHeaderView, version) == 8 &&
    offsetof(StoredScoreFileHeaderView, packedBytes) == 0x10 &&
    offsetof(StoredScoreFileHeaderView, decodedBytes) == 0x14 &&
    sizeof(StoredScoreChunkHeaderView) == 0x0c) ? 1 : -1];
}

int __stdcall ReadScoreRecordingWorkspace(ScoreRecordingWorkspaceView *self)
{
    if (self->header)
    {
        StoredScoreFileHeaderView *file =
            static_cast<StoredScoreFileHeaderView *>(self->header);
        if (file->signature == 0x31324854 && file->version == 2)
        {
            ScatterXorBlocks(static_cast<unsigned char *>(self->header) + sizeof(*file),
                file->packedBytes, 0xac, 0x35, 16, file->packedBytes);
            unsigned char *packed =
                static_cast<unsigned char *>(self->header) + sizeof(*file);
            self->payload = malloc(
                static_cast<StoredScoreFileHeaderView *>(self->header)->decodedBytes * 4);
            DecompressArchiveData(
                static_cast<StoredScoreFileHeaderView *>(self->header)->decodedBytes,
                packed,
                static_cast<StoredScoreFileHeaderView *>(self->header)->packedBytes,
                static_cast<unsigned char *>(self->payload));
            int remaining =
                static_cast<StoredScoreFileHeaderView *>(self->header)->decodedBytes;
            StoredScoreChunkHeaderView *chunk =
                static_cast<StoredScoreChunkHeaderView *>(self->payload);
            while (remaining > 0)
            {
                if (chunk->signature == 0x5243)
                {
                    if (chunk->version == 2 &&
                        reinterpret_cast<ReplayPayloadChecksumView *>(chunk)->
                            SumPayloadBytes(sizeof(StoredCharacterRecordView)) == chunk->checksum &&
                        chunk->bytes == sizeof(StoredCharacterRecordView))
                    {
                        StoredCharacterRecordView *record =
                            reinterpret_cast<StoredCharacterRecordView *>(chunk);
                        memcpy(&self->records[record->unknown00c], record, sizeof(*record));
                    }
                }
                else if (chunk->signature == 0x5453)
                {
                    if (chunk->version == 2 &&
                        reinterpret_cast<ReplayPayloadChecksumView *>(chunk)->
                            SumPayloadBytes(sizeof(StoredScoreMetadataView)) == chunk->checksum &&
                        chunk->bytes == sizeof(StoredScoreMetadataView))
                        self->metadata = *reinterpret_cast<StoredScoreMetadataView *>(chunk);
                }
                else
                    return 0;
                remaining -= chunk->bytes;
                if (remaining < 0)
                    return 0;
                chunk = reinterpret_cast<StoredScoreChunkHeaderView *>(
                    reinterpret_cast<unsigned char *>(chunk) + chunk->bytes);
            }
            return 0;
        }
        free(self->header);
        self->header = 0;
    }
    self->header = malloc(sizeof(StoredScoreFileHeaderView));
    memset(self->header, 0, sizeof(StoredScoreFileHeaderView));
    static_cast<StoredScoreFileHeaderView *>(self->header)->signature = 0x31324854;
    static_cast<StoredScoreFileHeaderView *>(self->header)->version = 2;
    static_cast<StoredScoreFileHeaderView *>(self->header)->unknown00c = 0x100;
    return 0;
}
