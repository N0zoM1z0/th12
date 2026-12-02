#include "ReplayPauseStates.hpp"
#include "ReplayMenuScore.hpp"
#include "ReplayMenuExit.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "AnimationVmFlagBit.hpp"
#include "InputBackend.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "SessionHostState.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntimeMode.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageTween.hpp"
#include <stdio.h>
#include <string.h>
#include <time.h>

void __cdecl PublishSessionScore();
extern int g_SecondaryActorDifficulty;
extern const char *g_SessionHostAssetTables[][16];

namespace
{
#pragma pack(push,4)
struct ReplayFinalHeaderFields
{
    unsigned char unknown000[0x0c];
    __time64_t timestamp;
    unsigned char unknown014[0x68-0x14];
    int variant;
};
#pragma pack(pop)
struct ReplayFinalWorkspaceFields
{
    unsigned char unknown000[0x1e9c0];
    char lastName[9];
};
typedef char ReplayFinalAuxiliaryLayout[(
    offsetof(ReplayFinalHeaderFields,timestamp)==0x0c &&
    offsetof(ReplayFinalHeaderFields,variant)==0x68 &&
    offsetof(ReplayFinalWorkspaceFields,lastName)==0x1e9c0)?1:-1];
__forceinline bool Input(unsigned int bit)
{return (g_InputState.pressed&bit) || (g_InputState.repeat&bit);}
__forceinline void Select(MenuSelectionView &selection,int value)
{
    if(selection.position.count)
        selection.position.current=value>=selection.position.count?selection.position.count-1:value<0?0:value;
    else selection.position.current=value;
}
}

