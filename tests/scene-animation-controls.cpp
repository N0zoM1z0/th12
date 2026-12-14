#include "SceneAnimationControls.hpp"
#include <assert.h>
#include <string.h>

int main()
{
    union Storage { unsigned int align; unsigned char bytes[sizeof(SceneAnimationVmView)]; };
    Storage actual, expected;
    SceneAnimationInstructionView *vm = reinterpret_cast<SceneAnimationInstructionView *>(actual.bytes);
    const float values[] = {0.0f, -0.0f, -2.5f, 1.0f, 123.5f};
    const unsigned int flags[] = {0, 8, 0x80000000u, 0xffffffffu, 0x12345670u};
    for (unsigned int i = 0; i < sizeof(values)/sizeof(values[0]); ++i)
    {
        memset(actual.bytes, 0x5a, sizeof(actual));
        vm->flags.value = flags[i];
        memcpy(expected.bytes, actual.bytes, sizeof(actual));
        SceneAnimationVmView *want = reinterpret_cast<SceneAnimationVmView *>(expected.bytes);
        want->flags.value |= 8u;
        want->scaleX = values[i];
        SetSceneAnimationScaleX(vm, values[i]);
        assert(!memcmp(actual.bytes, expected.bytes, sizeof(actual)));
        want->scaleY = values[i];
        SetSceneAnimationScaleY(vm, values[i]);
        assert(!memcmp(actual.bytes, expected.bytes, sizeof(actual)));
    }
    unsigned char instruction = 0;
    vm->instruction = NULL;
    memcpy(expected.bytes, actual.bytes, sizeof(actual));
    assert(vm->HasInstruction() == 0);
    assert(!memcmp(actual.bytes, expected.bytes, sizeof(actual)));
    vm->instruction = &instruction;
    memcpy(expected.bytes, actual.bytes, sizeof(actual));
    assert(vm->HasInstruction() == 1);
    assert(!memcmp(actual.bytes, expected.bytes, sizeof(actual)));
    return 0;
}
