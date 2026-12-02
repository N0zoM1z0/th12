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
extern const char g_ReplaySaveDirectory[]="build/tests/replay-menu-files/replay";
extern const char g_ReplaySlotDiskPath[]="build/tests/replay-menu-files/replay/%s";
extern const char g_ReplaySaveTitle[]="Replay information\n",g_ReplaySaveVersion[]="1.00b",g_ReplaySaveVersionFormat[]="Version %s\n";
extern const char g_ReplaySaveNameFormat[]="Name %s\n",g_ReplaySaveDateFormat[]="Date %02d/%02d/%02d %02d:%02d\n";
extern const char g_ReplaySavePlayerFormat[]="Player %s\n",g_ReplaySaveRankFormat[]="Rank %s\n";
extern const char g_ReplaySaveExtraClear[]="ExtraClear\n",g_ReplaySaveAllClear[]="AllClear\n",g_ReplaySaveExtra[]="Extra\n";
extern const char g_ReplaySaveStageFormat[]="Stage %d\n",g_ReplaySaveRangeFormat[]="Stage %d-%d\n";
extern const char g_ReplaySaveScoreFormat[]="Score %d\n",g_ReplaySaveSlowFormat[]="Slow %.2f\n",g_ReplaySaveComment[]="Comment";
extern const char *const g_TitleReplayPlayerNames[]={"P0","P1","P2","P3"};
extern const char *const g_TitleReplayDifficultyNames[]={"D0","D1","D2","D3"};
#include "InputBackend.hpp"
#include "ReplayInputRecording.hpp"
#include "MainRuntimeMode.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "AnimationVmFlagBit.hpp"
#include "SecondaryQuantizedReferencePosition.hpp"
InputStateView g_InputState;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
void *g_SessionOwner4510;
unsigned int g_StageResourceFlags,g_StageVariant;
float g_AnimationTimeScale=1.0f;
ChainManagerView *g_ChainManager;
SessionSettingsPrefixView g_SessionSettings;
SecondaryActorReferencesView *g_SecondaryActorReferences;
unsigned char workspace[0x1e9d0];
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace=reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(workspace);
extern const char g_ReplayMenuSlotFilename[]="th12_%.2d.rpy";
extern const char g_ReplayMenuDefaultName[]="        ";
extern const char g_ReplayMenuCharacters[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+-=.,!?@:;[]()_/{}|~^#$%&*   ";
namespace
{
union MenuStorage {double alignment;unsigned char bytes[0x2e0];} menu,other;
#pragma pack(push,4)
struct Timing {unsigned char opaque[0x24];double numerator,denominator;} timing;
#pragma pack(pop)
ReplaySessionView *recording;
int cases,sounds,clearCalls;
ReplayPauseStateFieldsView &M(){return *reinterpret_cast<ReplayPauseStateFieldsView *>(menu.bytes);}
SessionReplayOwnerView *Self(){return reinterpret_cast<SessionReplayOwnerView *>(menu.bytes);}
void Setup(int stageCount,bool rollover=false)
{
    memset(&menu,0,sizeof(menu));memset(&other,0x77,sizeof(other));memset(&g_MainRuntime,0,sizeof(g_MainRuntime));memset(&g_InputState,0,sizeof(g_InputState));
    assert(&g_ReplayCompressionRoot==&g_ReplayCompressionNodes[8192].right);
    assert(reinterpret_cast<unsigned char *>(g_ReplayCompressionWindow)-reinterpret_cast<unsigned char *>(g_ReplayCompressionNodes)==0x18010);
    memset(workspace,0,sizeof(workspace));
    g_InputRuntimeFlags=0;g_FileCriticalDepth=0;g_StageResourceFlags=0;g_SharedFile=INVALID_HANDLE_VALUE;
    g_SessionOwner4510=other.bytes;g_SecondaryDialogueSession=0;g_ChainManager=0;sounds=clearCalls=0;
    timing.numerator=3;timing.denominator=4;g_PauseRecordTiming=reinterpret_cast<PauseRecordTimingView *>(&timing);
    recording=new ReplaySessionView;g_ReplaySession=recording;
    recording->metadata=malloc(0x24);memset(recording->metadata,0,0x24);
    ReplaySlotDiskHeaderView *disk=static_cast<ReplaySlotDiskHeaderView *>(recording->metadata);disk->signature=0x72323174;disk->version=4;
    recording->payload=malloc(0x70);memset(recording->payload,0,0x70);
    static_cast<ReplaySavePayloadHeaderView *>(recording->payload)->timestamp=123456789;
    static_cast<ReplaySavePayloadHeaderView *>(recording->payload)->primarySelection=1;
    static_cast<ReplaySavePayloadHeaderView *>(recording->payload)->secondarySelection=1;
    static_cast<ReplaySavePayloadHeaderView *>(recording->payload)->difficulty=2;
    for(int i=0;i<stageCount;++i)
    {
        int index=1+i*2;
        ReplaySlotStageHeaderView *stage=static_cast<ReplaySlotStageHeaderView *>(malloc(0xa0));memset(stage,0,0xa0);stage->index=static_cast<short>(index);recording->channelBuffers[index]=stage;
        ReplayLinkView<ReplayInputChunkView> *link=recording->AllocateInputChunk(index);
        if(rollover)
        {
            for(int j=0;j<899;++j)assert(!link->value->Append(static_cast<unsigned short>(100+j),2,3));
            link->value->AppendSample(40);link->value->AppendSample(41);
        }
        else
        {
            link->value->Append(0x11,2,3);link->value->Append(0x12,4,5);link->value->AppendSample(40);
            link=recording->AllocateInputChunk(index);link->value->Append(0x21,6,7);link->value->AppendSample(41);link->value->AppendSample(42);
        }
        reinterpret_cast<ReplayPreparationFieldsView *>(recording)->currentFrameLink=link;
        reinterpret_cast<ReplayInputRecordingView *>(recording)->activeStage=index;
    }
    M().first.position.count=4;M().first.wrapEnabled=1;M().first.excludedCount=0;
    M().second.position.count=91;M().second.wrapEnabled=1;M().second.excludedCount=0;
    M().firstTime.flags=1;M().firstTime.scale=&g_AnimationTimeScale;
    M().menuId.value=17;M().backgroundId.value=19;strcpy(M().name,"ABCDEF  ");M().nameLength=6;
}
void CheckLoaded(ReplaySessionView *loaded,int stageCount,bool rollover)
{
    assert(loaded && loaded!=recording && g_ReplaySession==recording);
    ReplaySlotReaderFieldsView &fields=*reinterpret_cast<ReplaySlotReaderFieldsView *>(loaded);
    ReplaySavePayloadHeaderView *header=reinterpret_cast<ReplaySavePayloadHeaderView *>(fields.payload);
    assert(!memcmp(header,recording->payload,0x70));
    assert(fields.metadata->signature==0x72323174 && fields.metadata->version==4 && header->stageCount==stageCount);
    assert(!memcmp(header->name,"ABCDEF  ",8) && header->score==7654321 && header->slowRate==25.0f);
    for(int i=0;i<stageCount;++i)
    {
        int index=1+i*2;ReplayPlaybackCursorView &cursor=fields.cursors[index];
        ReplaySlotStageHeaderView *stage=reinterpret_cast<ReplaySlotStageHeaderView *>(cursor.header);
        int records=rollover?900:i==stageCount-1?4:3;int samples=rollover?2:3;
        assert(!memcmp(stage,recording->channelBuffers[index],0xa0));
        assert(stage && stage->index==index && stage->recordCount==records && stage->dataBytes==static_cast<unsigned int>(records*6+samples));
        assert(cursor.recordStart==reinterpret_cast<ReplayInputRecordView *>(reinterpret_cast<unsigned char *>(stage)+0xa0));
        assert(cursor.sampleStart==reinterpret_cast<unsigned char *>(cursor.recordStart+records));
        assert(!cursor.record && !cursor.sample && !cursor.index);
        if(rollover){for(int j=0;j<899;++j)assert(cursor.recordStart[j].input==100+j && cursor.recordStart[j].word2==2 && cursor.recordStart[j].word4==3);}
        else
        {
            ReplayInputRecordView wanted[4]={{0x11,2,3},{0x12,4,5},{0x21,6,7},{0xffff,0xffff,0xffff}};
            assert(!memcmp(cursor.recordStart,wanted,records*6));
        }
        if(i==stageCount-1){assert(cursor.recordStart[records-1].input==0xffff && cursor.recordStart[records-1].word2==0xffff && cursor.recordStart[records-1].word4==0xffff);}
        for(int j=0;j<samples;++j)assert(cursor.sampleStart[j]==40+j);
    }
}
void Release(const char *filename)
{
    for(int i=0;i<25;++i)DeleteReplayMenuSlot(M().replays[i]);
    assert(g_ReplaySession==recording);delete recording;assert(!g_ReplaySession);
    char path[256];sprintf(path,g_ReplaySlotDiskPath,filename);assert(!remove(path));
    for(unsigned int i=0;i<sizeof(other.bytes);++i)assert(other.bytes[i]==0x77);
}
void SaveMenu(int stageCount,bool rollover=false,bool repeat=false)
{
    Setup(stageCount,rollover);M().mode=10;M().firstTime.current=10;M().first.position.current=2;M().second.position.current=90;g_InputState.pressed=1;
    ++cases;UpdateReplayMenuModes1To11(Self());
    assert(M().mode==9 && M().firstTime.current==0 && M().firstTime.previous==-1 && sounds==1);
    CheckLoaded(M().replays[2],stageCount,rollover);assert(reinterpret_cast<ReplaySaveFlagsView *>(recording)->flags&1);
    if(rollover)assert(recording->chunkCount==2 && !reinterpret_cast<ReplayPreparationFieldsView *>(recording)->currentFrameLink->value->Append(0x55,2,3));
    if(repeat)
    {
        M().mode=10;M().firstTime.current=10;M().second.position.current=90;++cases;UpdateReplayMenuModes1To11(Self());
        CheckLoaded(M().replays[2],stageCount,false);assert(sounds==2);
    }
    Release("th12_03.rpy");
}
void SlotLoadMenu()
{
    Setup(1);assert(!SaveReplayMenuSlot("th12_05.rpy",M().name,1));
    M().mode=8;M().firstTime.current=20;++cases;UpdateReplayMenuModes1To11(Self());
    assert(M().mode==9 && M().first.position.count==25 && M().first.depth==1 && M().firstTime.current==0 && clearCalls==1);
    for(int i=0;i<25;++i)if(i==4)CheckLoaded(M().replays[i],1,false);else assert(!M().replays[i]);
    Release("th12_05.rpy");
}
}
// Explicit boundaries outside this file/codec path; actual services below never use them.
void __cdecl InputAcquireHook(const char *,...){ }
void __stdcall UnregisterChainElement(ChainManagerView *,ChainElement *){assert(false);}
unsigned char *__stdcall LoadResourceFile(const char *,unsigned int *,int){assert(false);return 0;}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId,short){assert(false);}
AnimationVmId __stdcall FindSecondaryAnimationByScript(unsigned int *,int){assert(false);return AnimationVmId(0);}
void __stdcall ClearSecondaryAnimationFlagBit1(const unsigned int *id){assert(*id==17);++clearCalls;}
void __stdcall QueueMenuSound(int value){assert(value==18);++sounds;}
void SessionReplayOwnerView::RestorePausedSession(){assert(false);}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    SaveMenu(1);SaveMenu(2);SaveMenu(1,false,true);SaveMenu(1,true);SlotLoadMenu();
    printf("Replay menu actual file/codec round trips passed (%d cases)\n",cases);return 0;
}
