#include "ReplayUserBlock.hpp"

void __stdcall InitializeReplayUserBlockSignature(ReplayUserBlockHeaderView *header)
{
    header->signature = 0x52455355u; // USER
}
