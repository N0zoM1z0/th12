#include "ReplayStageReuse.hpp"
#include "ReplayStartup.hpp"
#include "ReplayInputPlayback.hpp"
#include "MainRuntime.hpp"
#include "StageSceneObjects.hpp"

namespace
{
struct ReplayStageReuseRuntimeView
{
    unsigned char unknown000[0x564];
    unsigned int flags;
};
__forceinline ReplayStartupSettingsView &Settings()
{return *reinterpret_cast<ReplayStartupSettingsView *>(&g_SessionSettings);}
}

void __cdecl ReuseReplaySessionStage()
{
    ReplaySessionView *self=g_ReplaySession;
    ReplayPreparationFieldsView &fields=*reinterpret_cast<ReplayPreparationFieldsView *>(self);
    if(fields.mode==0)
    {
        ReplayStartupStageView *created=new ReplayStartupStageView;
        self->channelBuffers[g_StageVariant]=created;
        ReplayStartupStageView *stage=static_cast<ReplayStartupStageView *>(self->channelBuffers[g_StageVariant]);
        stage->seed=g_TextRandomState.seed;
        stage->index=static_cast<unsigned short>(g_StageVariant);
        g_TextRandomState.calls=0;
        stage->flags=(stage->flags&~1u)|(reinterpret_cast<ReplayStageReuseRuntimeView *>(&g_MainRuntime)->flags&1u);
        return;
    }
    if(fields.mode==1)
    {
        ReplayPlaybackCursorView &cursor=reinterpret_cast<ReplayInputPlaybackView *>(self)->cursors[g_StageVariant];
        cursor.record=cursor.recordStart;cursor.sample=cursor.sampleStart;cursor.index=-1;
        ReplayStartupStageView *stage=reinterpret_cast<ReplayStartupStageView *>(cursor.header);
        g_TextRandomState.seed=stage->seed;g_TextRandomState.calls=0;
        Settings().score=stage->score;Settings().power=stage->power;
        if(Settings().power>Settings().powerLimit)Settings().power=Settings().powerLimit;
        else if(Settings().power<Settings().step)Settings().power=Settings().step;
        Settings().value38=stage->value14;
        Settings().lives=stage->lives;Settings().lifeFragments=stage->lifeFragments;
        Settings().adjustment=stage->value2c;Settings().continueCount=stage->continueCount;
        Settings().extendIndex=reinterpret_cast<ReplayStartupStageView *>(
            reinterpret_cast<ReplayInputPlaybackView *>(self)->cursors[g_StageVariant].header)->extendIndex;
        Settings().bombs=stage->bombs;Settings().bombFragments=stage->bombFragments;
        Settings().values.values[2]=0;Settings().values.values[1]=0;Settings().values.values[0]=0;
        Settings().values.count=0;Settings().values.phase=0;
        Settings().values.Push(stage->value20);Settings().values.Push(stage->value24);Settings().values.Push(stage->value28);
    }
}
