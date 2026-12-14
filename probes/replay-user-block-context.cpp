#include "ReplayUserBlock.hpp"
extern "C" void __stdcall ReplayUserBlockProbe(ReplayUserBlockHeaderView *header)
{
    InitializeReplayUserBlockSignature(header);
}
