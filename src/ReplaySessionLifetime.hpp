#pragma once
#include "Chain.hpp"
#include <stddef.h>
#include <string.h>

template<class T> struct ReplayLinkView
{
    T *value;
    ReplayLinkView *next, *previous;
    void Insert(ReplayLinkView *node)
    {
        if(next){node->next=next;next->previous=node;}
        next=node;node->previous=this;
    }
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

// Complete18B0h input block. Allocation43CBB0 clears it and establishes its
// two internal pointers plus the final intrusive link. Append43C9B0 establishes
//900 six-byte records; individual input-word meanings remain provisional.
struct ReplayInputRecordView
{
    unsigned short input,word2,word4;
};
struct ReplayInputChunkView
{
    ReplayInputRecordView records[900];
    ReplayInputRecordView *recordEnd;
    unsigned char storage151c[0x18a0-0x151c];
    unsigned char *cursor18a0;
    ReplayOwnedLinkView<ReplayInputChunkView> link;
    ReplayInputChunkView()
    {
        memset(this,0,sizeof(*this));
        ReplayInputRecordView **cursor=&recordEnd;
        unsigned char **sampleCursor=&cursor18a0;
        *cursor=records;
        *sampleCursor=storage151c;
        link.value=this;link.next=0;link.previous=0;
    }
    ~ReplayInputChunkView() {}
    int Append(unsigned short input,unsigned short word2,unsigned short word4);
    int AppendSample(unsigned char sample);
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
    ReplayLinkView<ReplayInputChunkView> *AllocateInputChunk(int index);
};
typedef char ReplaySessionLayout[(sizeof(ReplayInputChunkView) == 0x18b0 &&
    sizeof(ReplayInputRecordView)==6 &&
    offsetof(ReplayInputChunkView,records)==0 &&
    offsetof(ReplayInputChunkView,recordEnd)==0x1518 &&
    offsetof(ReplayInputChunkView,storage151c)==0x151c &&
    offsetof(ReplayInputChunkView,cursor18a0)==0x18a0 &&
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
