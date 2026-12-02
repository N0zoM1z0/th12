#include "ReplayPauseMenu.hpp"
#include "ReplayMenuCapture.hpp"
#include "SoundEffectEnqueue.hpp"

// Independent receiver, command and factory inputs; diagnostic image never runs.
extern "C" unsigned int __stdcall ReplayPauseMenuProbe(SessionReplayOwnerView *self,
    ChainElement *chain,int operation,int sound,void *file,int script)
{
    switch(operation)
    {
    case 0:self->OpenPauseMenu();break;
    case 1:return self->UpdateReplayMenu();
    case 2:QueueMenuSound(sound);break;
    case 3:return CreateReplayMenuAnimation(file,script).value;
    case 4:
        chain->SetCallback(SessionReplayOwnerUpdateCallback);chain->context=self;
        return chain->callback(chain->context);
    default:PrepareReplayMenuAnimation(AnimationVmId(static_cast<unsigned int>(sound)));break;
    }
    return 0;
}
