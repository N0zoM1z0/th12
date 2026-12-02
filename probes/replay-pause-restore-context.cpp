#include "ReplayEndMenu.hpp"
#include "SoundQueue.hpp"

void __cdecl ResumeSessionSoundEffects();

// Independent owner and queue inputs; this diagnostic image never runs.
extern "C" void __stdcall ReplayPauseRestoreProbe(SessionReplayOwnerView *self,
    SoundManagerQueueView *queue,int opcode,int value,const char *text,int operation)
{
    if(operation==0) self->RestorePausedSession();
    else if(operation==1) ResumeSessionSoundEffects();
    else EnqueueSoundCommand(queue,opcode,value,text);
}
