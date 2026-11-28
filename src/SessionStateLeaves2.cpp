#include "SoundQueue.hpp"
#include "SoundBuffer.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostState.hpp"
#include "SessionLowerCleanup.hpp"
#include <string.h>

// Counterpart of StopSessionSoundEffects (00423010): restarts every effect
// buffer that was playing when the session paused.
void __cdecl ResumeSessionSoundEffects()
{
    SoundEffectRuntimeView *records = reinterpret_cast<SoundEffectRuntimeView *>(
        g_SoundManagerQueue.unknown1988);
    for (int i = 0; i < 60; ++i)
    {
        SoundEffectRuntimeView *record = records + i;
        if (record->buffer && record->wasPlaying)
            record->buffer->Play(0, 0, record->definition->playFlags);
    }
}

// Clears every retained-pool record and both cursors.
void __cdecl ResetSessionRetainedPool()
{
    SessionRetainedPoolPrefixView *pool = g_SessionRetainedPool;
    memset(pool->records, 0, sizeof(pool->records));
    pool->count = 0;
    pool->cursor = 0;
}

void __stdcall EnterSessionOwner43c4Selection(SessionVmOwner43c4View *owner);

// Selection follow-up of the 43C4 owner: only the second combined selection
// value starts the owner's selection state (00408580).
void __cdecl UpdateSessionOwner43c4Selection()
{
    SessionVmOwner43c4View *owner = static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4);
    if (!owner->selectionGate) return;
    switch (g_SessionHostSecondarySelection + g_SessionHostPrimarySelection * 2)
    {
    case 0:
        break;
    case 1:
        EnterSessionOwner43c4Selection(owner);
        break;
    }
}

struct SessionBombFieldsView
{
    unsigned char unknown000[0x60];
    int bombs, bombFragments;
};
void __stdcall UpdateSessionHostBombs(void *host, int bombs, int fragments);

// Spends one stock with the [0, 8] clamp and refreshes the host display.
void __cdecl SpendSessionBomb()
{
    SessionBombFieldsView *settings = reinterpret_cast<SessionBombFieldsView *>(&g_SessionSettings);
    if (--settings->bombs < 0)
        settings->bombs = 0;
    else if (settings->bombs > 8)
        settings->bombs = 8;
    if (g_SessionOwner43e4)
        UpdateSessionHostBombs(g_SessionOwner43e4, settings->bombs, settings->bombFragments);
}
