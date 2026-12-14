#include "ReplaySessionLifetime.hpp"
#include "ReplaySessionIndependentLifetime.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <new>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
ReplaySessionView *g_ReplaySession;

namespace
{
ReplaySessionView *owner, *other;
ReplayInputChunkView *chunkA, *chunkB, *chunkLast;
ReplayLinkView<ReplayInputChunkView> emptyNode;
ReplayLinkView<ReplayFrameCursorView> cursorHead, cursorTail;
ChainManagerView managers[3], decoy;
ChainElement *elements[3];
void *metadata, *payload, *buffers[8];
int mode, nullDeletes, chunkDeletes;
char events[64]; int count;
void Event(char value) { assert(count<63); events[count++]=value; events[count]=0; }
ReplayInputChunkView *Chunk()
{
    ReplayInputChunkView *value=new ReplayInputChunkView;
    memset(value,0,sizeof(*value)); value->link.value=value; return value;
}
void Append(ReplayLinkView<ReplayInputChunkView> &before, ReplayInputChunkView *value)
{
    before.next=&value->link; value->link.previous=&before;
}
ChainElement *Element(ChainManagerView &manager)
{
    ChainElement *value=new ChainElement; memset(value,0,sizeof(*value));
    value->flags=1; value->link.element=value;
    value->link.previous=&manager.updateHead.link;
    manager.updateHead.link.next=&value->link; return value;
}
void CursorExample()
{
    union { double align; unsigned char bytes[sizeof(ReplayFrameCursorView)+8]; } storage;
    memset(storage.bytes,0xa5,sizeof(storage.bytes));
    ReplayFrameCursorView *cursor=new(storage.bytes+4) ReplayFrameCursorView;
    assert(!cursor->frame && !cursor->savedFrame && !cursor->offset && !cursor->savedOffset);
    assert(!cursor->unknown010 && !cursor->unknown014 && cursor->link.value==cursor);
    memset(&cursorHead,0,sizeof(cursorHead)); memset(&cursorTail,0,sizeof(cursorTail));
    cursorHead.next=&cursor->link; cursorTail.previous=&cursor->link;
    cursor->link.previous=&cursorHead; cursor->link.next=&cursorTail;
    cursor->~ReplayFrameCursorView();
    assert(cursorHead.next==&cursorTail && cursorTail.previous==&cursorHead);
    for(int i=0;i<4;++i) assert(storage.bytes[i]==0xa5 && storage.bytes[sizeof(storage.bytes)-1-i]==0xa5);
}
void SessionStorageExample()
{
    union { double align; unsigned char bytes[sizeof(ReplaySessionView)+8]; } storage;
    memset(storage.bytes,0xa5,sizeof(storage.bytes));
    ReplaySessionView *session=reinterpret_cast<ReplaySessionView *>(storage.bytes+4);
    ReplaySessionView *previousGlobal=g_ReplaySession;
    assert(ConstructReplaySessionStorage(session)==session);
    assert(g_ReplaySession==previousGlobal);
    const unsigned char *body=reinterpret_cast<const unsigned char *>(session);
    for(size_t i=0;i<sizeof(*session);++i) assert(body[i]==0);
    for(int i=0;i<4;++i)
        assert(storage.bytes[i]==0xa5 && storage.bytes[sizeof(storage.bytes)-1-i]==0xa5);
    g_ReplaySession=session;
    session->~ReplaySessionView();
    assert(!g_ReplaySession);
    for(int i=0;i<4;++i)
        assert(storage.bytes[i]==0xa5 && storage.bytes[sizeof(storage.bytes)-1-i]==0xa5);
}
void ChannelExample()
{
    owner=new ReplaySessionView; owner->chunkCount=17;
    chunkA=Chunk(); chunkB=Chunk(); chunkLast=Chunk();
    memset(&emptyNode,0,sizeof(emptyNode));
    Append(owner->channels[0],chunkA); chunkA->link.next=&emptyNode;
    emptyNode.previous=&chunkA->link; Append(emptyNode,chunkB);
    Append(owner->channels[7],chunkLast);
    mode=1; chunkDeletes=0;
    owner->ClearInputChannel(0);
    assert(chunkDeletes==2 && owner->channels[0].next==&emptyNode);
    assert(emptyNode.previous==&owner->channels[0] && !emptyNode.next && owner->chunkCount==17);
    owner->ClearInputChannel(7); assert(chunkDeletes==3 && !owner->channels[7].next);
    owner->ClearInputChannel(1); assert(chunkDeletes==3);
    mode=0; delete owner; owner=0;
}
void OwnerExample()
{
    owner=new ReplaySessionView; other=new ReplaySessionView;
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    memset(managers,0,sizeof(managers)); memset(&decoy,0,sizeof(decoy));
    owner->metadata=metadata=operator new(4); owner->payload=payload=operator new(4);
    for(int i=0;i<8;++i) owner->channelBuffers[i]=buffers[i]=operator new(4);
    chunkA=Chunk(); Append(owner->channels[3],chunkA);
    for(int i=0;i<3;++i) elements[i]=Element(managers[i]);
    owner->updateChain=elements[0]; owner->auxiliaryChain=0; owner->drawChain=0;
    g_ChainManager=&managers[0]; g_MainRuntime.flags=0x8000;
    memset(&cursorHead,0,sizeof(cursorHead)); memset(&cursorTail,0,sizeof(cursorTail));
    ReplayLinkView<ReplayFrameCursorView> *previous=&cursorHead;
    for(int i=0;i<8;++i)
    {
        ReplayLinkView<ReplayFrameCursorView> *node=&owner->cursors[i].link;
        node->value=&owner->cursors[i]; previous->next=node; node->previous=previous; previous=node;
    }
    previous->next=&cursorTail; cursorTail.previous=previous;
    g_ReplaySession=other; count=0; mode=2;
    const size_t originalAddress=reinterpret_cast<size_t>(owner);
    assert(reinterpret_cast<size_t>(DeleteReplaySessionStorage(owner))==originalAddress);
    mode=0;
    assert(!strcmp(events,"MCP01234567EUADLO"));
    assert(!g_ReplaySession && cursorHead.next==&cursorTail && cursorTail.previous==&cursorHead);
    assert(!managers[0].updateHead.link.next && !managers[1].updateHead.link.next && !managers[2].updateHead.link.next);
    assert(!g_MainRuntime.criticalDepth[0]);
    owner=0; delete other; other=0;
}
void ConditionalGlobalExample()
{
    owner=new ReplaySessionView; other=new ReplaySessionView; g_ReplaySession=other;
    mode=3; nullDeletes=0;
    const size_t originalAddress=reinterpret_cast<size_t>(owner);
    assert(reinterpret_cast<size_t>(DeleteReplaySessionStorage(owner))==originalAddress);
    mode=0;
    assert(nullDeletes==10 && g_ReplaySession==other);
    owner=0; delete other; other=0; assert(!g_ReplaySession);
}
}
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION section)
{
    assert(mode==2 && section==&g_MainRuntime.criticalSections[0]);
    assert(!g_MainRuntime.criticalDepth[0]); Event('E');
    g_ChainManager=&decoy; owner->updateChain=0;
}
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION section)
{
    assert(mode==2 && section==&g_MainRuntime.criticalSections[0]);
    assert(g_MainRuntime.criticalDepth[0]==1); Event('L');
}
void __cdecl operator delete(void *memory)
{
    if(mode==1 && memory)
    {
        assert(memory==chunkA || memory==chunkB || memory==chunkLast);
        ReplayInputChunkView *chunk=static_cast<ReplayInputChunkView *>(memory);
        assert(!chunk->link.next && !chunk->link.previous); ++chunkDeletes;
    }
    if(mode==3 && !memory) ++nullDeletes;
    if(mode==2)
    {
        if(memory==metadata) Event('M');
        else if(memory==chunkA) { assert(!chunkA->link.next && !chunkA->link.previous); Event('C'); }
        else if(memory==payload) Event('P');
        else if(memory==elements[0])
        {
            Event('U'); assert(g_MainRuntime.criticalDepth[0]==1);
            assert(owner->metadata==metadata && !owner->payload && !owner->channels[3].next);
            for(int i=0;i<8;++i) assert(!owner->channelBuffers[i]);
            g_ChainManager=&managers[1]; owner->auxiliaryChain=elements[1]; g_MainRuntime.flags=0;
        }
        else if(memory==elements[1])
        {
            Event('A'); g_ChainManager=&managers[2]; owner->drawChain=elements[2];
        }
        else if(memory==elements[2])
        {
            Event('D'); g_MainRuntime.flags=0x8000; g_ReplaySession=owner;
        }
        else if(memory==owner)
        {
            assert(!g_ReplaySession && cursorHead.next==&cursorTail && cursorTail.previous==&cursorHead); Event('O');
        }
        else
        {
            int i=0; while(i<8 && memory!=buffers[i]) ++i; assert(i<8); Event(char('0'+i));
        }
    }
    free(memory);
}
int main()
{
    CursorExample(); SessionStorageExample(); ChannelExample(); OwnerExample(); ConditionalGlobalExample(); return 0;
}
