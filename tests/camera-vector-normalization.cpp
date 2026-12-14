#include "CameraVectorNormalization.hpp"
#include <Windows.h>
#include <assert.h>
#include <string.h>

namespace
{
typedef CameraVector *(WINAPI *NormalizeFunction)(CameraVector *, const CameraVector *);
NormalizeFunction NativeNormalize()
{
    static HMODULE module = LoadLibraryA("d3dx9_40.dll");
    assert(module);
    static NormalizeFunction normalize = reinterpret_cast<NormalizeFunction>(
        GetProcAddress(module, "D3DXVec3Normalize"));
    assert(normalize);
    return normalize;
}
struct GuardedVector { unsigned int before; CameraVector value; unsigned int after; };

void Check(const CameraVector &input, float factor)
{
    CameraVector expected;
    NativeNormalize()(&expected, &input);
    expected.x *= factor;
    expected.y *= factor;
    expected.z *= factor;
    GuardedVector source, result;
    memset(&source, 0x5a, sizeof(source));
    memset(&result, 0xa5, sizeof(result));
    source.value = input;
    NormalizeAndScaleCameraVector(&result.value, &source.value, factor);
    assert(!memcmp(&expected, &result.value, sizeof(expected)));
    assert(!memcmp(&source.value, &input, sizeof(input)));
    assert(source.before == 0x5a5a5a5au && source.after == 0x5a5a5a5au);
    assert(result.before == 0xa5a5a5a5u && result.after == 0xa5a5a5a5u);
    NormalizeAndScaleCameraVector(&source.value, &source.value, factor);
    assert(!memcmp(&source.value, &expected, sizeof(expected)));
    assert(source.before == 0x5a5a5a5au && source.after == 0x5a5a5a5au);
    float z = GetCameraVectorZ(&result.value);
    assert(!memcmp(&z, &expected.z, sizeof(z)));
}
}

// Exercise the actual runtime service, not an independent normalization approximation.
extern "C" CameraVector *WINAPI D3DXVec3Normalize(CameraVector *result, const CameraVector *source)
{
    return NativeNormalize()(result, source);
}

int main()
{
    const CameraVector inputs[] = {{3,4,12}, {-8,2,-3}, {0,0,0}, {-0.0f, 1, -0.0f},
        {1.0f/128, -1.0f/32, 2.0f/32}};
    const float factors[] = {1, -3.5f, 0, -0.0f, 100, 0.125f};
    for (unsigned int i = 0; i < sizeof(inputs)/sizeof(inputs[0]); ++i)
        for (unsigned int j = 0; j < sizeof(factors)/sizeof(factors[0]); ++j)
            Check(inputs[i], factors[j]);
    CameraVector vector = {0,0,0};
    const unsigned int words[] = {0x80000000u,0x7fc12345u,0x3f800000u};
    for (unsigned int i=0; i<sizeof(words)/sizeof(words[0]); ++i)
    {
        memcpy(&vector.z, &words[i], 4);
        float z = GetCameraVectorZ(&vector);
        assert(!memcmp(&z, &words[i], 4));
    }
    return 0;
}
