#include "ReplayMenuSlotSave.hpp"
#include "PauseRecordRelease.hpp"
#include "SharedFile.hpp"
#include "ByteCipher.hpp"
#include "ReplayCompression.hpp"
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
MainRuntimeView g_MainRuntime;HANDLE g_SharedFile=INVALID_HANDLE_VALUE;
ReplaySessionView *g_ReplaySession;PauseRecordTimingView *g_PauseRecordTiming;
unsigned int g_InputRuntimeFlags;CRITICAL_SECTION g_FileCriticalSection;unsigned char g_FileCriticalDepth;
int g_SecondaryActorScore=7654321;
extern const char g_ReplaySaveDirectory[]="build/tests/replay-menu-slot-save/replay";
extern const char g_ReplaySlotDiskPath[]="build/tests/replay-menu-slot-save/replay/%s";
extern const char g_ReplaySaveTitle[]="Replay information\n",g_ReplaySaveVersion[]="1.00b",g_ReplaySaveVersionFormat[]="Version %s\n";
extern const char g_ReplaySaveNameFormat[]="Name %s\n",g_ReplaySaveDateFormat[]="Date %02d/%02d/%02d %02d:%02d\n";
extern const char g_ReplaySavePlayerFormat[]="Player %s\n",g_ReplaySaveRankFormat[]="Rank %s\n";
extern const char g_ReplaySaveExtraClear[]="ExtraClear\n",g_ReplaySaveAllClear[]="AllClear\n",g_ReplaySaveExtra[]="Extra\n";
extern const char g_ReplaySaveStageFormat[]="Stage %d\n",g_ReplaySaveRangeFormat[]="Stage %d-%d\n";
extern const char g_ReplaySaveScoreFormat[]="Score %d\n",g_ReplaySaveSlowFormat[]="Slow %.2f\n",g_ReplaySaveComment[]="Comment";
extern const char *const g_TitleReplayPlayerNames[]={"P0","P1","P2","P3"};
extern const char *const g_TitleReplayDifficultyNames[]={"D0","D1","D2","D3"};
namespace
{
union Storage{double align;unsigned char bytes[0x2e0];} owner,other;
ReplaySavePayloadHeaderView payload;ReplaySlotDiskHeaderView disk;ReplaySlotStageHeaderView stages[8];
ReplayInputChunkView *chunks[8],*extra;unsigned char *serialized;int serializedSize,gathers,allocations,cases;
#pragma pack(push,4)
struct Timing{unsigned char unknown[0x24];double numerator,denominator;} timing;
#pragma pack(pop)
void Setup(int mask,int variant)
{
    memset(&owner,0,sizeof(owner));memset(&other,0x77,sizeof(other));memset(&payload,0,sizeof(payload));memset(&disk,0,sizeof(disk));memset(stages,0,sizeof(stages));
    g_ReplaySession=reinterpret_cast<ReplaySessionView *>(owner.bytes);g_ReplaySession->payload=&payload;g_ReplaySession->metadata=&disk;
    payload.timestamp=123456789;payload.variant=variant;payload.primarySelection=1;payload.secondarySelection=1;payload.difficulty=2;
    disk.signature=0x72323174;disk.version=4;timing.numerator=1;timing.denominator=4;g_PauseRecordTiming=reinterpret_cast<PauseRecordTimingView *>(&timing);
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));g_InputRuntimeFlags=0;g_FileCriticalDepth=0;extra=0;gathers=allocations=0;
    for(int i=0;i<8;++i)
    {
        chunks[i]=0;if(!(mask&(1<<i)))continue;
        chunks[i]=new ReplayInputChunkView;chunks[i]->records[0].input=static_cast<unsigned short>(100+i);++chunks[i]->recordEnd;
        *chunks[i]->cursor18a0++=static_cast<unsigned char>(20+i);stages[i].index=static_cast<short>(i);
        g_ReplaySession->channelBuffers[i]=&stages[i];g_ReplaySession->channels[i].next=&chunks[i]->link;
        chunks[i]->link.previous=&g_ReplaySession->channels[i];
    }
    g_SharedFile=INVALID_HANDLE_VALUE;
}
void CheckFile(const char *filename,const char *stageText)
{
    char path[256];sprintf(path,g_ReplaySlotDiskPath,filename);FILE *file=fopen(path,"rb");assert(file);
    unsigned char data[4096];size_t n=fread(data,1,sizeof(data),file);fclose(file);assert(n>40);
    assert(!memcmp(data,&disk,0x24));for(int i=0;i<16;++i)assert(data[0x24+i]==0x5a);
    unsigned int first=*reinterpret_cast<unsigned int *>(data+56);assert(!(first%4) && *reinterpret_cast<unsigned int *>(data+52)==0x52455355 && !data[60]);
    assert(strstr(reinterpret_cast<char *>(data+64),stageText) && strstr(reinterpret_cast<char *>(data+64),"Player P3") && strstr(reinterpret_cast<char *>(data+64),"Rank D2"));
    assert(*reinterpret_cast<unsigned int *>(data+52+first)==0x52455355 && data[60+first]==1 && !strcmp(reinterpret_cast<char *>(data+64+first),"Comment"));
    assert(n==52+first+*reinterpret_cast<unsigned int *>(data+56+first));remove(path);
}
void Example(int mask,int variant,const char *stageText,bool repeat=false,bool failure=false,bool finish=false)
{
    Setup(mask,variant);int expectedRecords=0,expectedSamples=0,count=0;
    if(finish)
    {
        assert(chunks[0]);reinterpret_cast<ReplayPreparationFieldsView *>(g_ReplaySession)->currentFrameLink=&chunks[0]->link;
    }
    for(int i=0;i<8;++i)if(chunks[i]){++count;expectedRecords+=1;expectedSamples+=1;}
    if(finish)++expectedRecords;
    ++cases;assert(SaveReplayMenuSlot(failure?"missing/sub.rpy":"test.rpy","ABC",finish?1:0)==0);
    assert(payload.stageCount==count && payload.score==7654321 && payload.slowRate==75.0f && !memcmp(payload.name,"ABC     ",8));
    assert(serializedSize==0x70+count*0xa0+expectedRecords*6+expectedSamples && disk.packedSize==16 && disk.unpackedSize==static_cast<unsigned int>(serializedSize));
    assert(*reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(&disk)+12)==52);
    assert(reinterpret_cast<ReplaySaveFlagsView *>(g_ReplaySession)->flags==1 && gathers==2 && !allocations);
    int offset=0x70;
    for(int i=0;i<8;++i)if(chunks[i])
    {
        assert(stages[i].recordCount==(finish && i==0?2:1) && stages[i].dataBytes==(finish && i==0?13u:7u));
        assert(!memcmp(serialized+offset,&stages[i],0xa0));offset+=0xa0;
        assert(!memcmp(serialized+offset,chunks[i]->records,stages[i].recordCount*6));offset+=stages[i].recordCount*6;
        assert(serialized[offset++]==20+i);
    }
    assert(offset==serializedSize);
    if(failure)assert(g_SharedFile==INVALID_HANDLE_VALUE);else CheckFile("test.rpy",stageText);
    if(repeat)
    {
        ++cases;gathers=0;assert(!SaveReplayMenuSlot("test.rpy","DEF",1) && gathers==2);
        for(int i=0;i<8;++i)if(chunks[i])assert(stages[i].recordCount==(finish && i==0?2:1));
        CheckFile("test.rpy",stageText);
    }
    for(int i=0;i<8;++i)delete chunks[i];delete extra;
    free(serialized);serialized=0;
}
}
void __cdecl InputAcquireHook(const char *,...){ }
ReplayLinkView<ReplayInputChunkView> *ReplaySessionView::AllocateInputChunk(int)
{++allocations;extra=new ReplayInputChunkView;return &extra->link;}
unsigned char *__stdcall CompressReplayData(const unsigned char *data,int size,int *packedSize)
{
    assert(gathers==0);free(serialized);serialized=static_cast<unsigned char *>(malloc(size));memcpy(serialized,data,size);serializedSize=size;
    *packedSize=16;unsigned char *out=static_cast<unsigned char *>(malloc(16));memset(out,0x5a,16);return out;
}
unsigned char *__stdcall GatherXorBlocks(unsigned char *data,int size,unsigned char key,unsigned char step,int block,int limit)
{
    ++gathers;assert(size==16 && limit==16 && key==(gathers==1?0x7d:0x5e) && step==(gathers==1?0x3a:0xe1) && block==(gathers==1?0x40:0x800));return data;
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Example(0,0,"Stage 0");Example(5,0,"Stage 2",true);Example(128,8,"ExtraClear");Example(10,8,"AllClear");
    Example(128,0,"Extra\n");Example(10,0,"Stage 1-3");Example(1,0,"Stage 0",false,true);Example(1,0,"Stage 0",true,false,true);
    printf("Replay slot save serialization/USER/file/state protocols passed (%d cases)\n",cases);return 0;
}
