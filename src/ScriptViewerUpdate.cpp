#include "ScriptViewerUpdate.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionRetainedPoolLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include "SecondaryActorFactory.hpp"
#include <stdlib.h>
#include <string.h>

extern const char g_ScriptViewerFilePattern[]="../../data/*.ecl";
void __cdecl ResetSessionRetainedPool();

namespace
{
struct ViewerPositionFields
{
    CameraVector position;
    int value;
};
typedef char ViewerPositionFieldsLayout[(sizeof(ViewerPositionFields)==0x10 &&
    offsetof(ViewerPositionFields,value)==0x0c)?1:-1];
__forceinline void RememberViewerSelection(MenuSelectionView *selection)
{selection->position.previous=selection->position.current;}

__forceinline SessionTaskChainsPrefixView *Chains(void *owner)
{return reinterpret_cast<SessionTaskChainsPrefixView *>(owner);}
__forceinline void ResumeViewerOwner(void *owner)
{
    SessionTaskChainsPrefixView *chains=Chains(owner);
    if(chains->updateChain) chains->updateChain->flags&=~2u;
    if(chains->drawChain) chains->drawChain->flags&=~2u;
}
__forceinline bool ViewerInput(unsigned int bit)
{return (g_InputState.pressed&bit) || (g_InputState.repeat&bit);}
__forceinline void SelectViewerEntry(MenuSelectionView &selection,int value)
{
    if(selection.position.count)
        selection.position.current=value>=selection.position.count?selection.position.count-1:value;
    else selection.position.current=0;
}
}

int ScriptViewerLifetimeView::Update()
{
    WIN32_FIND_DATAA find;
    switch(state)
    {
    case 4:
        {
            ReplayInputRepeatView *debug=reinterpret_cast<ReplayInputRepeatView *>(&g_InputState);
            debug->previous=debug->current;
            debug->current=g_InputState.current;
            UpdateReplayInputRepeatState(debug);
            debug->pressed=g_InputState.pressed;
            if(debug->pressed&0x100u)
            {
                ResumeViewerOwner(g_SecondaryActorReferences);
                ResetScriptViewerReferences();
                ResumeViewerOwner(g_SecondaryActorFiles);
                ResetSessionActorFiles();
                SecondaryMasterView *master=g_SecondaryMaster;
                ResumeViewerOwner(master);
                PrepareSecondaryMasterDestruction(master);
                SessionRetainedPoolPrefixView *pool=g_SessionRetainedPool;
                ResumeViewerOwner(pool);
                memset(pool->records,0,sizeof(pool->records));
                pool->count=0;pool->cursor=0;
                state=1;
            }
            break;
        }
    case 1:
        RememberViewerSelection(&folders);
        if(ViewerInput(0x20)) MoveMenuSelection(&folders,1);
        if(ViewerInput(0x10)) MoveMenuSelection(&folders,-1);
        switch(folders.position.current)
        {
        case 2:
            if(g_InputState.pressed&0x80001u) SetNextRuntimeMode(&g_MainRuntime,3);
            break;
        case 1:
            if(g_SecondaryMaster)
            {
                RememberViewerSelection(&entries);
                if(ViewerInput(0x80)) MoveMenuSelection(&entries,1);
                if(ViewerInput(0x40)) MoveMenuSelection(&entries,-1);
                if(g_InputState.released&0x80001u)
                {
                    SuspendScriptViewerReferences();
                    ResetScriptViewerReferences();
                    SuspendScriptViewerOwner(Chains(g_SecondaryActorFiles));
                    ResetSessionActorFiles();
                    PauseSecondaryMasterChains();
                    PrepareSecondaryMasterDestruction(g_SecondaryMaster);
                    SuspendScriptViewerHost();
                    SuspendScriptViewerOwner(Chains(g_SessionRetainedPool));
                    ResetSessionRetainedPool();
                    SecondaryActorCreationParameters parameters;
                    memset(&parameters,0,sizeof(parameters));
                    parameters.position.x=0.0f;parameters.position.y=0.0f;parameters.position.z=0.0f;
                    parameters.counterValue=10000;
                    CreateSecondaryActor(g_SecondaryMaster->program->subroutines[entries.position.current].name,&parameters);
                    state=4;
                }
            }
            break;
        case 0:
            RememberViewerSelection(&files);
            if(ViewerInput(0x80)) MoveMenuSelection(&files,1);
            if(ViewerInput(0x40)) MoveMenuSelection(&files,-1);
            if(g_InputState.pressed&0x80001u)
            {
                ReleaseSessionHost();ReleaseSessionReferences();ReleaseSessionActorFiles();
                ReleaseSessionOwner43c4();ReleaseSessionRetainedPool();
                ReleaseSessionOwner4524();DeleteSecondaryMaster();
                flags&=~2u;
                StartRuntimeWorker(&worker,reinterpret_cast<RuntimeWorkerRoutine>(LoadScriptViewerManagers),this);
                state=2;
            }
            break;
        }
        break;
    case 0:
        {
            ClearScriptNames();
            int count=0;
            HANDLE search=FindFirstFileA(g_ScriptViewerFilePattern,&find);
            if(search!=INVALID_HANDLE_VALUE)
                do {++count;} while(FindNextFileA(search,&find));
            FindClose(search);
            scriptNameCount=count;
            if(count)
            {
                scriptNames=static_cast<char **>(malloc(count*sizeof(char *)));
                search=FindFirstFileA(g_ScriptViewerFilePattern,&find);
                for(int i=0;i<count;++i)
                {
                    scriptNames[i]=static_cast<char *>(malloc(strlen(find.cFileName)+1));
                    strcpy(scriptNames[i],find.cFileName);
                    if(!FindNextFileA(search,&find)) break;
                }
                FindClose(search);
            }
            folders.position.count=3;folders.wrapEnabled=1;SelectViewerEntry(folders,0);
            files.position.count=count;files.wrapEnabled=1;SelectViewerEntry(files,0);
            entries.position.count=1;entries.wrapEnabled=1;SelectViewerEntry(entries,0);
            state=1;
            ViewerPositionFields &fields=*reinterpret_cast<ViewerPositionFields *>(unknown77c);
            fields.position.x=0.0f;fields.position.y=32.0f;fields.position.z=0.0f;
            fields.value=1000;
            break;
        }
    }
    return 1;
}

int __fastcall ScriptViewerUpdateCallback(void *context)
{return static_cast<ScriptViewerLifetimeView *>(context)->Update();}
