#include "ReplayPauseStates.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "AnimationVmFlagBit.hpp"
#include "InputBackend.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "MainRuntimeMode.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageTween.hpp"
#include <stdio.h>
#include <string.h>
#include <time.h>

namespace
{
struct ReplayMenuSessionFields
{
    unsigned char unknown000[0x74];
    int selector;
};
#pragma pack(push,4)
struct ReplayMenuHeaderFields
{
    unsigned char unknown000[0x0c];
    __time64_t timestamp;
    unsigned char unknown014[0x68-0x14];
    int variant;
};
#pragma pack(pop)
struct ReplayMenuWorkspaceFields
{
    unsigned char unknown000[0x1e9c0];
    char lastName[9];
};
typedef char ReplayMenuAuxiliaryLayout[(
    offsetof(ReplayMenuSessionFields,selector)==0x74 &&
    offsetof(ReplayMenuHeaderFields,timestamp)==0x0c &&
    offsetof(ReplayMenuHeaderFields,variant)==0x68 &&
    offsetof(ReplayMenuWorkspaceFields,lastName)==0x1e9c0)?1:-1];
__forceinline void Exclude(MenuSelectionView &selection,int row)
{
    selection.excluded[selection.excludedCount++]=row;
}
// The menu handlers read and write their owner through small inline helpers.
__forceinline unsigned int PressedBits(unsigned int bit)
{return g_InputState.pressed&bit;}
__forceinline unsigned int RepeatedBits(unsigned int bit)
{return g_InputState.repeat&bit;}
__forceinline bool Input(unsigned int bit)
{return PressedBits(bit) || RepeatedBits(bit);}
__forceinline int Select(MenuSelectionView &selection,int value)
{
    if(selection.position.count)
        selection.position.current=value>=selection.position.count?selection.position.count-1:value<0?0:value;
    else selection.position.current=value;
    return selection.position.current;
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
__forceinline bool Waiting(const StageTimerView &timer,int frames)
{return timer.current<frames;}
__forceinline void ResetTimer(StageTimerView &timer)
{SetStageTimer(&timer,0);}
__forceinline void Move(MenuSelectionView &menu,int delta)
{MoveMenuSelection(&menu,delta);}
}

void __stdcall UpdateReplayMenuModes1To11(SessionReplayOwnerView *self)
{
    ReplayPauseStateFieldsView &fields=*reinterpret_cast<ReplayPauseStateFieldsView *>(self);
    char filename[64];
    switch(fields.mode)
    {
    case 1:
        if(Waiting(fields.firstTime,10))break;
        fields.mode=3;fields.first.position.count=4;
        if(reinterpret_cast<ReplayMenuSessionFields *>(g_SecondaryDialogueSession)->selector)
            Exclude(fields.first,2);
        fields.first.wrapEnabled=1;Select(fields.first,0);
        SignalSelected(fields.menuId,fields.first);
        fields.endMenu=0;
        break;
    case 2:
        if(Waiting(fields.firstTime,10))break;
        fields.mode=3;fields.first.position.count=4;
        Exclude(fields.first,2);
        Exclude(fields.first,0);
        fields.first.wrapEnabled=1;Select(fields.first,1);
        SignalSelected(fields.menuId,fields.first);
        fields.endMenu=1;
        break;
    case 3:
        {
        MenuSelectionView &menu=fields.first;
        NavigateList(menu);
        if(menu.position.previous!=menu.position.current)
        {
            SignalSelected(fields.menuId,menu);
            QueueMenuSound(10);
        }
        }
        if(Pressed(0x80001u))
        {
            QueueMenuSound(7);
            switch(fields.first.position.current)
            {
            case 0:
                SignalSecondaryAnimationEvent(fields.backgroundId,1);
                SignalSecondaryAnimationEvent(fields.menuId,1);fields.mode=4;
                break;
            case 1:
                SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(&fields.menuId.value,0x5b),6);
                fields.mode=reinterpret_cast<ReplayMenuSessionFields *>(g_SecondaryDialogueSession)->selector?4:5;
                break;
            case 2:
                SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(&fields.menuId.value,0x5c),6);
                fields.mode=7;
                break;
            case 3:
                SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(&fields.menuId.value,0x5d),6);
                fields.mode=5;
                fields.mode=reinterpret_cast<ReplayMenuSessionFields *>(g_SecondaryDialogueSession)->selector?4:5;
                break;
            }
            ResetTimer(fields.firstTime);
        }
        if(!fields.endMenu && (g_InputState.pressed&0x200000u))
        {
            QueueMenuSound(7);
            SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(&fields.menuId.value,0x5d),6);
            SetMode(fields,4);Select(fields.first,3);
            SignalSecondaryAnimationEvent(fields.backgroundId,1);
        }
        if(g_InputState.pressed&0x10000u)
        {
            QueueMenuSound(7);
            SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(&fields.menuId.value,0x5b),6);
            SetMode(fields,4);Select(fields.first,1);
        }
        if(fields.endMenu)break;
        goto EscapePause;
    case 5:case 7:
        if(Waiting(fields.firstTime,20))break;
        if(fields.firstTime.current==20)
        {
            PushMenuSelection(&fields.first);
            fields.first.position.count=2;fields.first.wrapEnabled=1;Select(fields.first,1);
            SignalSecondaryAnimationEvent(fields.menuId,14);
        }
        if(Waiting(fields.firstTime,30))break;
        if(fields.firstTime.current==30)
            SignalSecondaryAnimationEvent(fields.menuId,static_cast<short>(fields.first.position.current+15));
        {
        MenuSelectionView &menu=fields.first;
        NavigateList(menu);
        if(menu.position.previous!=menu.position.current)
        {
            SignalSecondaryAnimationEvent(fields.menuId,static_cast<short>(menu.position.current+15));
            QueueMenuSound(10);
        }
        }
        if(Pressed(0x80001u))
        {
            switch(fields.first.position.current)
            {
            case 0:
                SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(&fields.menuId.value,0x64),6);
                fields.mode=fields.mode==7?8:6;QueueMenuSound(7);
                break;
            case 1:
                SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(&fields.menuId.value,0x65),6);
                fields.mode=6;QueueMenuSound(9);
                break;
            }
            ResetTimer(fields.firstTime);
        }
        if(Pressed(0x102u))
        {
            QueueMenuSound(9);
            switch(fields.first.position.current)
            {
            case 0:
                Select(fields.first,1);
                SignalSecondaryAnimationEvent(fields.menuId,static_cast<short>(fields.first.position.current+15));
                break;
            case 1:
                SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(&fields.menuId.value,0x65),6);
                SetMode(fields,6);
                break;
            }
        }
    EscapePause:
        if(g_InputState.pressed&0x100u)
        {
            Select(fields.first,0);
            SignalSecondaryAnimationEvent(fields.backgroundId,1);
            SignalSecondaryAnimationEvent(fields.menuId,1);
            SetMode(fields,4);
        }
        break;
    case 9:
        if(Waiting(fields.firstTime,10))break;
        {
        MenuSelectionView &menu=fields.first;
        NavigateList(menu);
        if(menu.position.previous!=menu.position.current)QueueMenuSound(10);
        }
        if(Pressed(0x80001u))
        {
            SetMode(fields,10);
            Select(fields.second,0);fields.second.position.count=91;fields.second.wrapEnabled=1;
            if(fields.recordingCompleted && !(g_StageResourceFlags&0x10u))
            {
                void *&header=g_ReplaySession->payload;
                _time64(&reinterpret_cast<ReplayMenuHeaderFields *>(header)->timestamp);
                reinterpret_cast<ReplayMenuHeaderFields *>(header)->variant=8;
            }
            else
            {
                void *&header=g_ReplaySession->payload;
                _time64(&reinterpret_cast<ReplayMenuHeaderFields *>(header)->timestamp);
                reinterpret_cast<ReplayMenuHeaderFields *>(header)->variant=g_StageVariant;
            }
            strcpy(fields.name,reinterpret_cast<ReplayMenuWorkspaceFields *>(g_ReplayRecordingWorkspace)->lastName);
            fields.nameLength=0;
            if(strcmp(fields.name,g_ReplayMenuDefaultName))Move(fields.second,-1);
            int length=8;
            for(;length>0;--length)if(fields.name[length-1]!=' ')break;
            fields.nameLength=length;QueueMenuSound(7);
            return;
        }
        if(Pressed(0x102u))
        {
            SetMode(fields,14);
            PopMenuSelection(&fields.first);fields.first.wrapEnabled=1;fields.first.position.count=4;
            SignalSelected(fields.menuId,fields.first);
            for(int i=0;i<25;++i){DeleteReplayMenuSlot(fields.replays[i]);fields.replays[i]=0;}
            fields.mode=4;Select(fields.first,1);ResetTimer(fields.firstTime);QueueMenuSound(9);
            return;
        }
        break;
    case 10:
        if(Waiting(fields.firstTime,10))break;
        {
        MenuSelectionView &second=fields.second;
        second.position.previous=second.position.current;
        if(Input(0x10))MoveMenuSelection(&second,-13);
        if(Input(0x20))MoveMenuSelection(&second,13);
        if(Input(0x40))
        {
            const int current=second.position.current;
            if(current%13!=0)MoveMenuSelection(&second,-1);
            else MoveMenuSelection(&second,12);
        }
        if(Input(0x80))
        {
            const int current=second.position.current;
            if(current%13!=12)MoveMenuSelection(&second,1);
            else MoveMenuSelection(&second,-12);
        }
        if(second.position.previous!=second.position.current)QueueMenuSound(10);
        }
        if(Pressed(0x80001u))
        {
            int character=fields.second.position.current;
            if(character<88)
            {
                if(fields.nameLength<8)
                {
                    fields.name[fields.nameLength]=g_ReplayMenuCharacters[character];++fields.nameLength;
                    if(fields.nameLength>=8)SelectMenuItem(&fields.second.position,90);
                }
                else fields.name[fields.nameLength-1]=g_ReplayMenuCharacters[character];
            }
            else if(character==88)
            {
                if(fields.nameLength<8)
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
                sprintf(filename,g_ReplayMenuSlotFilename,fields.first.position.current+1);
                DeleteReplayMenuSlot(fields.replays[fields.first.position.current]);
                SaveReplayMenuSlot(filename,fields.name,1);
                int slot=fields.first.position.current;
                fields.replays[slot]=LoadReplayMenuSlot(filename);
                SetMode(fields,9);
                strcpy(reinterpret_cast<ReplayMenuWorkspaceFields *>(g_ReplayRecordingWorkspace)->lastName,fields.name);
                return;
            }
            QueueMenuSound(7);
        }
        if(Pressed(0x102u))
        {
            QueueMenuSound(9);
            if(!fields.nameLength){SetMode(fields,9);return;}
            BackspaceName(fields);
        }
        break;
    case 6:
        if(Waiting(fields.firstTime,20))break;
        switch(fields.first.position.current)
        {
        case 0:
            SignalSecondaryAnimationEvent(fields.menuId,1);fields.mode=4;
            PopMenuSelection(&fields.first);
            break;
        case 1:
            PopMenuSelection(&fields.first);
            SignalSelected(fields.menuId,fields.first);
            SetMode(fields,3);
            return;
        }
        ResetTimer(fields.firstTime);
        break;
    case 8:
        if(Waiting(fields.firstTime,20))break;
        SetMode(fields,9);
        ClearSecondaryAnimationFlagBit1(&fields.menuId.value);
        PushMenuSelection(&fields.first);
        fields.first.position.count=25;fields.first.wrapEnabled=1;Select(fields.first,0);
        for(int number=1;number<=25;++number)
        {
            sprintf(filename,g_ReplayMenuSlotFilename,number);
            fields.replays[number-1]=LoadReplayMenuSlot(filename);
        }
        break;
    case 4:
        if(Waiting(fields.firstTime,12))break;
        fields.mode=0;
        switch(fields.first.position.current)
        {
        case 0:self->RestorePausedSession();break;
        case 1:
            SignalSecondaryAnimationEvent(fields.backgroundId,1);
            SignalSecondaryAnimationEvent(fields.menuId,1);
            SetNextRuntimeMode(&g_MainRuntime,4);
            break;
        case 3:
            SignalSecondaryAnimationEvent(fields.backgroundId,1);
            SignalSecondaryAnimationEvent(fields.menuId,1);
            reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode=
                reinterpret_cast<ReplayMenuSessionFields *>(g_SecondaryDialogueSession)->selector?11:10;
            break;
        }
        break;
    }
}
