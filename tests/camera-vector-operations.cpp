#include "CameraVectorOperations.hpp"
#include <assert.h>
#include <float.h>
#include <string.h>

static unsigned int Bits(float value)
{
    unsigned int bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

int main()
{
    const CameraVector a = {3.0f, -4.0f, 5.0f};
    const CameraVector b = {-1.0f, 2.0f, 8.0f};
    CameraVector result;
    assert(AddCameraVectors(&result, &a, &b) == &result);
    assert(result.x == 2 && result.y == -2 && result.z == 13);
    CameraVector alias = a;
    assert(AddCameraVectors(&alias, &alias, &b) == &alias);
    assert(memcmp(&result, &alias, sizeof(result)) == 0);
    alias = b;
    AddCameraVectors(&alias, &a, &alias);
    assert(memcmp(&result, &alias, sizeof(result)) == 0);
    alias = a;
    AccumulateCameraVector(&alias, &b);
    assert(memcmp(&result, &alias, sizeof(result)) == 0);
    alias = a;
    AccumulateCameraVector(&alias, &alias);
    assert(alias.x == 6 && alias.y == -8 && alias.z == 10);

    // Division rounds the reciprocal once, then multiplies each component.
    const float divisors[] = {3.0f, -7.0f, 0.5f, 1.0f};
    for (unsigned int i = 0; i < sizeof(divisors) / sizeof(divisors[0]); ++i)
    {
        volatile float reciprocal = 1.0f / divisors[i];
        assert(DivideCameraVector(&result, &a, divisors[i]) == &result);
        assert(Bits(result.x) == Bits(a.x * reciprocal));
        assert(Bits(result.y) == Bits(a.y * reciprocal));
        assert(Bits(result.z) == Bits(a.z * reciprocal));
        alias = a;
        DivideCameraVector(&alias, &alias, divisors[i]);
        assert(memcmp(&result, &alias, sizeof(result)) == 0);
    }
    struct Guarded { unsigned int before; CameraVector vector; unsigned int after; } guarded;
    guarded.before = 0x11223344; guarded.after = 0x55667788;
    SetCameraVectorComponents(&guarded.vector, -0.0f, -4.0f, 5.0f);
    assert(Bits(guarded.vector.x) == 0x80000000 && guarded.vector.y == -4 && guarded.vector.z == 5);
    MultiplyCameraVectorInPlace(&guarded.vector, -2.0f);
    assert(Bits(guarded.vector.x) == 0 && guarded.vector.y == 8 && guarded.vector.z == -10);
    assert(guarded.before == 0x11223344 && guarded.after == 0x55667788);
    assert(CameraVectorLengthSquared(&a) == 50.0f);
    const CameraVector large = {4097.0f, 1.0f, 1.0f};
    assert(CameraVectorLengthSquared(&large) == 16785412.0f);
    assert(a.x == 3 && a.y == -4 && a.z == 5);
    return 0;
}
