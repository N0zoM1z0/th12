#pragma once
#include <stddef.h>

// The USER trailers following the compressed replay stream share this prefix.
// The standalone native initializer writes only the signature.
struct ReplayUserBlockHeaderView
{
    unsigned int signature, size;
    unsigned char type, reserved[3];
};
typedef char ReplayUserBlockHeaderLayout[(sizeof(ReplayUserBlockHeaderView) == 12 &&
    offsetof(ReplayUserBlockHeaderView, size) == 4 &&
    offsetof(ReplayUserBlockHeaderView, type) == 8) ? 1 : -1];

void __stdcall InitializeReplayUserBlockSignature(ReplayUserBlockHeaderView *header);
