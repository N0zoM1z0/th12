#include "RuntimeSessionLifetime.hpp"
#include "SessionHostEvents.hpp"
#include "SoundEffectEnqueue.hpp"

namespace
{
struct SessionStockFields
{
    unsigned char unknown000[0x58];
    int lives, lifeFragments, bombs, bombFragments;
};
typedef char SessionStockLayout[(
    offsetof(SessionStockFields, lives) == 0x58 &&
    offsetof(SessionStockFields, lifeFragments) == 0x5c &&
    offsetof(SessionStockFields, bombs) == 0x60 &&
    offsetof(SessionStockFields, bombFragments) == 0x64) ? 1 : -1];

inline SessionStockFields &Stock(SessionSettingsPrefixView *settings)
{
    return *reinterpret_cast<SessionStockFields *>(settings);
}
}

void __stdcall UpdateSessionHostLives(void *host, int lives, int fragments);
void __stdcall UpdateSessionHostBombs(void *host, int bombs, int fragments);

void GrantSessionLife(SessionSettingsPrefixView *settings)
{
    const int lives = ++Stock(settings).lives;
    if (lives > 8)
        Stock(settings).lives = 8;
    else
    {
        QueueMenuSound(lives, 18);
        DispatchSessionHostEvent(static_cast<SessionHostStorageView *>(g_SessionOwner43e4), 4, 0);
    }
    UpdateSessionHostLives(g_SessionOwner43e4,
        Stock(&g_SessionSettings).lives, Stock(&g_SessionSettings).lifeFragments);
}

void AddSessionLifeFragments(SessionSettingsPrefixView *settings, int amount)
{
    if (Stock(settings).lives >= 9)
    {
        Stock(settings).lifeFragments = 0;
        return;
    }
    Stock(settings).lifeFragments += amount;
    if (Stock(settings).lifeFragments >= 5)
    {
        Stock(settings).lifeFragments = 0;
        GrantSessionLife(settings);
    }
    UpdateSessionHostLives(g_SessionOwner43e4,
        Stock(&g_SessionSettings).lives, Stock(&g_SessionSettings).lifeFragments);
}

void GrantSessionBomb(SessionSettingsPrefixView *settings)
{
    const int bombs = ++Stock(settings).bombs;
    if (bombs > 9)
        Stock(settings).bombs = 9;
    else
        QueueMenuSound(bombs, 48);
    UpdateSessionHostBombs(g_SessionOwner43e4,
        Stock(&g_SessionSettings).bombs, Stock(&g_SessionSettings).bombFragments);
}

void AddSessionBombFragments(SessionSettingsPrefixView *settings)
{
    int bombs = Stock(settings).bombs;
    if (bombs >= 9)
    {
        Stock(settings).bombFragments = 0;
        return;
    }
    Stock(settings).bombFragments += 2;
    if (Stock(settings).bombFragments >= 5)
    {
        Stock(settings).bombFragments = 0;
        ++bombs;
        Stock(settings).bombs = bombs;
        if (bombs > 9)
            Stock(settings).bombs = 9;
        else
            QueueMenuSound(bombs, 48);
        UpdateSessionHostBombs(g_SessionOwner43e4,
            Stock(&g_SessionSettings).bombs, Stock(&g_SessionSettings).bombFragments);
    }
    UpdateSessionHostBombs(g_SessionOwner43e4,
        Stock(&g_SessionSettings).bombs, Stock(&g_SessionSettings).bombFragments);
}
