#pragma once
#include <stddef.h>

struct ReplayPayloadChecksumView
{
    unsigned char header[8];
    unsigned char bytes[1];
    unsigned int SumPayloadBytes(int length);
};
typedef char ReplayPayloadChecksumDataOffset[
    (offsetof(ReplayPayloadChecksumView, bytes) == 8) ? 1 : -1];
