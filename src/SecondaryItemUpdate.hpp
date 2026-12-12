#pragma once

struct SecondaryItemPoolView;
// Native retained-item update owner; called by the update-chain callback.
int __stdcall UpdateSecondaryItemPool(SecondaryItemPoolView *pool);
