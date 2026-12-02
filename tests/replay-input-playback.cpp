#include "ReplayInputPlayback.hpp"
#include "ReplayInputRepeat.hpp"
#include "InputBackend.hpp"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SecondaryDialogueSessionView *g_SecondaryDialogueSession;

namespace
{
struct InputStorage { unsigned char before[16];ReplayInputRepeatView value;unsigned char after[16]; } input;
union SessionStorage { double alignment;unsigned char bytes[sizeof(ReplaySessionView)]; } storage;
ReplayPlaybackHeaderView headers[8],expectedHeaders[8];
ReplayInputRecordView records[8][2],expectedRecords[8][2];
unsigned char samples[8][4],expectedSamples[8][4];
unsigned char expectedOwner[sizeof(ReplaySessionView)];
ReplayInputRepeatView expectedInput;
bool aliasInput,boundaryMutation;int cases,endCalls;
template<class T> T &At(void *p,size_t offset)
{return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset);}
ReplayInputPlaybackView *Owner(){return reinterpret_cast<ReplayInputPlaybackView *>(storage.bytes);}
ReplayInputPlaybackView *Expected(){return reinterpret_cast<ReplayInputPlaybackView *>(expectedOwner);}
void Setup(int frame,int index,int count)
{
    aliasInput=boundaryMutation=false;endCalls=0;
    memset(&input,0xa5,sizeof(input));memset(storage.bytes,0xa5,sizeof(storage.bytes));
    memset(headers,0xa5,sizeof(headers));memset(records,0,sizeof(records));
    for(int j=0;j<8;++j)
    {
        headers[j].recordCount=count;
        records[j][0].input=static_cast<unsigned short>(0x8000+j);
        records[j][0].word2=static_cast<unsigned short>(0x4000+j);
        records[j][0].word4=static_cast<unsigned short>(0x2000+j);
        for(int k=0;k<4;++k)samples[j][k]=static_cast<unsigned char>(0x80+j*4+k);
        ReplayPlaybackCursorView &cursor=Owner()->cursors[j];
        cursor.recordStart=cursor.record=&records[j][0];cursor.sampleStart=cursor.sample=samples[j];
        cursor.header=&headers[j];cursor.index=index;
    }
    Owner()->activeStage=1;Owner()->frameCounter=frame;Owner()->fps=17;
    input.value.current=0x10008;input.value.previous=0xabcdef01;
    g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(storage.bytes);
}
void Snapshot()
{
    memcpy(expectedOwner,storage.bytes,sizeof(expectedOwner));expectedInput=input.value;
    memcpy(expectedHeaders,headers,sizeof(headers));memcpy(expectedRecords,records,sizeof(records));memcpy(expectedSamples,samples,sizeof(samples));
}
void Check()
{
    assert(!memcmp(expectedOwner,storage.bytes,sizeof(expectedOwner)));
    if(!aliasInput)assert(!memcmp(&expectedInput,&input.value,sizeof(expectedInput)));
    assert(!memcmp(headers,expectedHeaders,sizeof(headers)) && !memcmp(records,expectedRecords,sizeof(records)) && !memcmp(samples,expectedSamples,sizeof(samples)));
    for(int j=0;j<16;++j)assert(input.before[j]==0xa5 && input.after[j]==0xa5);
}
void Read(int frame,int index,int count,int marker,bool mutation=false,bool callback=false)
{
    Setup(frame,index,count);boundaryMutation=mutation;
    if(marker>=0)
    {
        records[1][0].input=records[1][0].word2=records[1][0].word4=0xffff;
        if(marker<3)At<unsigned short>(&records[1][0],marker*2)=0x1234;
    }
    if(index>=count && index>=0){Owner()->cursors[1].record=0;Owner()->cursors[1].sample=0;}
    Snapshot();const bool early=index<0,sentinel=marker==3 && index<count && !early;
    if(!early)expectedInput.previous=expectedInput.current;
    if(!early && index<count && !sentinel)
    {
        expectedInput.current=records[1][0].input;expectedInput.pressed=records[1][0].word2;expectedInput.released=records[1][0].word4;
        Expected()->fps=samples[1][0];Expected()->cursors[1].record=records[1]+1;
        if(frame%30==0)Expected()->cursors[1].sample=samples[1]+1;
    }
    else expectedInput.current=expectedInput.pressed=expectedInput.released=0;
    if(!early && !sentinel)
    {
        At<unsigned int>(expectedOwner,0xbc+0x24)=static_cast<unsigned int>(index)+1u;
        At<unsigned int>(expectedOwner,0x1d0)=static_cast<unsigned int>(frame)+1u;
    }
    if(sentinel && mutation)
    {
        Expected()->activeStage=3;Expected()->frameCounter=77;Expected()->cursors[1].index=91;
    }
    ++cases;
    assert((callback?ReplayInputPlaybackCallback(Owner()):Owner()->ReadFrame())==1);
    assert(endCalls==(sentinel?1:0));Check();
    if(sentinel && mutation)assert(!g_SecondaryDialogueSession);
}
}

InputStateView *GetReplayPlaybackInput()
{return reinterpret_cast<InputStateView *>(aliasInput?storage.bytes+0xc0:reinterpret_cast<unsigned char *>(&input.value));}

void __cdecl ShowReplayEndMenu()
{
    ++endCalls;
    assert(!input.value.current && !input.value.pressed && !input.value.released && input.value.previous==0x10008);
    if(boundaryMutation)
    {
        Owner()->activeStage=3;Owner()->frameCounter=77;Owner()->cursors[1].index=91;
        g_SecondaryDialogueSession=0;
    }
}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Setup(5,0,2);Snapshot();g_SecondaryDialogueSession=0;++cases;
    assert(static_cast<ReplayInputPlaybackView *>(0)->ReadFrame()==1);Check();
    Read(5,-1,2,-1);Read(0,0,2,-1);Read(1,0,2,-1);Read(29,0,2,-1);Read(30,0,2,-1);
    Read(-30,0,2,-1);Read(-29,0,2,-1);
    Read(5,1,1,-1);Read(5,0,-1,-1);Read(INT_MAX,INT_MAX,INT_MAX,-1);
    Read(5,0,2,3);Read(5,0,2,3,true,true);
    Read(5,0,2,0);Read(5,0,2,1);Read(5,0,2,2);
    Setup(5,0,2);Owner()->activeStage=-1;At<int>(storage.bytes,0x98)=0;Snapshot();++cases;
    expectedInput.current=expectedInput.pressed=expectedInput.released=0;Expected()->frameCounter=6;
    assert(Owner()->ReadFrame()==1 && !endCalls);Check();
    Setup(0,0,2);aliasInput=true;records[1][0].input=2;Snapshot();++cases;
    At<unsigned int>(expectedOwner,0x1dc)=1;Expected()->activeStage=2;
    At<unsigned int>(expectedOwner,0x1e4)=records[2][0].word2;At<unsigned int>(expectedOwner,0x1e8)=records[2][0].word4;
    Expected()->fps=samples[2][0];Expected()->cursors[2].record=records[2]+1;Expected()->cursors[2].sample=samples[2]+1;
    Expected()->cursors[2].index=1;Expected()->frameCounter=1;
    assert(Owner()->ReadFrame()==1 && !endCalls);Check();
    printf("Replay playback pointer/sentinel/reload/word-edge protocols passed (%d cases)\n",cases);
    return 0;
}
