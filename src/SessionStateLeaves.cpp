#include "SessionLowerCleanup.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionHostState.hpp"
#include "StageSceneLifecycle.hpp"

// Small session-state leaves with standard ABIs. Field views are physical.
struct SessionScoreFieldsView
{
    int highScore, score;
};
struct SessionHostScoreFieldsView
{
    unsigned char unknown0000[0x6cdc];
    int displayedScore;
};
struct SecondaryMasterSlotFieldsView
{
    unsigned char unknown000[0x1c];
    void *slots[8];
};

extern const char *g_SessionHostAssetTables[8][16];

// Damage/bomb consumer at 00436BA0: lower the meter, never below one step.
int __stdcall ReduceSessionSettingValue(int amount)
{
    SessionSettingValueFieldsView *self =
        reinterpret_cast<SessionSettingValueFieldsView *>(&g_SessionSettings);
    self->current -= amount;
    if (self->current < self->step)
        self->current = self->step;
    return 0;
}

// Score publication used by 00433BB0/00434900.
void __cdecl PublishSessionScore()
{
    SessionScoreFieldsView *settings = reinterpret_cast<SessionScoreFieldsView *>(&g_SessionSettings);
    SessionHostScoreFieldsView *host = static_cast<SessionHostScoreFieldsView *>(g_SessionOwner43e4);
    int score = settings->score;
    host->displayedScore = score;
    if (settings->highScore < score)
        settings->highScore = score;
}

// Stage advance from the host event switch (0041FCC0).
void __cdecl AdvanceSessionStageVariant()
{
    if (static_cast<int>(g_StageVariant) < 7)
        ++g_StageVariant;
    g_SessionHostAssetTable = g_SessionHostAssetTables[g_StageVariant];
}

// Any occupied master slot; caller 0044A2D0.
int __cdecl HasSecondaryMasterSlot()
{
    SecondaryMasterSlotFieldsView *master = reinterpret_cast<SecondaryMasterSlotFieldsView *>(g_SecondaryMaster);
    for (unsigned int index = 0; index < 8; ++index)
        if (master->slots[index])
            return 1;
    return 0;
}

// Pause sequence entry (004227C0) for the three-chain owner.
void __cdecl PauseSessionOwner4534Chains()
{
    SessionThreeChainOwner4534PrefixView *owner =
        static_cast<SessionThreeChainOwner4534PrefixView *>(g_SessionOwner4534);
    if (owner->updateChain)
        owner->updateChain->flags |= 2;
    if (owner->drawChain)
        owner->drawChain->flags |= 2;
    if (owner->auxiliaryChain)
        owner->auxiliaryChain->flags |= 2;
}
