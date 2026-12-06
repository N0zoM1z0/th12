#include "SessionActorEmission.hpp"
#include "SecondaryInstructionRecords.hpp"
#include "AnimationVmExecutionState.hpp"
#include "LaserAnimationDescriptors.hpp"
#include <assert.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <new>
#include <stdlib.h>
#include <string.h>

// Synthetic rows; canonical metadata/table capacities remain open.
LaserAnimationDescriptorView g_LaserAnimationDescriptors[2];

int main()
{
    _set_abort_behavior(0, _CALL_REPORTFAULT);
    union RequestStorage
    {
        double alignment;
        unsigned char bytes[sizeof(SessionActorEmissionRequest) + 16];
    } storage;
    memset(&storage, 0xa5, sizeof(storage));
    SessionActorEmissionRequest *request = new (storage.bytes + 8) SessionActorEmissionRequest;
    assert(reinterpret_cast<unsigned char *>(request) == storage.bytes + 8);
    assert(request->followupSound == -1);
    for (unsigned int i = 0; i < sizeof(SessionActorEmissionRequest); ++i)
        assert(storage.bytes[8 + i] == (i >= 0x208 && i < 0x20c ? 0xff : 0));
    for (unsigned int i = 0; i < 8; ++i)
        assert(storage.bytes[i] == 0xa5 && storage.bytes[8 + sizeof(*request) + i] == 0xa5);
    request->~SessionActorEmissionRequest();

    union InstructionRecordStorage
    {
        double alignment;
        unsigned char bytes[sizeof(ActorInstructionRecord208) + 16];
    } instructionStorage;
    memset(&instructionStorage, 0xa5, sizeof(instructionStorage));
    ActorInstructionRecord208 *instructionRecord =
        new (instructionStorage.bytes + 8) ActorInstructionRecord208;
    assert(instructionRecord->speed == 8.0f);
    unsigned int speedBits = 0x41000000;
    unsigned char speedBytes[4];
    memcpy(speedBytes, &speedBits, sizeof(speedBytes));
    for (unsigned int i = 0; i < sizeof(ActorInstructionRecord208); ++i)
    {
        unsigned char expected = i >= 0x2c && i < 0x30 ? speedBytes[i - 0x2c] : 0;
        assert(instructionStorage.bytes[8 + i] == expected);
    }
    for (unsigned int i = 0; i < 8; ++i)
        assert(instructionStorage.bytes[i] == 0xa5 &&
            instructionStorage.bytes[8 + sizeof(ActorInstructionRecord208) + i] == 0xa5);
    instructionRecord->~ActorInstructionRecord208();

    struct PairStorage { unsigned int before; SessionActorRecordPolarPair pair; unsigned int after; } pair;
    pair.before = 0x12345678; pair.after = 0x87654321;
    const float angles[] = {0.0f, -0.0f, 1.5707963705062866f, 3.1415927410125732f, -0.7853981852531433f};
    const float magnitudes[] = {0.0f, -0.0f, 1.0f, -8.0f};
    unsigned int control = _controlfp(0, 0);
    for (unsigned int i = 0; i < sizeof(angles) / sizeof(angles[0]); ++i)
    for (unsigned int j = 0; j < sizeof(magnitudes) / sizeof(magnitudes[0]); ++j)
    {
        pair.pair.SetPolar(angles[i], magnitudes[j]);
        double x = cos(static_cast<double>(angles[i])) * magnitudes[j];
        double y = sin(static_cast<double>(angles[i])) * magnitudes[j];
        assert(fabs(pair.pair.x - x) <= 1e-6 && fabs(pair.pair.y - y) <= 1e-6);
        if (pair.pair.x == 0) assert(_copysign(1.0, pair.pair.x) == _copysign(1.0, x));
        if (pair.pair.y == 0) assert(_copysign(1.0, pair.pair.y) == _copysign(1.0, y));
        assert(pair.before == 0x12345678 && pair.after == 0x87654321 && _controlfp(0, 0) == control);
    }

    AnimationVmExecutionView vm; memset(&vm, 0xa5, sizeof(vm));
    unsigned char record[0x9f8], original[sizeof(record)]; memset(record, 0x5a, sizeof(record));
    vm.unknown4b0 = reinterpret_cast<unsigned int>(record);
    for (int row = 0; row < 2; ++row)
    for (int variant = 0; variant < 3; ++variant)
    for (int sprite = 0; sprite < 3; ++sprite)
        g_LaserAnimationDescriptors[row].sprites[variant][sprite] = 1000 * row + 100 * variant + sprite + 1;
    AnimationVmExecutionView originalVm; memcpy(&originalVm, &vm, sizeof(vm));
    for (short descriptor = 0; descriptor < 2; ++descriptor)
    for (short variant = 0; variant < 3; ++variant)
    {
        *reinterpret_cast<short *>(record + 0x9f4) = descriptor;
        *reinterpret_cast<short *>(record + 0x9f6) = variant;
        memcpy(original, record, sizeof(record));
        for (int sprite = 0; sprite < 3; ++sprite)
            assert(SelectSessionActorRecordSprite(&vm, sprite) == 1000 * descriptor + 100 * variant + sprite + 1);
        assert(!memcmp(record, original, sizeof(record)) && !memcmp(&vm, &originalVm, sizeof(vm)));
    }
    // A negative first mapping returns the original int without reading a
    // variant mapping, even for extreme input/variant values.
    *reinterpret_cast<short *>(record + 0x9f4) = 1;
    *reinterpret_cast<short *>(record + 0x9f6) = SHRT_MIN;
    g_LaserAnimationDescriptors[1].sprites[0][0] = -1;
    memcpy(original, record, sizeof(record));
    assert(SelectSessionActorRecordSprite(&vm, INT_MIN) == INT_MIN);
    assert(SelectSessionActorRecordSprite(&vm, INT_MAX) == INT_MAX);
    assert(!memcmp(record, original, sizeof(record)) && !memcmp(&vm, &originalVm, sizeof(vm)));
    return 0;
}
