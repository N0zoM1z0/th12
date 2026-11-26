#pragma once
#include "Chain.hpp"
#include <stddef.h>
#include <string.h>

template<class T> struct ReplayLinkView
{
    T *value;
    ReplayLinkView *next, *previous;
};
template<class T> struct ReplayOwnedLinkView : ReplayLinkView<T>
{
    ~ReplayOwnedLinkView()
    {
        if (this->next) this->next->previous = this->previous;
        if (this->previous) this->previous->next = this->next;
        this->previous = this->next = 0;
    }
};

// Native allocation is 0x18B0; only its final intrusive link is needed here.
struct ReplayInputChunkView
{
    unsigned char unknown000[0x18a4];
    ReplayOwnedLinkView<ReplayInputChunkView> link;
    ~ReplayInputChunkView() {}
};

struct ReplayFrameCursorView
{
    unsigned int frame, savedFrame, offset, savedOffset;
    unsigned int unknown010, unknown014;
    ReplayOwnedLinkView<ReplayFrameCursorView> link;
    ReplayFrameCursorView();
    ~ReplayFrameCursorView();
};

// Complete 0x2E0 extent follows the native factories; names remain source views.
struct ReplaySessionView
{
    unsigned char unknown000[8];
    ChainElement *updateChain, *drawChain;
    unsigned char unknown010[8];
    void *metadata, *payload;
    void *channelBuffers[8];
    ReplayLinkView<ReplayInputChunkView> channels[8];
    unsigned int unknown0a0, chunkCount;
    ReplayFrameCursorView cursors[8];
    unsigned char unknown1c8[0x0c];
    ChainElement *auxiliaryChain;
    unsigned char unknown1d8[0x2e0 - 0x1d8];

    ReplaySessionView() { memset(this, 0, sizeof(*this)); }
    ~ReplaySessionView();
    void ClearInputChannel(int index);
};
typedef char ReplaySessionLayout[(sizeof(ReplayInputChunkView) == 0x18b0 &&
    offsetof(ReplayInputChunkView, link) == 0x18a4 &&
    sizeof(ReplayFrameCursorView) == 0x24 &&
    offsetof(ReplayFrameCursorView, link) == 0x18 &&
    sizeof(ReplaySessionView) == 0x2e0 &&
    offsetof(ReplaySessionView, metadata) == 0x18 &&
    offsetof(ReplaySessionView, channelBuffers) == 0x20 &&
    offsetof(ReplaySessionView, channels) == 0x40 &&
    offsetof(ReplaySessionView, cursors) == 0xa8 &&
    offsetof(ReplaySessionView, auxiliaryChain) == 0x1d4) ? 1 : -1];

extern ReplaySessionView *g_ReplaySession;
