#include "ActorPopupUpdate.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

float g_AnimationTimeScale;
namespace
{
ActorPopupDrawingOwner *owner;
unsigned char expected[sizeof(ActorPopupDrawingOwner)];
float scale;
float FloatBits(unsigned int bits)
{
    float value; memcpy(&value, &bits, 4); return value;
}
void Prepare(int index)
{
    memset(owner, 0xa5, sizeof(*owner));
    for (int i = 0; i < 13; ++i) owner->popups[i].active = 0;
    ActorInstructionPopup &popup = owner->popups[index];
    popup.active = 0x80;
    popup.position.x = FloatBits(0x7fc12345); popup.position.y = 10;
    popup.position.z = -0.0f;
    popup.time.previous = -999;
    popup.time.current = 40; popup.time.fraction = 0.125f;
    popup.time.scale = &scale;
    popup.time.flags = 0x12345678; // No implicit timer initialization.
    scale = g_AnimationTimeScale = 1;
}
void Check(int index, float y, int current, float fraction, unsigned char active,
    bool callback = false)
{
    memcpy(expected, owner, sizeof(expected));
    ActorInstructionPopup &result =
        reinterpret_cast<ActorPopupDrawingOwner *>(expected)->popups[index];
    result.position.y = y;
    result.time.previous = owner->popups[index].time.current;
    result.time.current = current; result.time.fraction = fraction;
    result.active = active;
    int returned = callback ? ActorPopupUpdateCallback(owner) : UpdateActorInstructionPopups(owner);
    assert(returned == 1 && !memcmp(expected, owner, sizeof(expected)));
}
}

int main()
{
    _set_abort_behavior(0, _CALL_REPORTFAULT);
    unsigned char *storage = static_cast<unsigned char *>(malloc(sizeof(*owner) + 32));
    assert(storage); memset(storage, 0x6b, sizeof(*owner) + 32);
    owner = reinterpret_cast<ActorPopupDrawingOwner *>(storage + 16);

    Prepare(12); g_AnimationTimeScale = 2;
    owner->popups[12].time.current = 7; owner->popups[12].time.fraction = 100.25f;
    Check(12, 9, 8, 101.25f, 0x80);

    Prepare(10); scale = 0.5f; owner->popups[10].time.fraction = 3.75f;
    Check(10, 9.5f, 4, 4.25f, 0x80, true);
    Prepare(11); scale = 0.99f; Check(11, 9.5f, 1, 1.115f, 0x80);
    Prepare(0); scale = 1.01f; Check(0, 9.5f, 1, 1.135f, 0x80);
    Prepare(0); scale = FloatBits(0x3f7d70a5);
    Check(0, 9.5f, 41, 1.125f, 0x80);
    Prepare(0); scale = FloatBits(0x3f8147ad);
    Check(0, 9.5f, 41, 1.125f, 0x80);

    Prepare(1); scale = 0; owner->popups[1].time.current = 50;
    owner->popups[1].time.fraction = 3.75f;
    Check(1, 9.5f, 3, 3.75f, 0x80);
    Prepare(2); scale = -0.5f; g_AnimationTimeScale = -2;
    owner->popups[2].time.current = -50; owner->popups[2].time.fraction = 0.25f;
    Check(2, 11, 0, -0.25f, 0x80);

    Prepare(3); owner->popups[3].time.current = 59;
    owner->popups[3].time.fraction = 59;
    Check(3, 9.5f, 60, 60, 0x80, true);
    Check(3, 9, 61, 61, 0, true);
    memcpy(expected, owner, sizeof(expected));
    assert(UpdateActorInstructionPopups(owner) == 1);
    assert(!memcmp(expected, owner, sizeof(expected)));

    Prepare(4); owner->popups[4].time.current = INT_MAX;
    owner->popups[4].time.fraction = 0;
    Check(4, 9.5f, INT_MIN, 1, 0x80);

    // The Y update must precede the timer's scale read.
    Prepare(5); owner->popups[5].position.y = 1.5f;
    owner->popups[5].time.scale = &owner->popups[5].position.y;
    Check(5, 1, 41, 1.125f, 0x80);

    Prepare(0); memcpy(expected, owner, sizeof(expected));
    for (int i = 0; i < 13; ++i)
    {
        owner->popups[i].active = 1;
        owner->popups[i].position.y = static_cast<float>(i);
        owner->popups[i].time.previous = -5; owner->popups[i].time.current = i;
        owner->popups[i].time.fraction = static_cast<float>(i);
        owner->popups[i].time.scale = &scale;
    }
    memcpy(expected, owner, sizeof(expected));
    for (int i = 0; i < 13; ++i)
    {
        ActorInstructionPopup &result = reinterpret_cast<ActorPopupDrawingOwner *>(expected)->popups[i];
        result.position.y = static_cast<float>(i) - 0.5f;
        result.time.previous = i; result.time.current = i + 1;
        result.time.fraction = static_cast<float>(i + 1);
    }
    assert(ActorPopupUpdateCallback(owner) == 1 && !memcmp(expected, owner, sizeof(expected)));
    for (int i = 0; i < 16; ++i)
        assert(storage[i] == 0x6b && storage[16 + sizeof(*owner) + i] == 0x6b);
    free(storage);
    puts("Actor popup update source examples passed");
    return 0;
}
