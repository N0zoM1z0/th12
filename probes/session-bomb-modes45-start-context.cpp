#include "SessionBombAction.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundEffectEnqueue.hpp"
extern "C" int __stdcall SessionBombModes45StartProbe(SessionVmOwner43c4View *owner,int mode,
    void *file,int script,int layer,const CameraVector *position,unsigned int flags)
{
    if(mode==0)return StartSessionBombMode4(owner);
    if(mode==1)return StartSessionBombMode5(owner);
    if(mode==2)return CreateSceneAnimationVmId(file,script,layer,position,flags).value;
    QueueMenuSound(script);
    return 0;
}
