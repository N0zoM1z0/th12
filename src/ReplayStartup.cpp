#include "ReplayStartup.hpp"
#include "ReplayInputRecording.hpp"
#include "ReplayInputPlayback.hpp"
#include "ReplayMenuSlotRead.hpp"
#include "ReplayPresentation.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include "SessionHostState.hpp"
#include "StageSceneObjects.hpp"

extern int g_SecondaryActorDifficulty;

namespace
{
struct ReplayStartupRuntimeView
{
    unsigned char unknown000[0x564];
    unsigned int flags;
};
struct ReplayStartupChainElement : ChainElement
{
    ReplayStartupChainElement()
    {
        flags&=~1u;
        callback=0;unknown0c=0;auxiliaryCallback=0;
        priority=0;link.element=this;link.next=0;link.previous=0;
    }
};
__forceinline ReplayStartupSettingsView &Settings()
{return *reinterpret_cast<ReplayStartupSettingsView *>(&g_SessionSettings);}
__forceinline ReplayStartupPayloadView *Payload(ReplaySessionView *self)
{return static_cast<ReplayStartupPayloadView *>(self->payload);}
__forceinline ChainElement *MakeChain(ChainCallback callback,void *context)
{
    ChainElement *element=new ReplayStartupChainElement;
    element->SetCallback(callback);element->context=context;
    element->flags=(element->flags&~2u)|1u;
    return element;
}
}

int __stdcall StartReplaySession(ReplaySessionView *self,int mode,const char *filename)
{
    ReplayPreparationFieldsView &fields=*reinterpret_cast<ReplayPreparationFieldsView *>(self);
    fields.mode=mode;
    if(mode==0)
    {
        g_ReplaySession=self;
        self->ClearInputChannel(g_StageVariant);
        fields.currentFrameLink=self->AllocateInputChunk(g_StageVariant);
        self->metadata=new ReplayStartupMetadataView;
        self->payload=new ReplayStartupPayloadView;
        self->channelBuffers[g_StageVariant]=new ReplayStartupStageView;
        ReplayStartupStageView *stage=static_cast<ReplayStartupStageView *>(self->channelBuffers[g_StageVariant]);
        Payload(self)->primarySelection=g_SessionHostPrimarySelection;
        Payload(self)->secondarySelection=g_SessionHostSecondarySelection;
        Payload(self)->difficulty=g_SecondaryActorDifficulty;
        Payload(self)->flags=(Payload(self)->flags&~1u)|((g_StageResourceFlags>>4)&1u);
        if(g_SecondaryDialogueSession)
            memcpy(&Payload(self)->settings,reinterpret_cast<unsigned char *>(g_SecondaryDialogueSession)+0x24,0x3c);
        stage->index=static_cast<unsigned short>(g_StageVariant);
        stage->seed=g_TextRandomState.seed;g_TextRandomState.calls=0;
        stage->flags=(stage->flags&~1u)|(reinterpret_cast<ReplayStartupRuntimeView *>(&g_MainRuntime)->flags&1u);
        if(reinterpret_cast<ReplayStartupRuntimeView *>(&g_MainRuntime)->flags)
        {stage->position.x=0;stage->position.y=0;}
        stage->score=Settings().score;stage->power=static_cast<short>(Settings().power);
        stage->value14=Settings().value38;
        stage->lives=static_cast<short>(Settings().lives);stage->lifeFragments=static_cast<short>(Settings().lifeFragments);
        stage->bombs=static_cast<short>(Settings().bombs);stage->bombFragments=static_cast<short>(Settings().bombFragments);
        stage->value20=Settings().values.values[0];stage->value24=Settings().values.values[1];stage->value28=Settings().values.values[2];
        stage->value2c=Settings().adjustment;stage->continueCount=Settings().continueCount;stage->value44=Settings().value9c;
        unsigned int value=0;
        for(int i=0;i<20;++i){stage->sequence[i]=value;value-=0x21522153u;}
        Payload(self)->continueCount=Settings().continueCount;
        ChainElement *element=MakeChain(ReplayInputRecordingCallback,self);
        AddToUpdateChain(element,11);self->updateChain=element;
        element=MakeChain(ReplayAuxiliaryUpdateCallback,self);
        AddToUpdateChain(element,28);self->auxiliaryChain=element;
        element=MakeChain(ReplayFpsDrawCallback,self);
        AddToDrawChain(element,58);self->drawChain=element;
        fields.activeStage=g_StageVariant;fields.frameCounter=static_cast<unsigned int>(-1);
        return 0;
    }
    if(mode==1)
    {
        g_ReplaySession=self;
        if(ReadReplayMenuSlot(self,filename))return -1;
        memcpy(reinterpret_cast<unsigned char *>(g_SecondaryDialogueSession)+0x24,&Payload(self)->settings,0x3c);
        ReplayPlaybackCursorView &cursor=reinterpret_cast<ReplayInputPlaybackView *>(self)->cursors[g_StageVariant];
        cursor.record=cursor.recordStart;cursor.sample=cursor.sampleStart;cursor.index=-1;
        ReplayStartupStageView *stage=reinterpret_cast<ReplayStartupStageView *>(cursor.header);
        g_SessionHostPrimarySelection=Payload(self)->primarySelection;
        g_SessionHostSecondarySelection=Payload(self)->secondarySelection;
        g_SecondaryActorDifficulty=Payload(self)->difficulty;
        g_TextRandomState.seed=stage->seed;g_TextRandomState.calls=0;
        Settings().score=stage->score;
        Settings().power=stage->power;
        if(Settings().power>Settings().powerLimit)Settings().power=Settings().powerLimit;
        else if(Settings().power<Settings().step)Settings().power=Settings().step;
        Settings().value38=stage->value14;
        Settings().lives=stage->lives;Settings().lifeFragments=stage->lifeFragments;
        Settings().bombs=stage->bombs;Settings().bombFragments=stage->bombFragments;
        Settings().values.Push(stage->value20);Settings().values.Push(stage->value24);Settings().values.Push(stage->value28);
        Settings().adjustment=stage->value2c;Settings().continueCount=stage->continueCount;
        Settings().extendIndex=reinterpret_cast<ReplayStartupStageView *>(
            reinterpret_cast<ReplayInputPlaybackView *>(self)->cursors[g_StageVariant].header)->extendIndex;
        Settings().value9c=stage->value44;
        ChainElement *element=MakeChain(ReplayInputPlaybackCallback,self);
        AddToUpdateChain(element,11);self->updateChain=element;
        element=MakeChain(ReplayAuxiliaryUpdateCallback,self);
        AddToUpdateChain(element,28);self->auxiliaryChain=element;
        element=MakeChain(ReplayFpsDrawCallback,self);
        AddToDrawChain(element,58);self->drawChain=element;
        fields.activeStage=static_cast<unsigned int>(-1);
        return 0;
    }
    if(mode==2 && ReadReplayMenuSlot(self,filename))return -1;
    return 0;
}


ReplaySessionView *__stdcall CreateReplaySession(int mode)
{
    ReplaySessionView *self=new ReplaySessionView;
    if(StartReplaySession(self,mode,g_ReplaySessionFilename))
    {delete self;return 0;}
    return self;
}
