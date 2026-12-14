#include "AnimationVmExecutionControls.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    const size_t bytes = sizeof(SceneAnimationVmView);
    unsigned char *storage = static_cast<unsigned char *>(malloc(bytes));
    unsigned char *expected = static_cast<unsigned char *>(malloc(bytes));
    assert(storage && expected);
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(storage);
    SceneAnimationVmView *want = reinterpret_cast<SceneAnimationVmView *>(expected);
    const unsigned int patterns[] = {0, 0xffffffffu, 0x12345678u, 0x80000101u};
    for (unsigned int p = 0; p < sizeof(patterns) / sizeof(patterns[0]); ++p)
    {
        for (unsigned int mode = 0; mode < 8; ++mode)
        {
            memset(storage, 0xa5, bytes);
            vm->flags.value = (patterns[p] & ~0xe0u) | (mode << 5);
            memcpy(expected, storage, bytes);
            want->flags.value &= ~1u;
            ClearAnimationVmExecutionBit(vm);
            assert(memcmp(storage, expected, bytes) == 0);
            ClearAnimationVmExecutionBit(vm);
            assert(memcmp(storage, expected, bytes) == 0);
            want->flags.value = (want->flags.value & ~0xe0u) | 0x20u;
            SetAnimationVmModeOne(vm);
            assert(memcmp(storage, expected, bytes) == 0);
            SetAnimationVmModeOne(vm);
            assert(memcmp(storage, expected, bytes) == 0);
        }
    }
    free(expected); free(storage);
    return 0;
}
