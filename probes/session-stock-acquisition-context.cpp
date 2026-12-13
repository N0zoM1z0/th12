// Variable logical inputs retain all four owners. Never run this anchor image.
#include "RuntimeSessionLifetime.hpp"
#include "SoundEffectEnqueue.hpp"
#include "SessionHostEvents.hpp"

void GrantSessionLife(SessionSettingsPrefixView *settings);
void AddSessionLifeFragments(SessionSettingsPrefixView *settings, int amount);
void GrantSessionBomb(SessionSettingsPrefixView *settings);
void AddSessionBombFragments(SessionSettingsPrefixView *settings);

extern "C" int __stdcall SessionHostEventsProbe(int operation, void *self,
    int code, int value, const CameraVector *position, unsigned int flags);

extern "C" void __stdcall SessionStockAcquisitionProbe(
    SessionSettingsPrefixView *settings, int amount, int operation,
    SessionHostStorageView *host, int code, int value,
    const CameraVector *position, unsigned int flags)
{
    switch (operation)
    {
    case 0: GrantSessionLife(settings); break;
    case 1: AddSessionLifeFragments(settings, amount); break;
    case 2: GrantSessionBomb(settings); break;
    case 3: AddSessionBombFragments(settings); break;
    case 4: QueueMenuSound(code, amount); break;
    default: SessionHostEventsProbe(operation - 5, host, code, value, position, flags); break;
    }
}
