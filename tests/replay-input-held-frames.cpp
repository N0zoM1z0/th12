#include "ReplayInputHeldFrames.hpp"
#include <assert.h>
#include <string.h>

int main()
{
    struct Guarded
    {
        unsigned int before;
        ReplayInputRepeatView input;
        unsigned int after;
    } state, expected;
    memset(&state, 0x5a, sizeof(state));
    for (unsigned int index = 0; index < 32; ++index)
        state.input.heldFrames[index] = 0xabc00000u + index;
    for (unsigned int index = 0; index < 32; ++index)
    {
        state.input.current = 1u << index;
        memcpy(&expected, &state, sizeof(state));
        assert(GetReplayInputHeldFrames(&state.input, index) == 0xabc00000u + index);
        assert(memcmp(&state, &expected, sizeof(state)) == 0);
        state.input.current = ~(1u << index);
        memcpy(&expected, &state, sizeof(state));
        assert(GetReplayInputHeldFrames(&state.input, index) == 999u);
        assert(memcmp(&state, &expected, sizeof(state)) == 0);
    }
    return 0;
}
