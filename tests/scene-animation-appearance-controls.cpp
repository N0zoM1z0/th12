#include "SceneAnimationAppearanceControls.hpp"
#include "SceneAnimationVm.hpp"
#include <assert.h>
#include <stdio.h>
#include <string.h>

namespace
{
struct Storage
{
    unsigned int before;
    union VmStorage { unsigned int align; unsigned char bytes[sizeof(SceneAnimationVmView)]; } vm;
    unsigned int after;
};
SceneAnimationAppearanceView *View(Storage &storage)
{
    return reinterpret_cast<SceneAnimationAppearanceView *>(storage.vm.bytes);
}
}

int main()
{
    const unsigned int colors[] = {0, 0xffffffffu, 0x80000000u, 0x12345678u, 0xaabbccddu};
    const unsigned char alphas[] = {0, 1, 127, 128, 254, 255};
    unsigned int cases = 0;
    for (unsigned int i = 0; i < sizeof(colors)/sizeof(*colors); ++i)
        for (unsigned int j = 0; j < sizeof(alphas)/sizeof(*alphas); ++j)
        {
            Storage actual, expected;
            memset(&actual, 0xa5, sizeof(actual));
            View(actual)->color.value = colors[i];
            memcpy(&expected, &actual, sizeof(actual));
            View(expected)->color.value = (colors[i] & 0x00ffffffu) |
                (static_cast<unsigned int>(alphas[j]) << 24);
            View(actual)->SetAlpha(alphas[j]);
            assert(!memcmp(&actual, &expected, sizeof(actual)));
            ++cases;
            View(expected)->color.value = colors[i];
            View(actual)->SetColor(colors[i]);
            assert(!memcmp(&actual, &expected, sizeof(actual)));
            ++cases;
        }

    AnimationSpriteView sprites[2];
    AnimationSpriteView *pointers[] = {0, sprites, sprites+1};
    for (unsigned int i = 0; i < sizeof(pointers)/sizeof(*pointers); ++i)
    {
        Storage actual, expected;
        memset(&actual, 0x5a, sizeof(actual));
        View(actual)->sprite = pointers[i];
        memcpy(&expected, &actual, sizeof(actual));
        assert(GetSceneAnimationSprite(View(actual)) == pointers[i]);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
        ++cases;
    }

    const unsigned int words[] = {0, 0x80000000u, 0x3f800000u,
        0xc0200000u, 0x7fc12345u, 0xffc23456u, 0x7f800000u,
        0xff800000u, 0x00000001u};
    const unsigned int flags[] = {0, 8, 0x80000000u, 0xffffffffu};
    for (unsigned int i = 0; i < sizeof(words)/sizeof(*words); ++i)
        for (unsigned int j = 0; j < sizeof(words)/sizeof(*words); ++j)
            for (unsigned int k = 0; k < sizeof(flags)/sizeof(*flags); ++k)
            {
                Storage actual, expected;
                memset(&actual, 0x96, sizeof(actual));
                View(actual)->flags = flags[k];
                memcpy(&expected, &actual, sizeof(actual));
                View(expected)->flags |= 8u;
                memcpy(&View(expected)->width, words+i, sizeof(float));
                memcpy(&View(expected)->height, words+j, sizeof(float));
                float width, height;
                memcpy(&width, words+i, sizeof(width));
                memcpy(&height, words+j, sizeof(height));
                SetSceneAnimationDimensions(View(actual), width, height);
                assert(!memcmp(&actual, &expected, sizeof(actual)));
                ++cases;
            }
    printf("Scene animation appearance controls passed (%u cases)\n", cases);
    return 0;
}
