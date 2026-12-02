#include "ReplayMenuScore.hpp"
#include "SessionHostState.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "StageSceneLifecycle.hpp"
#include <string.h>

extern const char *g_SessionHostAssetTables[][16];
int __stdcall InsertPauseContinueScore(unsigned char *scoreBlock);

namespace
{
struct ReplayScoreCharacterFields
{
    unsigned char unknown000[8];
    unsigned char scoreBlock[0x45f4-8];
};
struct ReplayScoreWorkspaceFields
{
    ReplayScoreCharacterFields characters[6];
    unsigned char unknown1a3b8[0x1e9c0-0x1a3b8];
    char lastName[9];
};
typedef char ReplayScoreWorkspaceLayout[(
    sizeof(ReplayScoreCharacterFields)==0x45f4 &&
    offsetof(ReplayScoreCharacterFields,scoreBlock)==8 &&
    offsetof(ReplayScoreWorkspaceFields,lastName)==0x1e9c0)?1:-1];

__forceinline void Select(MenuSelectionView &selection,int value)
{
    if(selection.position.count)
        selection.position.current=value>=selection.position.count?selection.position.count-1:value<0?0:value;
    else selection.position.current=value;
}
}

void __stdcall InitializeReplayMenuScore(SessionReplayOwnerView *self)
{
    ReplayPauseStateFieldsView &fields=*reinterpret_cast<ReplayPauseStateFieldsView *>(self);
    if(g_StageVariant==7 && fields.recordingCompleted)
    {
        g_SessionHostAssetTable=g_SessionHostAssetTables[8];
        g_StageVariant=8;
        g_NextStageVariant=8;
    }
    int place=InsertPauseContinueScore(reinterpret_cast<ReplayScoreWorkspaceFields *>(g_ReplayRecordingWorkspace)->
        characters[g_SessionHostPrimarySelection*2+g_SessionHostSecondarySelection].scoreBlock);
    // The second test reads the post-call state. It does not unconditionally
    // restore the temporary stage-eight selection made above.
    if(g_StageVariant==7 && fields.recordingCompleted)
    {
        g_SessionHostAssetTable=g_SessionHostAssetTables[7];
        g_StageVariant=7;
        g_NextStageVariant=7;
    }
    if(place>=0)
    {
        fields.first.position.count=25;
        fields.first.wrapEnabled=1;
        Select(fields.first,place);
        Select(fields.second,0);
        fields.second.position.count=91;
        fields.second.wrapEnabled=1;
        strcpy(fields.name,reinterpret_cast<ReplayScoreWorkspaceFields *>(g_ReplayRecordingWorkspace)->lastName);
        fields.nameLength=0;
        if(strcmp(fields.name,g_ReplayMenuDefaultName))MoveMenuSelection(&fields.second,-1);
        int length=8;
        do
        {
            if(fields.name[length-1]!=' ')break;
            --length;
        }while(length>0);
        fields.nameLength=length;
        fields.unknown1f8=0;
    }
    else fields.unknown1f8=1;
}
