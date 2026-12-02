#include "ScriptViewerUpdate.hpp"
#include "SecondaryItemPowerPickup.hpp"

void __stdcall SuspendScriptViewerOwner(SessionTaskChainsPrefixView *owner)
{
    if(owner->updateChain) owner->updateChain->flags|=2u;
    if(owner->drawChain) owner->drawChain->flags|=2u;
}

void __cdecl SuspendScriptViewerReferences()
{
    SecondaryActorReferencesView *references=g_SecondaryActorReferences;
    SessionTaskChainsPrefixView *chains=reinterpret_cast<SessionTaskChainsPrefixView *>(references);
    chains->updateChain->flags|=2u;
    chains->drawChain->flags|=2u;
    RefreshSecondaryReferenceEmitters(references);
}
