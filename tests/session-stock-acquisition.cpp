#include "RuntimeSessionScore.hpp"
#include "SessionHostEvents.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

void GrantSessionBomb(SessionSettingsPrefixView *);
void AddSessionBombFragments(SessionSettingsPrefixView *);

void *g_SessionOwner43e4;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];

namespace
{
RuntimeSessionScoreSettingsView globalSettings, localSettings;
SessionHostStorageView *host;
int notifications, expectedActive, expectedFragments, expectedSoundCount;

int &Stock(RuntimeSessionScoreSettingsView &settings)
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&settings) + 0x60);
}
int &Fragments(RuntimeSessionScoreSettingsView &settings)
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&settings) + 0x64);
}
void __fastcall Notify(AnimationEventVmView *vm, int event)
{
    int index = notifications % 8;
    assert(vm == reinterpret_cast<AnimationEventVmView *>(&host->secondaryVms[index]));
    assert(event == (index < expectedActive ? 2 : index == expectedActive ? expectedFragments + 7 : 3));
    assert(g_SoundManagerQueue.effects.counts[0] == expectedSoundCount);
    ++notifications;
}
void Reset(int bombs, int fragments, int globalBombs, int globalFragments, int soundCount)
{
    memset(&globalSettings, 0, sizeof(globalSettings));
    memset(&localSettings, 0, sizeof(localSettings));
    memset(host, 0, sizeof(*host));
    memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
    for (int i = 0; i < 12; ++i) g_SoundManagerQueue.effects.ids[i] = -1;
    for (int i = 0; i < 8; ++i) host->secondaryVms[i].callback = Notify;
    Stock(localSettings) = bombs;
    Fragments(localSettings) = fragments;
    Stock(globalSettings) = expectedActive = globalBombs;
    Fragments(globalSettings) = expectedFragments = globalFragments;
    g_SessionOwner43e4 = host;
    g_SoundEffectEnqueueDescriptors[48].enqueueValue = 37;
    expectedSoundCount = soundCount;
    notifications = 0;
}
void Check(int bombs, int fragments, int refreshes)
{
    assert(Stock(localSettings) == bombs && Fragments(localSettings) == fragments);
    assert(Stock(globalSettings) == expectedActive && Fragments(globalSettings) == expectedFragments);
    assert(notifications == 8 * refreshes);
    assert(g_SoundManagerQueue.effects.counts[0] == expectedSoundCount);
    assert(g_SoundManagerQueue.effects.ids[0] == (expectedSoundCount ? 48 : -1));
    if (expectedSoundCount)
    {
        SoundEffectRuntimeView *effects = reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988);
        assert(effects[48].unknown004 == 37);
        assert(g_SoundManagerQueue.effects.pans[0][0] == 0);
    }
}
}

SessionSettingsPrefixView *GetRuntimeScoreSettings()
{
    return reinterpret_cast<SessionSettingsPrefixView *>(&globalSettings);
}

void __stdcall DispatchSessionHostEvent(SessionHostStorageView *, int, int)
{
    assert(false); // Bomb awards have no life-award event.
}

int main()
{
    host = static_cast<SessionHostStorageView *>(calloc(1, sizeof(*host)));
    assert(host);
    SessionSettingsPrefixView *settings = reinterpret_cast<SessionSettingsPrefixView *>(&localSettings);
    Reset(3, 2, 1, 4, 1);
    GrantSessionBomb(settings); Check(4, 2, 1);
    Reset(9, 2, 3, 1, 0);
    GrantSessionBomb(settings); Check(9, 2, 1);
    Reset(2, 1, 4, 2, 0);
    AddSessionBombFragments(settings); Check(2, 3, 1);
    Reset(8, 4, 2, 3, 1);
    AddSessionBombFragments(settings); Check(9, 0, 2);
    Reset(9, 4, 5, 1, 0);
    AddSessionBombFragments(settings); Check(9, 0, 0);
    Reset(2, 7, 1, 4, 1);
    AddSessionBombFragments(settings); Check(3, 0, 2);
    free(host);
    return 0;
}
