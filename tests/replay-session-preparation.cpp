#include "ReplaySessionPreparation.hpp"
#include "SecondaryReferenceState.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ReplaySessionView *g_ReplaySession;
SecondaryActorReferencesView *g_SecondaryActorReferences;
MainRuntimeView g_MainRuntime;
unsigned int g_StageVariant;

namespace
{
struct SettingsStorage { unsigned char before[16];ReplayPreparationSettingsView value;unsigned char after[16]; } settings;
union SessionStorage { double alignment;unsigned char bytes[sizeof(ReplaySessionView)]; } sessions[2];
ReplaySessionView *owners[2];unsigned char expectedSessions[2][sizeof(ReplaySessionView)];
ReplayPreparationStageView stages[2][8],expectedStages[2][8];
unsigned char *references[2],*expectedReferences[2];
ChainElement chains[2][3];unsigned int expectedFlags[2][3];
unsigned char expectedRuntime[sizeof(MainRuntimeView)];ReplayPreparationSettingsView expectedSettings;
void *allocated[32];int allocatedCount,cases,allocationCalls,deleteCalls;
ReplayInputChunkView *watched,*created,*survivors[2];
unsigned char survivorCopies[2][sizeof(ReplayInputChunkView)];
bool tracking,mutate,throwAllocation;

template<class T> T &At(void *p,size_t offset)
{return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset);}
ReplayPreparationFieldsView &Fields(int i){return *reinterpret_cast<ReplayPreparationFieldsView *>(owners[i]);}
ReplayPreparationFieldsView &Expected(int i){return *reinterpret_cast<ReplayPreparationFieldsView *>(expectedSessions[i]);}
void Register(void *p){assert(allocatedCount<32);allocated[allocatedCount++]=p;}
void Forget(void *p)
{for(int i=0;i<allocatedCount;++i)if(allocated[i]==p){allocated[i]=allocated[--allocatedCount];return;}}
void Clean()
{
    tracking=false;watched=0;
    while(allocatedCount)delete static_cast<ReplayInputChunkView *>(allocated[allocatedCount-1]);
}
void Append(int owner,int index,ReplayInputChunkView *chunk)
{
    ReplayLinkView<ReplayInputChunkView> *tail=&owners[owner]->channels[index];
    while(tail->next)tail=tail->next;
    tail->Insert(&chunk->link);
}
void Setup(int mode,int index=1)
{
    Clean();memset(&settings,0xa5,sizeof(settings));
    const int values[][2]={{4,0x12345678},{8,0x13579bdf},{0x0c,11},{0x10,22},{0x14,33},
        {0x38,-17},{0x58,0x12340002},{0x5c,-3},{0x60,0x45670004},{0x64,0x1234ffff},
        {0x84,7},{0x8c,-91},{0x98,4},{0x9c,101}};
    for(size_t j=0;j<sizeof(values)/sizeof(values[0]);++j)At<int>(&settings.value,values[j][0])=values[j][1];
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));At<int>(&g_MainRuntime,0x55c)=1;
    memset(stages,0xa5,sizeof(stages));memset(chains,0,sizeof(chains));
    for(int i=0;i<2;++i)
    {
        memset(sessions[i].bytes,0xa5,sizeof(sessions[i].bytes));owners[i]=reinterpret_cast<ReplaySessionView *>(sessions[i].bytes);
        owners[i]->updateChain=&chains[i][0];owners[i]->auxiliaryChain=&chains[i][1];owners[i]->drawChain=&chains[i][2];
        for(int k=0;k<3;++k)chains[i][k].flags=expectedFlags[i][k]=0x10u+k;
        Fields(i).mode=mode;Fields(i).completed=19;Fields(i).frameCounter=99;Fields(i).activeStage=7;
        Fields(i).currentFrameLink=reinterpret_cast<ReplayLinkView<ReplayInputChunkView> *>(0x12340000);
        owners[i]->chunkCount=5;
        for(int j=0;j<8;++j)
        {
            owners[i]->channels[j].value=0;owners[i]->channels[j].next=0;owners[i]->channels[j].previous=0;
            owners[i]->channelBuffers[j]=&stages[i][j];
            ReplayFrameCursorView &cursor=owners[i]->cursors[j];
            cursor.frame=17+j;cursor.savedFrame=3;cursor.offset=29+j;cursor.savedOffset=4;
            cursor.unknown010=reinterpret_cast<unsigned int>(&stages[i][j]);cursor.unknown014=66;
            cursor.link.value=&cursor;cursor.link.next=0;cursor.link.previous=0;
            stages[i][j].position.x=384+128*j;stages[i][j].position.y=-256-128*j;
            stages[i][j].referenceValue=0x13572468u+j;
        }
        memset(references[i],0xa5,0xc59c);
        At<int>(references[i],0x988)=256+256*i;At<int>(references[i],0x98c)=-384-256*i;
        At<unsigned int>(references[i],0xc598)=0xabcdef01u+i;
    }
    g_ReplaySession=owners[0];g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(references[0]);
    g_StageVariant=index;tracking=mutate=throwAllocation=false;allocationCalls=deleteCalls=0;watched=created=0;
}
void Snapshot()
{
    for(int i=0;i<2;++i){memcpy(expectedSessions[i],owners[i],sizeof(*owners[i]));memcpy(expectedReferences[i],references[i],0xc59c);}
    memcpy(expectedStages,stages,sizeof(stages));memcpy(expectedRuntime,&g_MainRuntime,sizeof(g_MainRuntime));expectedSettings=settings.value;
}
void ExpectPause()
{
    if(owners[0]->updateChain)expectedFlags[0][0]|=2;
    if(owners[0]->auxiliaryChain)expectedFlags[0][1]|=2;
    if(owners[0]->drawChain)expectedFlags[0][2]|=2;
}
void Check()
{
    for(int i=0;i<2;++i)
    {
        assert(!memcmp(expectedSessions[i],owners[i],sizeof(*owners[i])));
        assert(!memcmp(expectedReferences[i],references[i],0xc59c));
        for(int k=0;k<3;++k)assert(chains[i][k].flags==expectedFlags[i][k]);
    }
    assert(!memcmp(stages,expectedStages,sizeof(stages)) && !memcmp(&settings.value,&expectedSettings,sizeof(expectedSettings)));
    assert(!memcmp(&g_MainRuntime,expectedRuntime,sizeof(g_MainRuntime)));
    for(int j=0;j<16;++j)assert(settings.before[j]==0xa5 && settings.after[j]==0xa5);
}
void ExpectedMetadata(int index)
{
    const int words[][2]={{4,0x0c},{0x38,0x14},{0x8c,0x2c},{0x84,0x38},{0x9c,0x44},{0x0c,0x20},{0x10,0x24},{0x14,0x28}};
    const int shorts[][2]={{8,0x10},{0x58,0x18},{0x5c,0x1a},{0x60,0x1c},{0x64,0x1e}};
    for(size_t j=0;j<sizeof(words)/sizeof(words[0]);++j)At<int>(&expectedStages[0][index],words[j][1])=At<int>(&settings.value,words[j][0]);
    for(size_t j=0;j<sizeof(shorts)/sizeof(shorts[0]);++j)At<unsigned short>(&expectedStages[0][index],shorts[j][1])=static_cast<unsigned short>(At<int>(&settings.value,shorts[j][0]));
}
void CheckChunk(ReplayInputChunkView *chunk,ReplayLinkView<ReplayInputChunkView> *previous)
{
    union { double align;unsigned char bytes[0x18b0]; } expected;
    memset(expected.bytes,0,sizeof(expected.bytes));
    At<void *>(expected.bytes,0x1518)=chunk;At<void *>(expected.bytes,0x18a0)=reinterpret_cast<unsigned char *>(chunk)+0x151c;
    At<void *>(expected.bytes,0x18a4)=chunk;At<void *>(expected.bytes,0x18ac)=previous;
    assert(!memcmp(chunk,expected.bytes,sizeof(expected.bytes)));
}
void Record(bool preserve,bool mutation,bool throwing)
{
    Setup(0);At<int>(&g_MainRuntime,0x564)=preserve?1:0;At<int>(&g_MainRuntime,0x55c)=preserve?0:1;
    watched=new ReplayInputChunkView;Append(0,1,watched);Fields(0).currentFrameLink=&watched->link;
    if(mutation)
    {
        survivors[0]=new ReplayInputChunkView;survivors[1]=new ReplayInputChunkView;
        survivors[0]->records[0].input=0x66;survivors[1]->records[0].input=0x77;
        Append(0,2,survivors[0]);Append(0,2,survivors[1]);
        for(int j=0;j<2;++j)memcpy(survivorCopies[j],survivors[j],sizeof(*survivors[j]));
    }
    Snapshot();ExpectPause();tracking=true;mutate=mutation;throwAllocation=throwing;bool caught=false;++cases;
    try{PrepareRuntimeSessionReplay();}catch(const std::bad_alloc &){caught=true;}
    tracking=false;assert(caught==throwing && allocationCalls==1 && deleteCalls==1);
    reinterpret_cast<ReplaySessionView *>(expectedSessions[0])->channels[1].next=0;
    if(!throwing)
    {
        const int active=mutation?3:1,channel=mutation?2:1,ref=mutation?1:0;
        Expected(0).currentFrameLink=&created->link;Expected(0).frameCounter=0;Expected(0).activeStage=active;
        reinterpret_cast<ReplaySessionView *>(expectedSessions[0])->chunkCount=6;
        if(!preserve)ExpectedMetadata(1);
        expectedStages[0][1].position.x=At<int>(references[ref],0x988);expectedStages[0][1].position.y=At<int>(references[ref],0x98c);
        expectedStages[0][1].extendIndex=settings.value.extendIndex;
        expectedStages[0][active].referenceValue=At<unsigned int>(references[ref],0xc598);
        if(mutation)
        {
            At<void *>(survivorCopies[1],0x18a8)=&created->link;
            for(int j=0;j<2;++j)assert(!memcmp(survivorCopies[j],survivors[j],sizeof(*survivors[j])));
            CheckChunk(created,&survivors[1]->link);
            assert(g_ReplaySession==owners[1] && g_StageVariant==3 && g_SecondaryActorReferences==reinterpret_cast<SecondaryActorReferencesView *>(references[1]));
        }
        else
        {
            reinterpret_cast<ReplaySessionView *>(expectedSessions[0])->channels[channel].next=&created->link;
            CheckChunk(created,&owners[0]->channels[channel]);
        }
    }
    Check();Clean();
}
void Playback(int index)
{
    Setup(1,index);Snapshot();ExpectPause();++cases;PrepareRuntimeSessionReplay();
    const ReplayPreparationStageView &stage=stages[0][index];
    Expected(0).activeStage=index;Expected(0).frameCounter=0;if(index==3)Expected(0).completed=1;
    ReplayFrameCursorView &cursor=reinterpret_cast<ReplaySessionView *>(expectedSessions[0])->cursors[index];
    cursor.savedFrame=cursor.frame;cursor.savedOffset=cursor.offset;cursor.unknown014=0;
    At<int>(expectedReferences[0],0x988)=stage.position.x;At<int>(expectedReferences[0],0x98c)=stage.position.y;
    At<float>(expectedReferences[0],0x97c)=static_cast<float>(stage.position.x/128.0);
    At<float>(expectedReferences[0],0x980)=static_cast<float>(stage.position.y/128.0);
    const int refresh[]={0x8334,0x8418,0x84fc,0x85e0,0x86c4,0x87a8,0x888c,0x8970};
    for(int j=0;j<8;++j)At<unsigned int>(expectedReferences[0],refresh[j])=1;
    At<unsigned int>(expectedReferences[0],0xc598)=stage.referenceValue;
    Check();assert(!allocationCalls && !deleteCalls);
}
}

