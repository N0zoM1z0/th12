#include "SessionReferenceControl.hpp"
#include "SessionLowerCleanup.hpp"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

void *g_SessionOwner43c4;
SecondaryActorReferencesView *g_SecondaryActorReferences;

int main()
{
    SessionVmOwner43c4View *bomb = static_cast<SessionVmOwner43c4View *>(calloc(1, sizeof(*bomb)));
    assert(bomb);
    g_SessionOwner43c4 = bomb;
    const int gates[] = {0, 1, -1, INT_MIN, INT_MAX};
    for (unsigned int i = 0; i < sizeof(gates) / sizeof(gates[0]); ++i)
    {
        bomb->selectionGate = gates[i];
        assert(HasSessionBombSelectionGate() == (gates[i] != 0));
        assert(bomb->selectionGate == gates[i]);
    }
    free(bomb);

    const size_t bytes = sizeof(SessionReferenceMovementScaleView) + 8;
    unsigned char *memory = static_cast<unsigned char *>(malloc(bytes));
    unsigned char *expected = static_cast<unsigned char *>(malloc(bytes));
    assert(memory && expected);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(memory);
    const unsigned int values[] = {0, 0x80000000u, 0x3f000000u, 0xbf800000u, 0x7f800000u, 0x7fc12345u};
    for (unsigned int i = 0; i < sizeof(values) / sizeof(values[0]); ++i)
    {
        float scale;
        memcpy(&scale, &values[i], sizeof(scale));
        memset(memory, 0xa5, bytes);
        memcpy(expected, memory, bytes);
        memcpy(expected + offsetof(SessionReferenceMovementScaleView, movementScale), &values[i], sizeof(scale));
        SetSecondaryReferenceMovementScale(scale);
        assert(memcmp(memory, expected, bytes) == 0);
    }
    free(memory);
    free(expected);
    return 0;
}
