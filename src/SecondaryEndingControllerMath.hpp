#pragma once
#include "SecondaryEndingController.hpp"

// Inline parts of the controller, not separately attributed native owners.
namespace SecondaryEndingControllerMath
{
inline SecondaryEndingItemFields &Item(SecondaryItemView *item)
{
    return *reinterpret_cast<SecondaryEndingItemFields *>(item->unknown9c8);
}
inline int Product(int first, int second)
{
    return static_cast<int>(static_cast<unsigned int>(first) * static_cast<unsigned int>(second));
}
__forceinline float Factor(int mode, const float &value)
{
    if (mode == 2)
        return static_cast<float>(value >= 1.0f ? 8.0 : value >= 0.5f ? 6.0 : 2.0 + value * 4.0 * 2.0);
    return static_cast<float>(value >= 1.0f ? 4.0 : value >= 0.5f ? 3.0 : 2.0 + value * 2.0);
}
__forceinline void Notify(SecondaryEndingControllerView *self, SecondaryItemView *item, bool includeFirst)
{
    const CameraVector &position = self->actor->state.world.position;
    self->notificationPosition.x = static_cast<float>(position.x + 32.0 + 192.0);
    self->notificationPosition.y = static_cast<float>(position.y + 16.0);
    self->notificationPosition.z = position.z;
    self->notificationFactor = Item(item).factor;
    self->notificationDuration = 120;
    SecondaryEndingControllerSettings *settings =
        reinterpret_cast<SecondaryEndingControllerSettings *>(&g_SessionSettings);
    int quotient = settings->score / 100;
    int unit = 10;
    int base = quotient - quotient % unit;
    if (includeFirst)
    {
        int first = Product(self->firstCount, base);
        int amount = static_cast<int>(static_cast<double>(first) * Item(item).factor);
        self->notificationAmount = static_cast<int>(static_cast<unsigned int>(amount) +
            static_cast<unsigned int>(Product(self->secondCount, base)));
    }
    else
        self->notificationAmount = static_cast<int>(
            static_cast<double>(Product(self->secondCount, base)) * Item(item).factor);
}
}