SessionSettingsPrefixView *GetReplayPreparationSettings()
{return reinterpret_cast<SessionSettingsPrefixView *>(&settings.value);}

void *operator new(size_t bytes)
{
    if(bytes==sizeof(ReplayInputChunkView) && tracking)
    {
        ++allocationCalls;assert(deleteCalls==1);
        if(throwAllocation)throw std::bad_alloc();
        if(mutate){assert(g_StageVariant==2 && g_ReplaySession==owners[1]);g_StageVariant=3;g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(references[1]);}
    }
    void *p=malloc(bytes);if(!p)throw std::bad_alloc();
    if(bytes==sizeof(ReplayInputChunkView)){Register(p);if(tracking)created=static_cast<ReplayInputChunkView *>(p);}
    return p;
}
void operator delete(void *p)
{
    if(p==watched && tracking)
    {
        ++deleteCalls;assert(!owners[0]->channels[1].next);
        for(int j=0;j<3;++j)assert(chains[0][j].flags==(0x10u+j|2u));
        if(mutate){g_StageVariant=2;g_ReplaySession=owners[1];}
    }
    Forget(p);free(p);
}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    for(int i=0;i<2;++i){references[i]=static_cast<unsigned char *>(malloc(0xc59c));expectedReferences[i]=static_cast<unsigned char *>(malloc(0xc59c));assert(references[i] && expectedReferences[i]);}
    Record(false,false,false);Record(true,false,false);Record(false,true,false);Record(false,false,true);
    Playback(0);Playback(3);Playback(7);
    for(int mode=-1;mode<=2;mode+=3)
    {
        Setup(mode);owners[0]->updateChain=0;owners[0]->drawChain=0;Snapshot();ExpectPause();++cases;
        PrepareRuntimeSessionReplay();Expected(0).frameCounter=0;Check();assert(!allocationCalls && !deleteCalls);
    }
    Setup(2);ReplayLinkView<ReplayInputChunkView> *node=owners[1]->AllocateInputChunk(4);++cases;
    assert(node==&owners[1]->channels[4].next->value->link && owners[1]->chunkCount==6);
    CheckChunk(node->value,&owners[1]->channels[4]);Clean();
    Setup(2);ReplayInputChunkView *chunk=new ReplayInputChunkView;++cases;
    assert(!chunk->Append(0x1234,0xabcd,0x9876) && chunk->recordEnd==chunk->records+1);
    assert(chunk->records[0].input==0x1234 && chunk->records[0].word2==0xabcd && chunk->records[0].word4==0x9876);
    assert(!chunk->records[1].input && !chunk->records[1].word2 && !chunk->records[1].word4);
    chunk->recordEnd=chunk->records+899;++cases;
    assert(chunk->Append(0xffff,0x8001,0x0000)==1 && chunk->recordEnd==chunk->records+900);
    assert(chunk->records[899].input==0xffff && chunk->records[899].word2==0x8001 && !chunk->records[899].word4 && !chunk->storage151c[0]);
    Clean();
    Setup(2);chunk=new ReplayInputChunkView;++cases;
    assert(!chunk->AppendSample(0x80) && chunk->cursor18a0==chunk->storage151c+1 && chunk->storage151c[0]==0x80);
    assert(chunk->recordEnd==chunk->records && !chunk->records[0].input);
    chunk->cursor18a0=chunk->storage151c+29;++cases;
    assert(chunk->AppendSample(0xff)==1 && chunk->cursor18a0==chunk->storage151c+30 && chunk->storage151c[29]==0xff && !chunk->storage151c[30]);
    Clean();
    for(int i=0;i<2;++i){free(references[i]);free(expectedReferences[i]);}
    printf("Replay preparation recording/playback/global-reload/exception protocols passed (%d cases)\n",cases);
    return 0;
}
