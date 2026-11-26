#include "ReplaySessionLifetime.hpp"
#include <new>

ReplayFrameCursorView::ReplayFrameCursorView()
{
    memset(this, 0, sizeof(*this));
    savedFrame = frame;
    savedOffset = offset;
    link.value = this;
    link.next = 0;
    link.previous = 0;
}

ReplayFrameCursorView::~ReplayFrameCursorView() {}

void ReplaySessionView::ClearInputChannel(int index)
{
    ReplayLinkView<ReplayInputChunkView> *node = channels[index].next;
    while (node)
    {
        ReplayLinkView<ReplayInputChunkView> *next = node->next;
        delete node->value;
        node = next;
    }
}
