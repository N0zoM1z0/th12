#include "ReplayInputRecording.hpp"
#include "ReplayInputRepeat.hpp"
#include "InputBackend.hpp"
#include "MainRuntime.hpp"
#include "PauseRecordRelease.hpp"
#include "SecondaryReferenceState.hpp"
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
PauseRecordTimingView *g_PauseRecordTiming;
ReplaySessionView *g_ReplaySession;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SessionSettingsPrefixView g_SessionSettings;
unsigned int g_StageVariant;

namespace
{
struct InputStorage { unsigned char before[16];ReplayInputRepeatView value;unsigned char after[16]; } input;
union SessionStorage { double alignment;unsigned char bytes[sizeof(ReplaySessionView)]; } owner,other;
union TimingStorage { double alignment;unsigned char bytes[0x38]; } timing;
unsigned char expectedOwner[sizeof(ReplaySessionView)],expectedOther[sizeof(ReplaySessionView)];
unsigned char expectedChunk[sizeof(ReplayInputChunkView)],expectedRuntime[sizeof(MainRuntimeView)];
ReplayInputRepeatView expectedInput;
void *allocations[8];int allocationCount,cases,newCalls;
bool observe,mutate,throwing;
ReplayInputChunkView *created;
template<class T> T &At(void *p,size_t offset)
{return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset);}
ReplaySessionView *Session(){return reinterpret_cast<ReplaySessionView *>(owner.bytes);}
ReplayInputRecordingView *Recorder(){return reinterpret_cast<ReplayInputRecordingView *>(owner.bytes);}
void Forget(void *p)
{for(int i=0;i<allocationCount;++i)if(allocations[i]==p){allocations[i]=allocations[--allocationCount];return;}}
void Clean()
{
    observe=false;
    while(allocationCount)delete static_cast<ReplayInputChunkView *>(allocations[allocationCount-1]);
}
void ExpectedRepeat()
{
    unsigned int bit=1;expectedInput.repeat=expectedInput.held=0;
    for(int j=0;j<32;++j,bit<<=1)
    {
        unsigned int &counter=expectedInput.heldFrames[j];
        if(expectedInput.current&bit)
        {
            ++counter;
            if(counter>=8)expectedInput.held|=bit;
            if(counter>=26){expectedInput.repeat|=bit;counter-=8;}
        }
        else counter=0;
    }
    expectedInput.pressed=(expectedInput.previous^expectedInput.current)&expectedInput.current;
    expectedInput.released=(expectedInput.previous^expectedInput.current)&~expectedInput.current;
}
void Run(unsigned int raw,unsigned int runtimeFlags,unsigned int hold,unsigned int first,
    unsigned int fourth,int frame,float fps,int sample,bool rollover=false,bool mutation=false,bool failure=false)
{
    Clean();memset(&input,0xa5,sizeof(input));memset(owner.bytes,0xa5,sizeof(owner.bytes));
    memset(other.bytes,0x5a,sizeof(other.bytes));memset(&g_MainRuntime,0x33,sizeof(g_MainRuntime));
    At<unsigned int>(&g_MainRuntime,0x200)=runtimeFlags;
    At<unsigned int>(&input.value,0)=raw;
    for(int j=0;j<32;++j)input.value.heldFrames[j]=j;
    input.value.heldFrames[0]=first;input.value.heldFrames[3]=fourth;
    input.value.current=0x10008;input.value.unknown114=hold;
    for(int j=0;j<8;++j){Session()->channels[j].value=0;Session()->channels[j].next=0;Session()->channels[j].previous=0;}
    Session()->chunkCount=5;
    ReplayInputChunkView *chunk=new ReplayInputChunkView;
    Session()->channels[3].Insert(&chunk->link);
    Recorder()->currentFrameLink=&chunk->link;Recorder()->frameCounter=frame;Recorder()->activeStage=3;
    if(rollover)chunk->recordEnd=chunk->records+899;
    At<float>(timing.bytes,0x34)=fps;
    g_PauseRecordTiming=sample<0?0:reinterpret_cast<PauseRecordTimingView *>(timing.bytes);
    g_ReplaySession=reinterpret_cast<ReplaySessionView *>(other.bytes);g_StageVariant=7;
    g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(other.bytes);
    memcpy(expectedOwner,owner.bytes,sizeof(owner.bytes));memcpy(expectedOther,other.bytes,sizeof(other.bytes));
    memcpy(expectedChunk,chunk,sizeof(*chunk));memcpy(expectedRuntime,&g_MainRuntime,sizeof(g_MainRuntime));
    expectedInput=input.value;
    expectedInput.previous=expectedInput.current;expectedInput.current=raw&0xffffu;
    if(runtimeFlags&0x200u)
    {
        if(raw&8u)expectedInput.current|=0x400u;
        if(raw&1u)
        {
            ++expectedInput.unknown114;
            if(expectedInput.unknown114>=8u){expectedInput.current|=8u;expectedInput.unknown114=8u;}
        }
        else expectedInput.unknown114=0;
    }
    else if((raw&9u)==9u && first<5u && fourth<5u)expectedInput.current|=0x400u;
    ExpectedRepeat();
    if(frame>=0)
    {
        if(sample>=0){At<unsigned char>(expectedChunk,0x151c)=static_cast<unsigned char>(sample);At<void *>(expectedChunk,0x18a0)=chunk->storage151c+1;}
        const int record=rollover?899:0;
        At<unsigned short>(expectedChunk,record*6)=static_cast<unsigned short>(expectedInput.current);
        At<unsigned short>(expectedChunk,record*6+2)=static_cast<unsigned short>(expectedInput.pressed);
        At<unsigned short>(expectedChunk,record*6+4)=static_cast<unsigned short>(expectedInput.released);
        At<void *>(expectedChunk,0x1518)=chunk->records+record+1;
        if(!failure)At<int>(expectedOwner,0x1d0)=frame+1;
    }
    ++cases;newCalls=0;created=0;observe=true;mutate=mutation;throwing=failure;bool caught=false;
    try{assert(Recorder()->RecordFrame()==1);}catch(const std::bad_alloc &){caught=true;}
    observe=false;assert(caught==failure && newCalls==(rollover?1:0));
    if(rollover)
    {
        if(mutation)At<int>(expectedOwner,0x1d8)=5;
        if(!failure)
        {
            assert(created && Recorder()->currentFrameLink==&created->link);
            At<void *>(expectedOwner,0xa0)=&created->link;At<int>(expectedOwner,0xa4)=6;
            At<void *>(expectedChunk,0x18a8)=&created->link;
            assert(created->link.previous==&chunk->link && !created->link.next && created->link.value==created);
            assert(created->recordEnd==created->records && created->cursor18a0==created->storage151c);
        }
    }
    assert(!memcmp(expectedOwner,owner.bytes,sizeof(owner.bytes)) && !memcmp(expectedOther,other.bytes,sizeof(other.bytes)));
    assert(!memcmp(expectedChunk,chunk,sizeof(*chunk)) && !memcmp(&expectedInput,&input.value,sizeof(expectedInput)));
    assert(!memcmp(expectedRuntime,&g_MainRuntime,sizeof(g_MainRuntime)));
    for(int j=0;j<16;++j)assert(input.before[j]==0xa5 && input.after[j]==0xa5);
    Clean();
}
}

