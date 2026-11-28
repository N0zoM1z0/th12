#include "SessionDistortionGateLifetime.hpp"
#include "Chain.hpp"

// Physical session owners whose first words repeat the secondary master's
// state/update/draw prefix (00412EE0). Both pause entries are called from the
// session pause sequence at 004227C0.
struct SessionChainOwnerPrefixView
{
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain, *drawChain;
};

extern void *g_SessionOwner4510;

void __cdecl PauseSessionDistortionGateChains()
{
    SessionDistortionGateStorageView *gate =
        reinterpret_cast<SessionDistortionGateStorageView *>(g_StageDistortionGate);
    if (gate->updateChain)
        gate->updateChain->flags |= 2;
    if (gate->drawChain)
        gate->drawChain->flags |= 2;
}

void __cdecl PauseSessionOwner4510Chains()
{
    SessionChainOwnerPrefixView *owner = static_cast<SessionChainOwnerPrefixView *>(g_SessionOwner4510);
    if (owner->updateChain)
        owner->updateChain->flags |= 2;
    if (owner->drawChain)
        owner->drawChain->flags |= 2;
}
