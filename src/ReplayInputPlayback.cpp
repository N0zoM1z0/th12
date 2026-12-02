#include "ReplayInputPlayback.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"

int ReplayInputPlaybackView::ReadFrame()
{
    if(!g_SecondaryDialogueSession)return 1;
    ReplayInputRepeatView *input=reinterpret_cast<ReplayInputRepeatView *>(&g_InputState);
    if(cursors[activeStage].index<0)
    {
        input->current=0;input->pressed=0;input->released=0;
        return 1;
    }
    if(activeStage>=0)
    {
        input->previous=input->current;
        if(cursors[activeStage].index<cursors[activeStage].header->recordCount)
        {
            ReplayInputRecordView *record=cursors[activeStage].record;
            if(record->input==0xffff && record->word2==0xffff && record->word4==0xffff)
            {
                input->current=0;input->pressed=0;input->released=0;
                ShowReplayEndMenu();
                return 1;
            }
            input->current=record->input;
            input->pressed=cursors[activeStage].record->word2;
            input->released=cursors[activeStage].record->word4;
            fps=*cursors[activeStage].sample;
            ++cursors[activeStage].record;
            if(frameCounter%30==0)++cursors[activeStage].sample;
        }
        else
        {
            input->current=0;input->pressed=0;input->released=0;
        }
        ++cursors[activeStage].index;
    }
    else
    {
        input->current=0;input->pressed=0;input->released=0;
    }
    ++frameCounter;
    return 1;
}

int __fastcall ReplayInputPlaybackCallback(void *context)
{
    return static_cast<ReplayInputPlaybackView *>(context)->ReadFrame();
}
