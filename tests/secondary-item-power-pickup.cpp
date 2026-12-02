#include "SecondaryItemPowerPickup.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionHostEvents.hpp"
#include "SecondaryInstructionUi.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" { SecondaryItemPowerSettingsView FixtureSettingsStorage; }
SecondaryActorReferencesView *g_SecondaryActorReferences;
void *g_SessionOwner43e4;
float g_AnimationTimeScale = 1.0f;

namespace
{
SecondaryItemView item;
SecondaryActorReferencesView firstReferences, secondReferences;
int phase, scoreExpected, soundAdjustment;
bool fullPower, callbacks;

void Reset(int power, int limit, int step, int adjustment, int score)
{
    // Physical-view fixture with real embedded VM construction, not the
    // original item-pool constructor or an original-game frame.
    memset(&item, 0, sizeof(item));
    item.position.x = 3; item.position.y = 4; item.position.z = 5;
    memset(&FixtureSettingsStorage, 0, sizeof(FixtureSettingsStorage));
    FixtureSettingsStorage.highScore = 777;
    FixtureSettingsStorage.score = score;
    FixtureSettingsStorage.power = power;
    FixtureSettingsStorage.powerLimit = limit;
    FixtureSettingsStorage.step = step;
    FixtureSettingsStorage.adjustment = adjustment;
    assert(reinterpret_cast<void *>(&g_SessionSettings) == &FixtureSettingsStorage);
    g_SecondaryActorReferences = &firstReferences;
    phase = 0; callbacks = false; fullPower = power >= limit;
}

void FullScore(int score, int result, int power)
{
    Reset(power, 100, 10, 17, score); scoreExpected = result;
    item.ApplyPowerPickup();
    assert(phase == 1 && FixtureSettingsStorage.score == result);
    assert(FixtureSettingsStorage.power == power && FixtureSettingsStorage.adjustment == 17);
    assert(FixtureSettingsStorage.highScore == 777);
}

void Crossing(int power, int step, int adjustment, int result)
{
    Reset(power, 100, step, adjustment, 321);
    item.ApplyPowerPickup();
    assert(phase == 3 && FixtureSettingsStorage.power == power + 1);
    assert(FixtureSettingsStorage.adjustment == result && FixtureSettingsStorage.score == 321);
    assert(FixtureSettingsStorage.highScore == 777);
}
}

// Explicit reference/popup/sound boundaries. The actual pickup and actual
// settings helper are linked below; the diagnostic anchor image is never run.
void __stdcall RefreshSecondaryReferenceEmitters(SecondaryActorReferencesView *owner)
{
    assert(!fullPower && phase == 0 && owner == &firstReferences);
    ++phase;
    if (callbacks)
    {
        g_SecondaryActorReferences = &secondReferences;
        item.position.x = 11;
    }
}

void __stdcall PublishActorInstructionPopup(int value, const CameraVector *position,
    unsigned int marker)
{
    assert(position == &item.position);
    if (fullPower)
    {
        assert(phase == 0 && value == 100 && marker == 0xffffffffu);
        assert(FixtureSettingsStorage.score == scoreExpected);
    }
    else
    {
        assert(phase == 1 && value == -1 && marker == 0xffffff40u);
        assert(position->x == (callbacks ? 11.0f : 3.0f));
        if (callbacks) item.position.x = 23;
    }
    ++phase;
}

void __stdcall QueuePositionedSound(int sound, float horizontalOffset)
{
    assert(!fullPower && phase == 2 && sound == 13);
    assert(horizontalOffset == (callbacks ? 23.0f : 3.0f));
    ++phase;
    if (callbacks) FixtureSettingsStorage.adjustment = soundAdjustment;
}

void __stdcall DispatchSessionHostEvent(SessionHostStorageView *, int, int)
{
    // With the outer below-limit test and amount1, these single-threaded
    // examples never exceed the cap inside the actual settings helper.
    assert(!"unexpected cap notification");
}

int main()
{
    _set_abort_behavior(0, _CALL_REPORTFAULT);
    FullScore(41, 42, 100);
    FullScore(999999998, 999999999, 101);
    FullScore(999999999, 999999999, 100);
    FullScore(1000000000, 999999999, 100);
    FullScore(INT_MAX, INT_MIN, 100);
    FullScore(INT_MIN, INT_MIN + 1, 100);

    Reset(10, 100, 10, 77, 321);
    item.ApplyPowerPickup();
    assert(!phase && FixtureSettingsStorage.power == 11 && FixtureSettingsStorage.adjustment == 77);
    Reset(-1, 100, 10, 77, 321);
    item.ApplyPowerPickup();
    assert(!phase && !FixtureSettingsStorage.power && FixtureSettingsStorage.adjustment == 77);

    Crossing(9, 10, 0, 12);
    Crossing(-10, 10, 0, 12);
    Crossing(0, 1, 1012, 1024);
    Crossing(0, 1, 1013, 1024);
    Crossing(0, 1, -1040, -1024);
    Crossing(0, 1, -1036, -1024);
    Crossing(0, 1, INT_MAX, -1024);
    Crossing(0, 1, INT_MIN, -1024);

    Reset(9, 100, 10, -400, 321);
    callbacks = true; soundAdjustment = 1005;
    item.ApplyPowerPickup();
    assert(phase == 3 && g_SecondaryActorReferences == &secondReferences);
    assert(FixtureSettingsStorage.adjustment == 1017 && item.position.x == 23);
    puts("secondary item power pickup source examples passed");
    return 0;
}
