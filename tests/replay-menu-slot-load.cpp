#include "ReplayPauseStates.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
ReplaySessionView *g_ReplaySession;
namespace
{
void *allocations[32];int live,allocated,freed,cases,calls,unregistered,result;
bool failAllocation,throwReader,owned,publish;
ReplaySessionView *captured;
const char *expectedFilename;
ChainElement chains[3];
void Setup(int value,bool contents,bool publication,bool exception)
{
    assert(!live);memset(allocations,0,sizeof(allocations));memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    memset(chains,0,sizeof(chains));g_ChainManager=reinterpret_cast<ChainManagerView *>(0x12340000);
    g_ReplaySession=reinterpret_cast<ReplaySessionView *>(0x11223344);captured=0;
    allocated=freed=calls=unregistered=0;result=value;owned=contents;publish=publication;throwReader=exception;failAllocation=false;
}
void Example(int value,bool contents,bool publication,bool exception,const char *filename)
{
    Setup(value,contents,publication,exception);expectedFilename=filename;ReplaySessionView *returned=0;++cases;
    bool caught=false;try{returned=LoadReplayMenuSlot(filename);}catch(int code){assert(code==91);caught=true;}
    assert(caught==exception && calls==1 && allocated==(contents?4:1));
    if(exception)
    {
        assert(live==allocated && !freed && !unregistered);
        assert(g_ReplaySession==(publication?captured:reinterpret_cast<ReplaySessionView *>(0x11223344)));
        delete captured;
    }
    else if(!value)
    {
        assert(returned==captured && live==allocated && !freed && !unregistered);
        assert(reinterpret_cast<unsigned int *>(returned)[4]==7);delete returned;
    }
    else assert(!returned);
    assert(!live && freed==allocated && unregistered==(contents?3:0));
    assert(g_ReplaySession==(publication?0:reinterpret_cast<ReplaySessionView *>(0x11223344)));
}
}
// Owned allocation observation: no game or diagnostic address anchors execute.
void *operator new(size_t size)
{
    if(failAllocation)throw std::bad_alloc();
    void *p=malloc(size);if(!p)throw std::bad_alloc();memset(p,0xa5,size);
    for(int i=0;i<32;++i)if(!allocations[i]){allocations[i]=p;++live;++allocated;return p;}
    abort();
}
void operator delete(void *p) throw()
{
    if(!p)return;
    for(int i=0;i<32;++i)if(allocations[i]==p){allocations[i]=0;--live;++freed;free(p);return;}
    abort();
}
int __stdcall ReadReplayMenuSlot(ReplaySessionView *replay,const char *filename)
{
    assert(++calls==1 && replay && filename==expectedFilename && allocated==1);
    unsigned char expected[0x2e0];memset(expected,0,sizeof(expected));expected[0x10]=2;
    assert(!memcmp(replay,expected,sizeof(expected)));captured=replay;
    if(publish)g_ReplaySession=replay;
    if(owned)
    {
        replay->metadata=operator new(16);replay->payload=operator new(32);
        ReplayInputChunkView *chunk=new ReplayInputChunkView;
        replay->channels[0].next=&chunk->link;chunk->link.previous=&replay->channels[0];
        replay->updateChain=&chains[0];replay->auxiliaryChain=&chains[1];replay->drawChain=&chains[2];
    }
    reinterpret_cast<unsigned int *>(replay)[4]=7;
    if(throwReader)throw 91;
    return result;
}
void __stdcall UnregisterChainElement(ChainManagerView *manager,ChainElement *element)
{
    assert(manager==g_ChainManager && unregistered<3 && element==&chains[unregistered]);++unregistered;
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Example(0,false,false,false,"th12_01.rpy");Example(0,true,true,false,"th12_25.rpy");
    Example(1,false,false,false,"");Example(-1,true,true,false,"missing.rpy");
    Example(static_cast<int>(0x80000000u),true,false,false,"corrupt.rpy");
    Example(0,false,false,true,"throw.rpy");Example(0,true,true,true,"throw-owned.rpy");
    Setup(0,false,false,false);failAllocation=true;++cases;bool caught=false;
    try{LoadReplayMenuSlot("allocation.rpy");}catch(const std::bad_alloc &){caught=true;}
    assert(caught && !calls && !allocated && !freed && !live && g_ReplaySession==reinterpret_cast<ReplaySessionView *>(0x11223344));
    printf("Replay menu slot factory allocation/ownership/exception protocols passed (%d cases)\n",cases);
    return 0;
}
