#include "ReplayUserBlock.hpp"
#include <assert.h>
#include <string.h>

int main()
{
    struct Guarded
    {
        unsigned int before;
        ReplayUserBlockHeaderView header;
        unsigned int after;
    } state, expected;
    for (unsigned int pattern = 0; pattern < 256; ++pattern)
    {
        memset(&state, pattern, sizeof(state));
        state.header.size = pattern * 17;
        state.header.type = static_cast<unsigned char>(pattern ^ 0x55);
        memcpy(&expected, &state, sizeof(state));
        expected.header.signature = 0x52455355u;
        InitializeReplayUserBlockSignature(&state.header);
        assert(memcmp(&expected, &state, sizeof(state)) == 0);
    }
    return 0;
}
