#include "ReplayPauseStates.hpp"
#include "ReplayMenuScore.hpp"
#include "ReplayMenuExit.hpp"
#include "ScoreRecordingWorkspace.hpp"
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
__forceinline void KeepBestScore(unsigned int &best,int score)
{
    if(score>static_cast<int>(best))best=score;
}
// The menu handlers read and write their owner through small inline helpers.
__forceinline unsigned int PressedBits(unsigned int bit)
{return g_InputState.pressed&bit;}
__forceinline unsigned int RepeatedBits(unsigned int bit)
{return g_InputState.repeat&bit;}
__forceinline bool Input(unsigned int bit)
{return PressedBits(bit) || RepeatedBits(bit);}
__forceinline void Select(MenuSelectionView &selection,int value)
{
    if(selection.position.count)
        selection.position.current=value>=selection.position.count?selection.position.count-1:value<0?0:value;
    else selection.position.current=value;
}
__forceinline void NavigateNameGrid(MenuSelectionView &menu)
{
    menu.position.previous=menu.position.current;
    if(Input(0x10))MoveMenuSelection(&menu,-13);
    if(Input(0x20))MoveMenuSelection(&menu,13);
    if(Input(0x40))
    {
        const int current=menu.position.current;
        if(current%13!=0)MoveMenuSelection(&menu,-1);
        else MoveMenuSelection(&menu,12);
    }
    if(Input(0x80))
    {
        const int current=menu.position.current;
        if(current%13!=12)MoveMenuSelection(&menu,1);
        else MoveMenuSelection(&menu,-12);
    }
    if(menu.position.previous!=menu.position.current)QueueMenuSound(10);
}
__forceinline void NavigateList(MenuSelectionView &menu)
{
    menu.position.previous=menu.position.current;
    if(Input(0x10))MoveMenuSelection(&menu,-1);
    if(Input(0x20))MoveMenuSelection(&menu,1);
}
__forceinline void SignalSelected(const AnimationVmId &id,const MenuSelectionView &menu)
{
    SignalSecondaryAnimationEvent(id,static_cast<short>(menu.position.current+7));
}
__forceinline void BackspaceName(ReplayPauseStateFieldsView &fields)
{
    --fields.nameLength;fields.name[fields.nameLength]=' ';
}
__forceinline bool Pressed(unsigned int bit)
{return (g_InputState.pressed&bit)!=0;}
__forceinline void SetMode(ReplayPauseStateFieldsView &fields,unsigned int mode)
{
    fields.mode=mode;SetStageTimer(&fields.firstTime,0);
}
__forceinline ScoreRecordingWorkspaceView *ScoreWorkspace()
{return static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace);}
__forceinline ReplayFinalWorkspaceFields *NameWorkspace()
{return reinterpret_cast<ReplayFinalWorkspaceFields *>(g_ReplayRecordingWorkspace);}
__forceinline bool Waiting(const StageTimerView &timer,int frames)
{return timer.current<frames;}
__forceinline int Current(const MenuSelectionView &menu)
{return menu.position.current;}
__forceinline void HideMenu(AnimationVmId &id)
{ClearSecondaryAnimationFlagBit1(&id.value);}
__forceinline void ShowMenu(AnimationVmId &id)
{SetSecondaryAnimationFlagBit1(&id.value);}
__forceinline void ResetTimer(StageTimerView &timer)
{SetStageTimer(&timer,0);}
__forceinline void Move(MenuSelectionView &menu,int delta)
{MoveMenuSelection(&menu,delta);}
__forceinline bool NameHasRoom(const ReplayPauseStateFieldsView &fields)
{return fields.nameLength<8;}
}

