#include "SecondaryProgramExtension.hpp"

void __cdecl PauseSecondaryMasterChains()
{
    SecondaryMasterView *master = g_SecondaryMaster;
    if (master->updateChain)
        master->updateChain->flags |= 2;
    if (master->drawChain)
        master->drawChain->flags |= 2;
}
