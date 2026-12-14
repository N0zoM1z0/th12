#include "SecondaryActorStateTrackingFlags.hpp"
#include "SecondaryActorConstruction.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    SecondaryActorConstructionState *state = static_cast<SecondaryActorConstructionState *>(malloc(sizeof(*state)));
    SecondaryActorConstructionState *expected = static_cast<SecondaryActorConstructionState *>(malloc(sizeof(*expected)));
    assert(state && expected);
    const unsigned int excluded = 0x06000021u;
    for (unsigned int bit = 0; bit < 32; ++bit)
    {
        memset(state, 0xa5, sizeof(*state));
        state->flags = 1u << bit;
        memcpy(expected, state, sizeof(*state));
        assert(SecondaryActorStateHasTrackingExclusionFlags(state) == ((state->flags & excluded) != 0));
        assert(!memcmp(state, expected, sizeof(*state)));
    }
    const unsigned int patterns[] = {0, ~excluded, excluded, 0xffffffffu, 0x80000020u};
    for (unsigned int i = 0; i < sizeof(patterns)/sizeof(patterns[0]); ++i)
    {
        state->flags = patterns[i];
        memcpy(expected, state, sizeof(*state));
        assert(SecondaryActorStateHasTrackingExclusionFlags(state) == ((patterns[i] & excluded) != 0));
        assert(!memcmp(state, expected, sizeof(*state)));
    }
    free(expected); free(state);
    return 0;
}
