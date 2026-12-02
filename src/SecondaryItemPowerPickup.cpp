#include "SecondaryItemPowerPickup.hpp"
#include "SessionLowerCleanup.hpp"
#include "SecondaryInstructionUi.hpp"
#include "SoundEffectEnqueue.hpp"

void SecondaryItemView::ApplyPowerPickup()
{
    SecondaryItemPowerSettingsView *settings =
        reinterpret_cast<SecondaryItemPowerSettingsView *>(&g_SessionSettings);
    if (settings->power >= settings->powerLimit)
    {
        settings->score = static_cast<int>(static_cast<unsigned int>(settings->score) + 1u);
        if (settings->score >= 1000000000) settings->score = 999999999;
        PublishActorInstructionPopup(100, &position, 0xffffffffu);
        return;
    }
    if (AdjustSessionSettingValue(&g_SessionSettings, 1))
    {
        RefreshSecondaryReferenceEmitters(g_SecondaryActorReferences);
        PublishActorInstructionPopup(-1, &position, 0xffffff40u);
        QueuePositionedSound(13, position.x);
        settings->adjustment = static_cast<int>(
            static_cast<unsigned int>(settings->adjustment) + 12u);
        if (settings->adjustment > 1024) settings->adjustment = 1024;
        else if (settings->adjustment < -1024) settings->adjustment = -1024;
    }
}