InputStateView *GetReplayRecordingInput(){return reinterpret_cast<InputStateView *>(&input.value);}
void *operator new(size_t bytes)
{
    if(observe && bytes==sizeof(ReplayInputChunkView))
    {
        ++newCalls;
        if(mutate){Recorder()->activeStage=5;g_StageVariant=0;g_ReplaySession=0;}
        if(throwing)throw std::bad_alloc();
    }
    void *p=malloc(bytes);if(!p)throw std::bad_alloc();
    if(bytes==sizeof(ReplayInputChunkView)){assert(allocationCount<8);allocations[allocationCount++]=p;if(observe)created=static_cast<ReplayInputChunkView *>(p);}
    return p;
}
void operator delete(void *p){Forget(p);free(p);}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    memset(&input,0xa5,sizeof(input));InputStorage unchanged=input;g_SecondaryDialogueSession=0;
    assert(static_cast<ReplayInputRecordingView *>(0)->RecordFrame()==1 && !memcmp(&input,&unchanged,sizeof(input)));++cases;
    Run(0x12340009,0x200,6,0,0,-1,0,-1);
    Run(1,0x200,7,0,0,1,0,-1);
    Run(1,0x200,99,0,0,1,0,-1);
    Run(8,0x200,7,0,0,1,0,-1);
    Run(0,0x200,7,0,0,1,0,-1);
    Run(9,0,91,4,4,1,0,-1);
    Run(9,0,91,5,4,1,0,-1);
    Run(9,0,91,4,5,1,0,-1);
    Run(1,0,91,4,4,1,0,-1);
    Run(8,0,91,4,4,1,0,-1);
    Run(0xffff0000,0x400,91,4,4,29,0,-1);
    Run(9,0,0,0,0,0,59.4f,59);
    Run(9,0,0,0,0,30,59.5f,60);
    Run(9,0,0,0,0,60,255.4f,255);
    Run(9,0,0,0,0,90,255.5f,255);
    Run(9,0,0,0,0,120,300.0f,255);
    Run(9,0x200,0xffffffffu,0,0,899,0,-1,true);
    Run(9,0,0,0,0,899,0,-1,true,true);
    Run(9,0,0,0,0,899,0,-1,true,true,true);
    printf("Replay recording input/repeat/sample/rollover/exception protocols passed (%d cases)\n",cases);
    return 0;
}
