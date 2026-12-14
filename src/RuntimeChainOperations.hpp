#pragma once
#include "Chain.hpp"

// Independent native chain-manager and heap-element operations. The heap
// constructor initializes the reviewed linkage/callback fields, not context.
ChainElement *__stdcall AllocateRuntimeChainElement(ChainCallback callback);
void __stdcall RemoveRuntimeChainElementLocked(ChainManagerView *manager, ChainElement *element);
void __stdcall StopAndClearRuntimeChains(ChainManagerView *manager);
