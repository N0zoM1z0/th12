#include "ReplaySessionPreparation.hpp"
#include "SecondaryReferenceState.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
struct ReplayPreparationRuntime
{
    unsigned char unknown000[0x564];
    int flags;
};
struct ReplayPreparationReferences
{
    unsigned char unknown000[0xc598];
    unsigned int value;
};
typedef char ReplayPreparationRuntimeLayout[(
    offsetof(ReplayPreparationRuntime,flags)==0x564 &&
    offsetof(ReplayPreparationReferences,value)==0xc598)?1:-1];
__forceinline ReplayPreparationSettingsView &Settings()
{return *reinterpret_cast<ReplayPreparationSettingsView *>(&g_SessionSettings);}
}

int ReplayInputChunkView::Append(unsigned short input,unsigned short word2,unsigned short word4)
{
    recordEnd->input=input;
    recordEnd->word2=word2;
    recordEnd->word4=word4;
    ++recordEnd;
    return recordEnd-records>=900;
}

int ReplayInputChunkView::AppendSample(unsigned char sample)
{
    *cursor18a0=sample;
    ++cursor18a0;
    return cursor18a0-storage151c>=30;
}

ReplayLinkView<ReplayInputChunkView> *ReplaySessionView::AllocateInputChunk(int index)
{
    ReplayInputChunkView *chunk=new ReplayInputChunkView;
    ReplayLinkView<ReplayInputChunkView> *tail=&channels[index];
    ReplayLinkView<ReplayInputChunkView> *node=&chunk->link;
    while(tail->next)tail=tail->next;
    tail->Insert(node);
    ++chunkCount;
    return node;
}

void __cdecl PrepareRuntimeSessionReplay()
{
    ReplaySessionView *self=g_ReplaySession;
    ReplayPreparationFieldsView &fields=*reinterpret_cast<ReplayPreparationFieldsView *>(self);
    if(self->updateChain)self->updateChain->flags|=2u;
    if(self->auxiliaryChain)self->auxiliaryChain->flags|=2u;
    if(self->drawChain)self->drawChain->flags|=2u;
    ReplayPreparationStageView *stage;
    if(fields.mode==0)
    {
        stage=static_cast<ReplayPreparationStageView *>(self->channelBuffers[g_StageVariant]);
        self->ClearInputChannel(g_StageVariant);
        fields.currentFrameLink=self->AllocateInputChunk(g_StageVariant);
        if(!reinterpret_cast<ReplayPreparationRuntime *>(&g_MainRuntime)->flags)
        {
            stage->score=Settings().score;
            stage->power=static_cast<unsigned short>(Settings().power);
            stage->value14=Settings().value38;
            stage->lives=static_cast<unsigned short>(Settings().lives);
            stage->lifeFragments=static_cast<unsigned short>(Settings().lifeFragments);
            stage->value2c=Settings().adjustment;
            stage->continueCount=Settings().continueCount;
            stage->value44=Settings().value9c;
            stage->bombs=static_cast<unsigned short>(Settings().bombs);
            stage->bombFragments=static_cast<unsigned short>(Settings().bombFragments);
            stage->value20=Settings().value0c;
            stage->value24=Settings().value10;
            stage->value28=Settings().value14;
        }
        SecondaryReferenceStateView *references=reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
        stage->position.x=references->quantizedX;
        stage->position.y=references->quantizedY;
        stage->extendIndex=Settings().extendIndex;
        const unsigned int activeStage = g_StageVariant;
        fields.frameCounter=0;
        fields.activeStage=activeStage;
        const unsigned int referenceValue = reinterpret_cast<ReplayPreparationReferences *>(references)->value;
        static_cast<ReplayPreparationStageView *>(self->channelBuffers[activeStage])->referenceValue=referenceValue;
    }
    else if(fields.mode==1)
    {
        const volatile unsigned int &liveStage = g_StageVariant;
        unsigned int initialStage = liveStage;
        stage=reinterpret_cast<ReplayPreparationCursorView *>(
            &self->cursors[initialStage])->stage;
        fields.activeStage=initialStage;
        SetQuantizedSecondaryReferencePosition(&stage->position);
        reinterpret_cast<ReplayPreparationReferences *>(g_SecondaryActorReferences)->value=stage->referenceValue;
        unsigned int cursorStage=liveStage;
        if(cursorStage==3)
        {
            fields.completed=1;
            cursorStage=liveStage;
        }
        ReplayFrameCursorView &cursor=self->cursors[cursorStage];
        cursor.savedFrame=cursor.frame;cursor.savedOffset=cursor.offset;
        cursor.unknown014=0;
    }
    fields.frameCounter=0;
}
