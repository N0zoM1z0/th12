#include "ReplayMenuSlotSave.hpp"
#include "ReplayUserBlock.hpp"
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
inline void WriteToHandle(HANDLE file,const void *data,unsigned int size)
{
    DWORD written;WriteFile(file,data,size,&written,0);
    if(written!=size){CloseHandle(g_SharedFile);Unlock();}
}
inline void Write(const void *data,unsigned int size)
{
    HANDLE file=g_SharedFile;
    if(file!=INVALID_HANDLE_VALUE)WriteToHandle(file,data,size);
}
inline int Records(ReplayInputChunkView *chunk)
{return static_cast<int>(chunk->recordEnd-chunk->records);}
inline int Samples(ReplayInputChunkView *chunk)
{return static_cast<int>(chunk->cursor18a0-chunk->storage151c);}
inline unsigned int FinishUserBlock(ReplayUserBlockHeaderView *header,char *end)
{
    char *buffer=reinterpret_cast<char *>(header);
    int remainder=static_cast<int>(end-buffer)%4;
    if(remainder)end+=4-remainder;
    unsigned int size=static_cast<unsigned int>(end-buffer);
    header->size=size;
    return size;
}
}
int __fastcall SaveReplayMenuSlot(const char *filename,const char *name,int finish)
{
    ReplaySessionView *self=g_ReplaySession;
    ReplaySaveFlagsView &state=*reinterpret_cast<ReplaySaveFlagsView *>(self);
    int first=0,last=0;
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
    int count=0,total=0x70;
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
    for(int i=0;i<8;++i)
    {
        ReplaySlotStageHeaderView *stage=static_cast<ReplaySlotStageHeaderView *>(self->channelBuffers[i]);
        if(stage)
        {
            memcpy(data+offset,stage,sizeof(*stage));offset+=sizeof(*stage);
            for(ReplayLinkView<ReplayInputChunkView> *node=self->channels[i].next;node;node=node->next)
            {
                ReplayInputChunkView *chunk=node->value;
                memcpy(data+offset,chunk->records,Records(chunk)*static_cast<int>(sizeof(ReplayInputRecordView)));
                offset+=Records(chunk)*static_cast<int>(sizeof(ReplayInputRecordView));
            }
            for(ReplayLinkView<ReplayInputChunkView> *node=self->channels[i].next;node;node=node->next)
            {
                ReplayInputChunkView *chunk=node->value;
                memcpy(data+offset,chunk->storage151c,Samples(chunk));
                offset+=Samples(chunk);
            }
        }
    }
    int compressedSize;
    unsigned char *packed=CompressReplayData(data,offset,&compressedSize);
    free(data);
    const int packedBytes=compressedSize;
    GatherXorBlocks(packed,packedBytes,0x7d,0x3a,0x40,packedBytes);
    GatherXorBlocks(packed,packedBytes,0x5e,0xe1,0x800,packedBytes);
    static_cast<ReplaySlotDiskHeaderView *>(self->metadata)->unpackedSize=offset;
    static_cast<ReplaySlotDiskHeaderView *>(self->metadata)->packedSize=packedBytes;
    static_cast<ReplaySlotDiskHeaderView *>(self->metadata)->userBlockOffset=
        static_cast<ReplaySlotDiskHeaderView *>(self->metadata)->packedSize+0x24;
    OpenSharedFileForWrite(path);
    HANDLE output=g_SharedFile;
    if(output!=INVALID_HANDLE_VALUE)
    {
        WriteToHandle(output,self->metadata,0x24);
        output=g_SharedFile;
        if(output!=INVALID_HANDLE_VALUE)WriteToHandle(output,packed,packedBytes);
    }
    if(packed)free(packed);
    ReplayUserBlockHeaderView *user=static_cast<ReplayUserBlockHeaderView *>(malloc(0xffff));
    memset(user,0,0xffff);
    char *begin=reinterpret_cast<char *>(user+1),*end=begin;
    user->signature=0x52455355u;user->type=0;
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
    ++end;
    unsigned int userSize=FinishUserBlock(user,end);
    Write(user,userSize);
    memset(user,0,0xffff);user->signature=0x52455355u;user->type=1;
    end=begin+sprintf(begin,g_ReplaySaveComment)+1;
    userSize=FinishUserBlock(user,end);
    Write(user,userSize);
    HANDLE file=g_SharedFile;free(user);
    if(file!=INVALID_HANDLE_VALUE){CloseHandle(file);Unlock();}
    state.flags|=1u;
    return 0;
}
