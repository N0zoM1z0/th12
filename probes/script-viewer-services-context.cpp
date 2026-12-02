#include "ScriptViewerUpdate.hpp"

extern "C" void __stdcall ScriptViewerServicesProbe(SessionTaskChainsPrefixView *owner,int operation)
{
    if(operation) SuspendScriptViewerReferences();
    else SuspendScriptViewerOwner(owner);
}
