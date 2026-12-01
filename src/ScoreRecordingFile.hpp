#pragma once
#include "ReplayCompression.hpp"
#include <stddef.h>

struct StoredScoreFileHeaderView
{
    unsigned int signature, fileBytes;
    unsigned short version, unknown00a;
    unsigned int unknown00c;
    int packedBytes, decodedBytes;
};
struct StoredScoreChunkHeaderView
{
    unsigned short signature, version;
    unsigned int checksum, bytes;
};
typedef char StoredScoreFileLayout[(
    sizeof(StoredScoreFileHeaderView) == 0x18 &&
    offsetof(StoredScoreFileHeaderView, version) == 8 &&
    offsetof(StoredScoreFileHeaderView, packedBytes) == 0x10 &&
    offsetof(StoredScoreFileHeaderView, decodedBytes) == 0x14 &&
    sizeof(StoredScoreChunkHeaderView) == 0x0c) ? 1 : -1];
