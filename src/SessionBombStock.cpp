#include "RuntimeSessionLifetime.hpp"

namespace
{
// Projection of the stock fields within the existing settings owner.
struct SessionBombStockFields
{
    unsigned char unknown000[0x60];
    int bombs, fragments;
};
typedef char SessionBombStockLayout[(
    offsetof(SessionBombStockFields, bombs) == 0x60 &&
    offsetof(SessionBombStockFields, fragments) == 0x64) ? 1 : -1];
}

void __stdcall UpdateSessionHostBombs(void *host, int bombs, int fragments);

void ResetSessionBombStock(SessionSettingsPrefixView *settings)
{
    reinterpret_cast<SessionBombStockFields *>(settings)->bombs = 2;
    if (g_SessionOwner43e4)
    {
        const SessionBombStockFields &current =
            *reinterpret_cast<const SessionBombStockFields *>(&g_SessionSettings);
        UpdateSessionHostBombs(g_SessionOwner43e4, current.bombs, current.fragments);
    }
}
