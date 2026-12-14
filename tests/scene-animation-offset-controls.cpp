#include "SceneAnimationOffsetControls.hpp"
#include <assert.h>
#include <string.h>

namespace
{
typedef void (__stdcall *OffsetSetter)(SceneAnimationVmView *, float);
const OffsetSetter setters[] = {SetSceneAnimationOffsetX, SetSceneAnimationOffsetY};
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
    const unsigned int flags[] = {0, 4, 8, 0x80000000u, 0xffffffffu};
    for (unsigned int i = 0; i < sizeof(words)/sizeof(words[0]); ++i)
        for (unsigned int j = 0; j < sizeof(flags)/sizeof(flags[0]); ++j)
            for (unsigned int axis = 0; axis < 2; ++axis)
            {
                Storage actual, expected;
                memset(&actual, 0xa5, sizeof(actual));
                SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(actual.vm.bytes);
                vm->flags.value = flags[j];
                memcpy(&expected, &actual, sizeof(actual));
                float value;
                memcpy(&value, &words[i], sizeof(value));
                memcpy(expected.vm.bytes + offsetof(SceneAnimationVmView, offset) +
                    axis * sizeof(float), &words[i], sizeof(value));
                setters[axis](vm, value);
                assert(!memcmp(&actual, &expected, sizeof(actual)));
            }
    return 0;
}
