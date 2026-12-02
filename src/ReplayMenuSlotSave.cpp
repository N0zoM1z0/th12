#include "ReplayMenuSlotSave.hpp"
#include "ReplayInputRecording.hpp"
#include "ReplayCompression.hpp"
#include "SharedFile.hpp"
#include "ByteCipher.hpp"
#include "PauseRecordRelease.hpp"
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

extern int g_SecondaryActorScore;
extern const char *const g_TitleReplayPlayerNames[],*const g_TitleReplayDifficultyNames[];
extern unsigned int g_InputRuntimeFlags;
extern CRITICAL_SECTION g_FileCriticalSection;
extern unsigned char g_FileCriticalDepth;
namespace
{
#pragma pack(push,4)
struct SaveTimingView {unsigned char unknown000[0x24];double numerator,denominator;};
#pragma pack(pop)
typedef char SaveTimingLayout[(offsetof(SaveTimingView,numerator)==0x24 &&
    offsetof(SaveTimingView,denominator)==0x2c)?1:-1];
inline void Unlock()
{
    if(g_InputRuntimeFlags&0x8000u){LeaveCriticalSection(&g_FileCriticalSection);--g_FileCriticalDepth;}
}
inline void Write(const void *data,unsigned int size)
{
    if(g_SharedFile!=INVALID_HANDLE_VALUE)
    {
        DWORD written;WriteFile(g_SharedFile,data,size,&written,0);
        if(written!=size){CloseHandle(g_SharedFile);Unlock();}
    }
}
inline int Records(ReplayInputChunkView *chunk)
{return static_cast<int>(chunk->recordEnd-chunk->records);}
inline int Samples(ReplayInputChunkView *chunk)
{return static_cast<int>(chunk->cursor18a0-chunk->storage151c);}
inline void PadUser(unsigned char *buffer,char *&end)
{
    int remainder=static_cast<int>(reinterpret_cast<unsigned char *>(end)-buffer)%4;
    if(remainder)end+=4-remainder;
    *reinterpret_cast<unsigned int *>(buffer+4)=static_cast<unsigned int>(reinterpret_cast<unsigned char *>(end)-buffer);
}
}
int __fastcall SaveReplayMenuSlot(const char *filename,const char *name,int finish)
{
    ReplaySessionView *self=g_ReplaySession;
    ReplaySaveFlagsView &state=*reinterpret_cast<ReplaySaveFlagsView *>(self);
    strcpy(static_cast<char *>(self->payload),name);
    for(int i=static_cast<int>(strlen(name));i<8;++i)static_cast<char *>(self->payload)[i]=' ';
    if(!(state.flags&1u) && finish)
    {
        ReplayInputChunkView *chunk=reinterpret_cast<ReplayPreparationFieldsView *>(self)->currentFrameLink->value;
        chunk->recordEnd->input=0xffff;chunk->recordEnd->word2=0xffff;chunk->recordEnd->word4=0xffff;
        ++chunk->recordEnd;
        if(Records(chunk)>=900)
            reinterpret_cast<ReplayPreparationFieldsView *>(self)->currentFrameLink=self->AllocateInputChunk(
                reinterpret_cast<ReplayInputRecordingView *>(self)->activeStage);
    }
    _mkdir(g_ReplaySaveDirectory);
    char path[256];sprintf(path,g_ReplaySlotDiskPath,filename);
    int first=0,last=0,count=0,total=0x70;
    for(int i=0;i<8;++i)
    {
        ReplaySlotStageHeaderView *stage=static_cast<ReplaySlotStageHeaderView *>(self->channelBuffers[i]);
        if(stage)
        {
            if(first==0)first=i;last=i;
            if(!(state.flags&1u))stage->dataBytes=0;
            total+=0xa0;
            for(ReplayLinkView<ReplayInputChunkView> *node=self->channels[i].next;node;node=node->next)
            {
                total+=Records(node->value)*6+Samples(node->value);
                if(!(state.flags&1u))
                {
                    static_cast<ReplaySlotStageHeaderView *>(self->channelBuffers[i])->dataBytes+=Records(node->value)*6+Samples(node->value);
                    static_cast<ReplaySlotStageHeaderView *>(self->channelBuffers[i])->recordCount+=Records(node->value);
                }
            }
            ++count;
        }
    }
    static_cast<ReplaySavePayloadHeaderView *>(self->payload)->stageCount=count;
    static_cast<ReplaySavePayloadHeaderView *>(self->payload)->score=g_SecondaryActorScore;
    SaveTimingView *timing=reinterpret_cast<SaveTimingView *>(g_PauseRecordTiming);
    float rate=static_cast<float>(timing->numerator/timing->denominator);
    rate=static_cast<float>(100.0-rate*100.0);
    static_cast<ReplaySavePayloadHeaderView *>(self->payload)->slowRate=rate;
    unsigned char *data=static_cast<unsigned char *>(malloc(total));
    memcpy(data,self->payload,0x70);int offset=0x70;
    for(int i=0;i<8;++i)if(self->channelBuffers[i])
    {
        memcpy(data+offset,self->channelBuffers[i],0xa0);offset+=0xa0;
        for(ReplayLinkView<ReplayInputChunkView> *node=self->channels[i].next;node;node=node->next)
        {memcpy(data+offset,node->value->records,Records(node->value)*6);offset+=Records(node->value)*6;}
        for(ReplayLinkView<ReplayInputChunkView> *node=self->channels[i].next;node;node=node->next)
        {memcpy(data+offset,node->value->storage151c,Samples(node->value));offset+=Samples(node->value);}
    }
    int compressedSize;unsigned char *packed=CompressReplayData(data,offset,&compressedSize);free(data);
    GatherXorBlocks(packed,compressedSize,0x7d,0x3a,0x40,compressedSize);
    GatherXorBlocks(packed,compressedSize,0x5e,0xe1,0x800,compressedSize);
    static_cast<ReplaySlotDiskHeaderView *>(self->metadata)->unpackedSize=offset;
    static_cast<ReplaySlotDiskHeaderView *>(self->metadata)->packedSize=compressedSize;
    *reinterpret_cast<unsigned int *>(static_cast<unsigned char *>(self->metadata)+0x0c)=
        static_cast<ReplaySlotDiskHeaderView *>(self->metadata)->packedSize+0x24;
    OpenSharedFileForWrite(path);
    Write(self->metadata,0x24);Write(packed,compressedSize);
    if(packed)free(packed);
    unsigned char *user=static_cast<unsigned char *>(malloc(0xffff));memset(user,0,0xffff);
    *reinterpret_cast<unsigned int *>(user)=0x52455355;user[8]=0;
    char *begin=reinterpret_cast<char *>(user+12),*end=begin;
    end+=sprintf(end,g_ReplaySaveTitle);
    end+=sprintf(end,g_ReplaySaveVersionFormat,g_ReplaySaveVersion);
    end+=sprintf(end,g_ReplaySaveNameFormat,static_cast<ReplaySavePayloadHeaderView *>(self->payload)->name);
    struct tm *date=_localtime64(&static_cast<ReplaySavePayloadHeaderView *>(self->payload)->timestamp);
    end+=sprintf(end,g_ReplaySaveDateFormat,date->tm_year%100,date->tm_mon+1,date->tm_mday,date->tm_hour,date->tm_min);
    ReplaySavePayloadHeaderView *header=static_cast<ReplaySavePayloadHeaderView *>(self->payload);
    end+=sprintf(end,g_ReplaySavePlayerFormat,g_TitleReplayPlayerNames[header->secondarySelection+header->primarySelection*2]);
    end+=sprintf(end,g_ReplaySaveRankFormat,g_TitleReplayDifficultyNames[static_cast<ReplaySavePayloadHeaderView *>(self->payload)->difficulty]);
    if(static_cast<ReplaySavePayloadHeaderView *>(self->payload)->variant>7)
    {if(first==7)end+=sprintf(end,g_ReplaySaveExtraClear);else end+=sprintf(end,g_ReplaySaveAllClear);}
    else if(first==last)
    {if(first==7)end+=sprintf(end,g_ReplaySaveExtra);else end+=sprintf(end,g_ReplaySaveStageFormat,first);}
    else end+=sprintf(end,g_ReplaySaveRangeFormat,first,last);
    end+=sprintf(end,g_ReplaySaveScoreFormat,static_cast<ReplaySavePayloadHeaderView *>(self->payload)->score);
    end+=sprintf(end,g_ReplaySaveSlowFormat,static_cast<double>(static_cast<ReplaySavePayloadHeaderView *>(self->payload)->slowRate));
    ++end;PadUser(user,end);Write(user,static_cast<unsigned int>(reinterpret_cast<unsigned char *>(end)-user));
    memset(user,0,0xffff);*reinterpret_cast<unsigned int *>(user)=0x52455355;user[8]=1;
    end=begin+sprintf(begin,g_ReplaySaveComment)+1;PadUser(user,end);
    Write(user,static_cast<unsigned int>(reinterpret_cast<unsigned char *>(end)-user));
    HANDLE file=g_SharedFile;free(user);
    if(file!=INVALID_HANDLE_VALUE){CloseHandle(file);Unlock();}
    state.flags|=1u;
    return 0;
}
