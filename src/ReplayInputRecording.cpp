#include "ReplayInputRecording.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"
#include "MainRuntime.hpp"
#include "PauseRecordRelease.hpp"

namespace
{
struct RecordingRuntimeView
{
    unsigned char unknown000[0x200];
    unsigned int flags;
};
struct RecordingTimingView
{
    unsigned char unknown000[0x34];
    float fps;
};
typedef char RecordingFieldsLayout[(
    offsetof(RecordingRuntimeView,flags)==0x200 &&
    offsetof(RecordingTimingView,fps)==0x34)?1:-1];
}

int ReplayInputRecordingView::RecordFrame()
{
    if(!g_SecondaryDialogueSession)return 1;
    ReplayInputRepeatView *input=reinterpret_cast<ReplayInputRepeatView *>(&g_InputState);
    input->previous=input->current;
    input->current=static_cast<unsigned short>(g_InputState.current);
    if(reinterpret_cast<RecordingRuntimeView *>(&g_MainRuntime)->flags&0x200u)
    {
        if(input->current&8u)input->current|=0x400u;
        if(input->current&1u)
        {
            ++input->unknown114;
            if(input->unknown114>=8u)
            {
                input->current|=8u;
                input->unknown114=8u;
            }
        }
        else input->unknown114=0;
    }
    else if((input->current&1u) && input->heldFrames[0]<5u &&
        (input->current&8u) && input->heldFrames[3]<5u)
        input->current|=0x400u;
    UpdateReplayInputRepeatState(input);
    if(frameCounter<0)return 1;
    if(frameCounter%30==0)
    {
        double fps=reinterpret_cast<RecordingTimingView *>(g_PauseRecordTiming)->fps+0.5;
        unsigned int sample=fps>=256.0?0xff:static_cast<unsigned char>(fps);
        ReplayInputChunkView *chunk=currentFrameLink->value;
        *chunk->cursor18a0=static_cast<unsigned char>(sample);
        ++chunk->cursor18a0;
    }
    if(currentFrameLink->value->Append(static_cast<unsigned short>(input->current),
        static_cast<unsigned short>(input->pressed),static_cast<unsigned short>(input->released)))
        currentFrameLink=reinterpret_cast<ReplaySessionView *>(this)->AllocateInputChunk(activeStage);
    ++frameCounter;
    return 1;
}

int __fastcall ReplayInputRecordingCallback(void *context)
{
    return static_cast<ReplayInputRecordingView *>(context)->RecordFrame();
}
