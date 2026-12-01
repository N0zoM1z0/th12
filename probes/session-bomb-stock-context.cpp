// Independent settings input; this address-anchor image is never executed.
#include "RuntimeSessionLifetime.hpp"
void ResetSessionBombStock(SessionSettingsPrefixView *settings);
extern "C" void __stdcall SessionBombStockProbe(SessionSettingsPrefixView *settings)
{
    ResetSessionBombStock(settings);
}
