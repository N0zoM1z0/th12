#include "ScoreRecordingWorkspace.hpp"
#include "ScoreRecordingFile.hpp"
#include "ReplayPayloadChecksum.hpp"
#include "ByteCipher.hpp"
#include "Archive.hpp"
#include <stdlib.h>
#include <string.h>

int __stdcall ReadScoreRecordingWorkspace(ScoreRecordingWorkspaceView *self)
{
    if (self->header)
    {
        StoredScoreFileHeaderView *file =
            static_cast<StoredScoreFileHeaderView *>(self->header);
        if (file->signature == 0x31324854 && file->version == 2)
        {
            const int packedBytes = file->packedBytes;
            ScatterXorBlocks(reinterpret_cast<unsigned char *>(file) + sizeof(*file),
                packedBytes, 0xac, 0x35, 16, packedBytes);
            file = static_cast<StoredScoreFileHeaderView *>(self->header);
            unsigned char *packed = reinterpret_cast<unsigned char *>(file) + sizeof(*file);
            const int allocationBytes = static_cast<int>(static_cast<unsigned int>(file->decodedBytes) * 4u);
            unsigned char *decoded = static_cast<unsigned char *>(malloc(allocationBytes));
            file = static_cast<StoredScoreFileHeaderView *>(self->header);
            self->payload = decoded;
            DecompressArchiveData(file->decodedBytes, packed, file->packedBytes, decoded);
            int remaining = static_cast<StoredScoreFileHeaderView *>(self->header)->decodedBytes;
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
                const unsigned int chunkBytes = chunk->bytes;
                remaining -= chunkBytes;
                if (remaining < 0)
                    return 0;
                chunk = reinterpret_cast<StoredScoreChunkHeaderView *>(
                    reinterpret_cast<unsigned char *>(chunk) + chunkBytes);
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
