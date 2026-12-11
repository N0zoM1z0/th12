#pragma once

struct ChainElement;

// The separate physical cleanup owner clears the three callback words.
void __stdcall ClearChainElementCallbacks(ChainElement *element);
