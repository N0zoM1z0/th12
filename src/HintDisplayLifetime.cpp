#include "HintDisplay.hpp"
#include <string.h>

namespace
{
__forceinline void ResetHintHead(HintListLink &head, HintDisplayOwnerView *owner)
{
    // The sentinel payload is the containing display owner, not a hint record.
    head.data = reinterpret_cast<HintDataView *>(owner);
    head.next = 0;
    head.previous = 0;
}
}

HintDisplayOwnerView::HintDisplayOwnerView()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    for (int i = 0; i < 8; ++i)
        ResetHintHead(primary[i], this);
    for (int i = 0; i < 8; ++i)
        ResetHintHead(secondary[i], this);
    g_HintDisplayOwner = this;
}

void __stdcall PauseHintDisplay(HintDisplayOwnerView *owner)
{
    if (owner->updateChain) owner->updateChain->flags |= 2;
    if (owner->drawChain) owner->drawChain->flags |= 2;
}

int __fastcall HintDisplayDrawCallback(void *)
{
    return 1;
}
