#include "ReplayEndMenu.hpp"
#include "ReplayInputPlayback.hpp"

// Independent factory inputs; diagnostic address-anchor image never executes.
extern "C" unsigned int __stdcall ReplayEndMenuProbe(void *file,int script,int operation)
{
    if(operation==0){ShowReplayEndMenu();return 0;}
    if(operation==2)return ReplayInputPlaybackCallback(file);
    return CreateReplayMenuAnimation(file,script).value;
}
