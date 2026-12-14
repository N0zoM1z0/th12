#include "SceneAnimationRotationControls.hpp"
#include <assert.h>
#include <string.h>

namespace
{
typedef void (__stdcall *RotationSetter)(SceneAnimationVmView *, float);
const RotationSetter setters[] = {SetSceneAnimationRotationX,
    SetSceneAnimationRotationY, SetSceneAnimationRotationZ};
struct Storage
{
    unsigned int before;
    union VmStorage { unsigned int align; unsigned char bytes[sizeof(SceneAnimationVmView)]; } vm;
    unsigned int after;
};
}

int main()
{
    const unsigned int words[] = {0, 0x80000000u, 0x3f800000u,
        0xc0200000u, 0x7fc12345u, 0xffc23456u, 0x7f800000u,
        0xff800000u, 0x00000001u};
    const unsigned int flags[] = {0, 4, 0x80000000u, 0xffffffffu, 0x12345670u};
    for (unsigned int i = 0; i < sizeof(words)/sizeof(words[0]); ++i)
        for (unsigned int j = 0; j < sizeof(flags)/sizeof(flags[0]); ++j)
            for (unsigned int axis = 0; axis < 3; ++axis)
            {
                Storage actual, expected;
                memset(&actual, 0xa5, sizeof(actual));
                SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(actual.vm.bytes);
                vm->flags.value = flags[j];
                memcpy(&expected, &actual, sizeof(actual));
                SceneAnimationVmView *want = reinterpret_cast<SceneAnimationVmView *>(expected.vm.bytes);
                float value;
                memcpy(&value, &words[i], sizeof(value));
                want->flags.value |= 4u;
                // The native x87 load/store preserves the selected quiet-NaN payloads.
                memcpy(expected.vm.bytes + offsetof(SceneAnimationVmView, rotation) +
                    axis * sizeof(float), &words[i], sizeof(value));
                setters[axis](vm, value);
                assert(!memcmp(&actual, &expected, sizeof(actual)));
            }
    return 0;
}
