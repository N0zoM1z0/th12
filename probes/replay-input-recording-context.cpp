#include "ReplayInputRecording.hpp"
#include "ReplayInputRepeat.hpp"

// Independent source calls; the diagnostic anchor image is never executed.
extern "C" int __stdcall ReplayInputRecordingProbe(ReplayInputRecordingView *session,
    ReplayInputRepeatView *input,int operation,ChainElement *chain)
{
    if(operation==0)return session->RecordFrame();
    if(operation==2)
    {
        chain->SetCallback(ReplayInputRecordingCallback);
        chain->context=session;
        return chain->callback(chain->context);
    }
    UpdateReplayInputRepeatState(input);
    return input->pressed;
}