void __stdcall UpdateReplayMenuModes20To26(SessionReplayOwnerView *self)
{
    ReplayPauseStateFieldsView &fields=*reinterpret_cast<ReplayPauseStateFieldsView *>(self);
    char filename[64];
    switch(fields.mode)
    {
    case 20:
        if(fields.firstTime.current<10)break;
        if(g_InputState.pressed&0x80001u)
        {
            QueueMenuSound(7);
            AnimationVmId id=fields.menuId;
            fields.mode=21;SignalSecondaryAnimationEvent(id,2);
            SetStageTimer(&fields.firstTime,0);
        }
        break;
    case 21:
        if(fields.firstTime.current<10)break;
        PublishSessionScore();
        if(g_StageResourceFlags&0x10u)
        {
            int *score=reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_ReplayRecordingWorkspace)+
                (g_SessionHostPrimarySelection*2+g_SessionHostSecondarySelection)*0x45f4+0x5a4+
                (g_SecondaryActorDifficulty*6+g_StageVariant)*8);
            if(*score<g_SecondaryActorScore)*score=g_SecondaryActorScore;
            fields.menuId=CreateReplayMenuAnimation(fields.animationFile,fields.recordingCompleted?0x74:0x75);
            fields.mode=22;fields.first.position.count=3;fields.first.wrapEnabled=1;Select(fields.first,0);
            SignalSecondaryAnimationEvent(fields.menuId,3);
            SignalSecondaryAnimationEvent(fields.menuId,static_cast<short>(fields.first.position.current+7));
            return;
        }
        InitializeReplayMenuScore(self);SetStageTimer(&fields.firstTime,0);
        if(!fields.unknown1f8)
        {
            fields.mode=25;ClearSecondaryAnimationFlagBit1(&fields.menuId.value);
            return;
        }
        fields.menuId=CreateReplayMenuAnimation(fields.animationFile,0x6f);
        fields.mode=14;fields.first.position.count=3;fields.first.wrapEnabled=1;Select(fields.first,0);
        SignalSecondaryAnimationEvent(fields.menuId,3);
        SignalSecondaryAnimationEvent(fields.menuId,static_cast<short>(fields.first.position.current+7));
        return;
    case 22:
        fields.first.position.previous=fields.first.position.current;
        if(Input(0x10))MoveMenuSelection(&fields.first,-1);
        if(Input(0x20))MoveMenuSelection(&fields.first,1);
        if(fields.first.position.previous!=fields.first.position.current)
        {
            SignalSecondaryAnimationEvent(fields.menuId,static_cast<short>(fields.first.position.current+7));
            QueueMenuSound(10);
        }
        if(g_InputState.pressed&0x80001u)
        {
            SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(&fields.menuId.value,fields.first.position.current+0x6b),6);
            QueueMenuSound(7);
            fields.mode=26;SetStageTimer(&fields.firstTime,0);PublishSessionScore();
            switch(fields.first.position.current)
            {
            case 0:case 2:
                fields.mode=26;SetStageTimer(&fields.firstTime,0);QueueMenuSound(7);
                break;
            case 1:
                fields.mode=23;SetStageTimer(&fields.firstTime,0);
                ClearSecondaryAnimationFlagBit1(&fields.menuId.value);
                PushMenuSelection(&fields.first);
                fields.first.position.count=25;fields.first.wrapEnabled=1;Select(fields.first,0);
                for(int i=0;i<25;++i)
                {
                    sprintf(filename,g_ReplayMenuSlotFilename,i+1);
                    fields.replays[i]=LoadReplayMenuSlot(filename);
                }
                break;
            }
        }
        if(g_InputState.pressed&0x102u)
        {
            QueueMenuSound(9);
            if(fields.first.position.current==0)return;
            Select(fields.first,0);
            SignalSecondaryAnimationEvent(fields.menuId,static_cast<short>(fields.first.position.current+7));
        }
        break;
    case 23:
        if(fields.firstTime.current<10)break;
        fields.first.position.previous=fields.first.position.current;
        if(Input(0x10))MoveMenuSelection(&fields.first,-1);
        if(Input(0x20))MoveMenuSelection(&fields.first,1);
        if(fields.first.position.previous!=fields.first.position.current)QueueMenuSound(10);
        if(g_InputState.pressed&0x80001u)
        {
            fields.mode=24;SetStageTimer(&fields.firstTime,0);
            Select(fields.second,0);fields.second.position.count=91;fields.second.wrapEnabled=1;
            if(fields.recordingCompleted && !(g_StageResourceFlags&0x10u))
            {
                void *&header=g_ReplaySession->payload;
                _time64(&reinterpret_cast<ReplayFinalHeaderFields *>(header)->timestamp);
                reinterpret_cast<ReplayFinalHeaderFields *>(header)->variant=8;
            }
            else
            {
                void *&header=g_ReplaySession->payload;
                _time64(&reinterpret_cast<ReplayFinalHeaderFields *>(header)->timestamp);
                reinterpret_cast<ReplayFinalHeaderFields *>(header)->variant=g_StageVariant;
            }
            strcpy(fields.name,reinterpret_cast<ReplayFinalWorkspaceFields *>(g_ReplayRecordingWorkspace)->lastName);
            fields.nameLength=0;
            if(strcmp(fields.name,g_ReplayMenuDefaultName))MoveMenuSelection(&fields.second,-1);
            int length=8;
            for(;length>0;--length)if(fields.name[length-1]!=' ')break;
            fields.nameLength=length;QueueMenuSound(7);
            return;
        }
        if(g_InputState.pressed&0x102u)
        {
            fields.mode=22;SetStageTimer(&fields.firstTime,0);
            SetSecondaryAnimationFlagBit1(&fields.menuId.value);
            PopMenuSelection(&fields.first);fields.first.position.count=3;fields.first.wrapEnabled=1;
            SignalSecondaryAnimationEvent(fields.menuId,static_cast<short>(fields.first.position.current+7));
            for(int i=0;i<25;++i){delete fields.replays[i];fields.replays[i]=0;}
            fields.mode=22;SetStageTimer(&fields.firstTime,0);QueueMenuSound(9);
            return;
        }
        break;
    case 24:
        if(fields.firstTime.current<10)break;
        fields.second.position.previous=fields.second.position.current;
        if(Input(0x10))MoveMenuSelection(&fields.second,-13);
        if(Input(0x20))MoveMenuSelection(&fields.second,13);
        if(Input(0x40))MoveMenuSelection(&fields.second,fields.second.position.current%13==0?12:-1);
        if(Input(0x80))MoveMenuSelection(&fields.second,fields.second.position.current%13==12?-12:1);
        if(fields.second.position.previous!=fields.second.position.current)QueueMenuSound(10);
        if(g_InputState.pressed&0x80001u)
        {
            int character=fields.second.position.current;
            if(character<88)
            {
                if(fields.nameLength<8)
                {
                    fields.name[fields.nameLength]=g_ReplayMenuCharacters[character];++fields.nameLength;
                    if(fields.nameLength>=8)SelectMenuItem(90,&fields.second.position);
                }
                else fields.name[fields.nameLength-1]=g_ReplayMenuCharacters[character];
            }
            else if(character==88)
            {
                if(fields.nameLength<8)
                {
                    fields.name[fields.nameLength]=' ';++fields.nameLength;
                    if(fields.nameLength>=8)SelectMenuItem(90,&fields.second.position);
                }
                else fields.name[fields.nameLength-1]=' ';
            }
            else if(character==89)
            {
                if(fields.nameLength){--fields.nameLength;fields.name[fields.nameLength]=' ';QueueMenuSound(9);}
                return;
            }
            else if(character==90)
            {
                QueueMenuSound(18);
                sprintf(filename,g_ReplayMenuSlotFilename,fields.first.position.current+1);
                DeleteReplayMenuSlot(fields.replays[fields.first.position.current]);
                SaveReplayMenuSlot(filename,fields.name,0);
                int slot=fields.first.position.current;
                fields.replays[slot]=LoadReplayMenuSlot(filename);
                fields.mode=23;SetStageTimer(&fields.firstTime,0);
                strcpy(reinterpret_cast<ReplayFinalWorkspaceFields *>(g_ReplayRecordingWorkspace)->lastName,fields.name);
                return;
            }
            QueueMenuSound(7);
        }
        if(g_InputState.pressed&0x102u)
        {
            QueueMenuSound(9);
            if(!fields.nameLength){fields.mode=23;SetStageTimer(&fields.firstTime,0);return;}
            --fields.nameLength;fields.name[fields.nameLength]=' ';
        }
        break;
    case 25:
        if(fields.firstTime.current<10)break;
        if(!fields.unknown1f8)
        {
            fields.second.position.previous=fields.second.position.current;
            if(Input(0x10))MoveMenuSelection(&fields.second,-13);
            if(Input(0x20))MoveMenuSelection(&fields.second,13);
            if(Input(0x40))MoveMenuSelection(&fields.second,fields.second.position.current%13==0?12:-1);
            if(Input(0x80))MoveMenuSelection(&fields.second,fields.second.position.current%13==12?-12:1);
            if(fields.second.position.previous!=fields.second.position.current)QueueMenuSound(10);
        }
        if(g_InputState.pressed&0x80001u)
        {
            if(fields.unknown1f8)goto RebuildChoices;
            int character=fields.second.position.current;
            if(character<88)
            {
                if(fields.nameLength<8)
                {
                    fields.name[fields.nameLength]=g_ReplayMenuCharacters[character];++fields.nameLength;
                    if(fields.nameLength>=8)SelectMenuItem(90,&fields.second.position);
                }
                else fields.name[fields.nameLength-1]=g_ReplayMenuCharacters[character];
            }
            else if(character==88)
            {
                if(fields.nameLength<8)
                {
                    fields.name[fields.nameLength]=' ';++fields.nameLength;
                    if(fields.nameLength>=8)SelectMenuItem(90,&fields.second.position);
                }
                else fields.name[fields.nameLength-1]=' ';
            }
            else if(character==89)
            {
                if(!fields.nameLength)return;
                --fields.nameLength;fields.name[fields.nameLength]=' ';
            }
            else if(character==90)
            {
                unsigned char *workspace=reinterpret_cast<unsigned char *>(g_ReplayRecordingWorkspace);
                strcpy(reinterpret_cast<char *>(workspace+
                    (g_SessionHostPrimarySelection*2+g_SessionHostSecondarySelection)*0x45f4+0x1e+
                    (g_SecondaryActorDifficulty*10+fields.first.position.current)*0x1c),fields.name);
                strcpy(reinterpret_cast<ReplayFinalWorkspaceFields *>(workspace)->lastName,fields.name);
                goto RebuildChoices;
            }
            QueueMenuSound(7);
            return;
        }
        if(g_InputState.pressed&0x102u)
        {
            if(fields.first.position.current<0)goto RebuildChoices;
            if(!fields.nameLength)return;
            QueueMenuSound(9);--fields.nameLength;fields.name[fields.nameLength]=' ';
        }
        break;
    RebuildChoices:
        fields.menuId=CreateReplayMenuAnimation(fields.animationFile,0x74);
        SetSecondaryAnimationFlagBit1(&fields.menuId.value);
        fields.mode=22;fields.first.position.count=3;fields.first.wrapEnabled=1;Select(fields.first,0);
        SignalSecondaryAnimationEvent(fields.menuId,3);
        SignalSecondaryAnimationEvent(fields.menuId,static_cast<short>(fields.first.position.current+7));
        return;
    case 26:
        if(fields.firstTime.current<12)break;
        CloseReplayMenuAnimations(self);fields.mode=27;
        switch(fields.first.position.current)
        {
        case 0:case 1:SetNextRuntimeMode(&g_MainRuntime,4);break;
        case 2:
            if(static_cast<int>(g_StageVariant)>=7)
            {
                g_SessionHostAssetTable=g_SessionHostAssetTables[7];
                g_StageVariant=7;g_NextStageVariant=7;
            }
            reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode=10;
            break;
        }
        break;
    }
}
