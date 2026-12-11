#include "HintData.hpp"
#include <string.h>
#include <new>

HintDataView::HintDataView()
{
    memset(this, 0, sizeof(*this));
    link.data = this;
    link.next = 0;
    link.previous = 0;
    scale = 1.0f;
    color = 0xffffffffu;
    remain = -1;
    time = 300;
}

void __stdcall ClearHintLists(HintOwnerView *owner)
{
    for (int stage = 0; stage < 8; ++stage)
    {
        for (HintListLink *link = owner->primary[stage].next; link;)
        {
            HintListLink *next = link->next;
            operator delete(link->data);
            link = next;
        }
        for (HintListLink *link = owner->secondary[stage].next; link;)
        {
            HintListLink *next = link->next;
            operator delete(link->data);
            link = next;
        }
    }
}