void __stdcall UpdateReplayMenuModes20To26(SessionReplayOwnerView *self)
{
    ReplayPauseStateFieldsView &fields=*reinterpret_cast<ReplayPauseStateFieldsView *>(self);
    char filename[64];
    switch(fields.mode)
    {
    case 20:
        if(Waiting(fields.firstTime,10))break;
        if(Pressed(0x80001u))
        {
            QueueMenuSound(7);
            fields.mode=21;SignalSecondaryAnimationEvent(fields.menuId,2);
            ResetTimer(fields.firstTime);
        }
        break;
    case 21:
        if(Waiting(fields.firstTime,10))break;
        PublishSessionScore();
        if(g_StageResourceFlags&0x10u)
        {
            KeepBestScore(ScoreWorkspace()->
                records[g_SessionHostSecondarySelection+g_SessionHostPrimarySelection*2].
                stages[g_SecondaryActorDifficulty][g_StageVariant-1].value,g_SecondaryActorScore);
            fields.menuId=CreateReplayMenuAnimation(fields.animationFile,fields.recordingCompleted?0x74:0x75);
            fields.mode=22;fields.first.position.count=3;fields.first.wrapEnabled=1;Select(fields.first,0);
            SignalSecondaryAnimationEvent(fields.menuId,3);
            SignalSelected(fields.menuId,fields.first);
            return;
        }
        InitializeReplayMenuScore(self);ResetTimer(fields.firstTime);
        if(!fields.unknown1f8)
        {
            fields.mode=25;HideMenu(fields.menuId);
            return;
        }
        fields.menuId=CreateReplayMenuAnimation(fields.animationFile,0x6f);
        fields.mode=14;fields.first.position.count=3;fields.first.wrapEnabled=1;Select(fields.first,0);
        SignalSecondaryAnimationEvent(fields.menuId,3);
        SignalSelected(fields.menuId,fields.first);
        return;
    case 22:
        {
        MenuSelectionView &menu=fields.first;
        NavigateList(menu);
        if(menu.position.previous!=Current(menu))
        {
            SignalSelected(fields.menuId,menu);
            QueueMenuSound(10);
        }
        }
        if(Pressed(0x80001u))
        {
            int choice=Current(fields.first);
            SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(&fields.menuId.value,choice+0x6b),6);
            QueueMenuSound(7);
            SetMode(fields,26);PublishSessionScore();
            switch(Current(fields.first))
            {
            case 0:case 2:
                SetMode(fields,26);QueueMenuSound(7);
                break;
            case 1:
                SetMode(fields,23);
                HideMenu(fields.menuId);
                PushMenuSelection(&fields.first);
                fields.first.position.count=25;fields.first.wrapEnabled=1;Select(fields.first,0);
                for(int number=1;number<=25;++number)
                {
                    sprintf(filename,g_ReplayMenuSlotFilename,number);
                    fields.replays[number-1]=LoadReplayMenuSlot(filename);
                }
                break;
            }
        }
        if(Pressed(0x102u))
        {
            QueueMenuSound(9);
            if(Current(fields.first)==0)return;
            Select(fields.first,0);
            SignalSelected(fields.menuId,fields.first);
        }
        break;
    case 23:
        if(Waiting(fields.firstTime,10))break;
        {
        MenuSelectionView &menu=fields.first;
        NavigateList(menu);
        if(menu.position.previous!=Current(menu))QueueMenuSound(10);
        }
        if(Pressed(0x80001u))
        {
            SetMode(fields,24);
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
            strcpy(fields.name,NameWorkspace()->lastName);
            fields.nameLength=0;
            if(strcmp(fields.name,g_ReplayMenuDefaultName))Move(fields.second,-1);
            int length=8;
            for(;length>0;--length)if(fields.name[length-1]!=' ')break;
            fields.nameLength=length;QueueMenuSound(7);
            return;
        }
        if(Pressed(0x102u))
        {
            SetMode(fields,22);
            ShowMenu(fields.menuId);
            PopMenuSelection(&fields.first);fields.first.position.count=3;fields.first.wrapEnabled=1;
            SignalSelected(fields.menuId,fields.first);
            for(int i=0;i<25;++i){delete fields.replays[i];fields.replays[i]=0;}
            SetMode(fields,22);QueueMenuSound(9);
            return;
        }
        break;
    case 24:
        if(Waiting(fields.firstTime,10))break;
        {
        MenuSelectionView &menu=fields.second;
        NavigateNameGrid(menu);
        }
        if(Pressed(0x80001u))
        {
            int character=Current(fields.second);
            if(character<88)
            {
                if(NameHasRoom(fields))
                {
                    fields.name[fields.nameLength]=g_ReplayMenuCharacters[character];++fields.nameLength;
                    if(fields.nameLength>=8)SelectMenuItem(&fields.second.position,90);
                }
                else fields.name[fields.nameLength-1]=g_ReplayMenuCharacters[character];
            }
            else if(character==88)
            {
                if(NameHasRoom(fields))
                {
                    fields.name[fields.nameLength]=' ';++fields.nameLength;
                    if(fields.nameLength>=8)SelectMenuItem(&fields.second.position,90);
                }
                else fields.name[fields.nameLength-1]=' ';
            }
            else if(character==89)
            {
                if(fields.nameLength){BackspaceName(fields);QueueMenuSound(9);}
                return;
            }
            else if(character==90)
            {
                QueueMenuSound(18);
                sprintf(filename,g_ReplayMenuSlotFilename,Current(fields.first)+1);
                DeleteReplayMenuSlot(fields.replays[Current(fields.first)]);
                SaveReplayMenuSlot(filename,fields.name,0);
                int slot=Current(fields.first);
                fields.replays[slot]=LoadReplayMenuSlot(filename);
                SetMode(fields,23);
                strcpy(NameWorkspace()->lastName,fields.name);
                return;
            }
            QueueMenuSound(7);
        }
        if(Pressed(0x102u))
        {
            QueueMenuSound(9);
            if(!fields.nameLength){SetMode(fields,23);return;}
            BackspaceName(fields);
        }
        break;
    case 25:
        if(Waiting(fields.firstTime,10))break;
        if(!fields.unknown1f8)
        {
            {
            MenuSelectionView &menu=fields.second;
            NavigateNameGrid(menu);
            }
        }
        if(Pressed(0x80001u))
        {
            if(fields.unknown1f8)goto RebuildChoices;
            int character;character=Current(fields.second);
            if(character<88)
            {
                if(NameHasRoom(fields))
                {
                    fields.name[fields.nameLength]=g_ReplayMenuCharacters[character];++fields.nameLength;
                    if(fields.nameLength>=8)SelectMenuItem(&fields.second.position,90);
                }
                else fields.name[fields.nameLength-1]=g_ReplayMenuCharacters[character];
            }
            else if(character==88)
            {
                if(NameHasRoom(fields))
                {
                    fields.name[fields.nameLength]=' ';++fields.nameLength;
                    if(fields.nameLength>=8)SelectMenuItem(&fields.second.position,90);
                }
                else fields.name[fields.nameLength-1]=' ';
            }
            else if(character==89)
            {
                if(!fields.nameLength)return;
                BackspaceName(fields);
            }
            else if(character==90)
            {
                strcpy(ScoreWorkspace()->
                    records[g_SessionHostPrimarySelection*2+g_SessionHostSecondarySelection].
                    entries[g_SecondaryActorDifficulty][Current(fields.first)].name,fields.name);
                strcpy(ScoreWorkspace()->metadata.name,fields.name);
            RebuildChoices:
                fields.menuId=CreateReplayMenuAnimation(fields.animationFile,0x74);
                ShowMenu(fields.menuId);
                fields.mode=22;fields.first.position.count=3;fields.first.wrapEnabled=1;Select(fields.first,0);
                SignalSecondaryAnimationEvent(fields.menuId,3);
                SignalSelected(fields.menuId,fields.first);
                return;
            }
            QueueMenuSound(7);
            return;
        }
        if(Pressed(0x102u))
        {
            if(Current(fields.first)>=0)
            {
                if(!fields.nameLength)return;
                QueueMenuSound(9);BackspaceName(fields);
                break;
            }
            goto RebuildChoices;
        }
        break;
    case 26:
        if(Waiting(fields.firstTime,12))break;
        CloseReplayMenuAnimations(self);fields.mode=27;
        switch(Current(fields.first))
        {
        case 0:SetNextRuntimeMode(&g_MainRuntime,4);break;
        case 1:SetNextRuntimeMode(&g_MainRuntime,4);break;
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
