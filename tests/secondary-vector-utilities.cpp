#include "SecondaryVectorUtilities.hpp"
#include <assert.h>
#include <string.h>

int main()
{
    const unsigned int words[3] = {0x80000000u, 0x7fa12345u, 0xff800000u};
    struct GuardedVector { unsigned int before; CameraVector vector; unsigned int after; };
    GuardedVector source, result;
    memset(&source, 0x5a, sizeof(source));
    memset(&result, 0xa5, sizeof(result));
    memcpy(&source.vector, words, sizeof(words));
    CopyCameraVector(&result.vector, &source.vector);
    assert(!memcmp(&result.vector, words, sizeof(words)));
    assert(!memcmp(&source.vector, words, sizeof(words)));
    assert(result.before == 0xa5a5a5a5u && result.after == 0xa5a5a5a5u);
    CopyCameraVector(&result.vector, &result.vector);
    assert(!memcmp(&result.vector, words, sizeof(words)));

    const unsigned int inputs[] = {0, 0x80000000u, 0x3fa00000u, 0xbfa00000u,
        0x7f800000u, 0xff800000u, 0x7fc12345u, 0xffc12345u, 0x80000001u};
    for (unsigned int i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i)
    {
        float input, output;
        memcpy(&input, &inputs[i], sizeof(input));
        output = AbsoluteSecondaryFloat(input);
        unsigned int bits;
        memcpy(&bits, &output, sizeof(bits));
        assert(bits == (inputs[i] & 0x7fffffffu));
    }
    return 0;
}
