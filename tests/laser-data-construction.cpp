#include "LaserDataConstruction.hpp"
#include <assert.h>
#include <new>
#include <stdlib.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;

int main()
{
    unsigned char *allocation = static_cast<unsigned char *>(malloc(sizeof(LaserDataInf) + 16));
    assert(allocation);
    memset(allocation, 0xa5, sizeof(LaserDataInf) + 16);
    LaserDataInf *object = new (allocation + 8) LaserDataInf;
    assert(reinterpret_cast<void **>(object)[0] == NULL);
    for (unsigned int i = 0; i < sizeof(LaserDataInf); ++i)
        if (i < 0x14 || i >= 0x28) assert(allocation[8 + i] == 0);
    for (int i = 0; i < 8; ++i)
        assert(allocation[i] == 0xa5 && allocation[8 + sizeof(LaserDataInf) + i] == 0xa5);
    assert(object->firstTime.previous == -1 && object->firstTime.current == 0);
    assert(object->firstTime.fraction == 0 && object->firstTime.flags == 1);
    assert(object->firstTime.scale == &g_AnimationTimeScale);

    LaserDataInf previous, next;
    object->previous = &previous; object->next = &next;
    previous.next = object; next.previous = object;
    object->transitionState = 7;
    assert(object->LaserDataInf::Unlink() == 0);
    assert(previous.next == &next && next.previous == &previous);
    assert(object->previous == &previous && object->next == &next && object->transitionState == 7);
    object->next = NULL; previous.next = object;
    assert(object->LaserDataInf::Unlink() == 0 && previous.next == NULL);
    free(allocation);
    return 0;
}
