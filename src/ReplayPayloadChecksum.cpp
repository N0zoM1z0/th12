#include "ReplayPayloadChecksum.hpp"

unsigned int ReplayPayloadChecksumView::SumPayloadBytes(int length)
{
    unsigned int sum = 0;
    for (int i = 0; i < length - 8; ++i)
        sum += bytes[i];
    return sum;
}
