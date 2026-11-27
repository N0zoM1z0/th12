#include "SceneTransitionUpdate.hpp"
#include "StageTween.hpp"
#include "StageSceneDrawing.hpp"
#include "RuntimeSceneOwners.hpp"
#include "Random.hpp"

extern RandomStateView g_TextRandomState;
namespace
{
struct TransitionSessionFlagsView
{
    unsigned char unknown000[0x60];
    unsigned int flags;
};
__forceinline unsigned int SessionFlags()
{return reinterpret_cast<TransitionSessionFlagsView *>(g_SecondaryDialogueSession)->flags;}
__forceinline void Shake(float magnitude)
{
    CameraView &camera=StageRuntime(&g_MainRuntime).cameras[2].view;
    switch(RandomNext32(&g_TextRandomState)%3u)
    {
    case 0:camera.offsetX=0;break;
    case 1:camera.offsetX=magnitude;break;
    case 2:camera.offsetX=-magnitude;break;
    }
    switch(RandomNext32(&g_TextRandomState)%3u)
    {
    case 0:camera.offsetY=0;break;
    case 1:camera.offsetY=magnitude;break;
    case 2:camera.offsetY=-magnitude;break;
    }
}
}

int __fastcall UpdateSceneTransitionDecreasingAlphaCallback(void *context)
{
    SceneTransitionView *self=static_cast<SceneTransitionView *>(context);
    if(g_EndingAuxiliary)return 7;
    int duration=self->duration;
    if(duration)
    {
        self->alpha=static_cast<int>(255.0-self->time.fraction*255.0/duration);
        if(self->alpha<0)self->alpha=0;
    }
    if(self->time.current>=duration)return 7;
    AdvanceStageTimer(&self->time);return 1;
}
int __fastcall UpdateSceneTransitionIncreasingAlphaCallback(void *context)
{
    SceneTransitionView *self=static_cast<SceneTransitionView *>(context);
    if(g_EndingAuxiliary)return 7;
    int duration=self->duration;
    if(duration)
    {
        if(self->time.current<duration)self->alpha=static_cast<int>(self->time.fraction*255.0/duration);
        else self->alpha=255;
        if(self->alpha<0)self->alpha=0;
    }
    int end=static_cast<int>(static_cast<unsigned int>(duration)+2u);
    if(self->time.current>=end)return 7;
    if(g_SecondaryDialogueSession)
    {
        unsigned int flags=SessionFlags();
        if(((flags>>2)|flags)&1)return 1;
    }
    AdvanceStageTimer(&self->time);return 1;
}
int __fastcall UpdateSceneTransitionPulseCallback(void *context)
{
    SceneTransitionView *self=static_cast<SceneTransitionView *>(context);
    if(!self->phase)
    {
        int duration=self->duration;
        if(duration && self->time.current<=duration)
            self->alpha=static_cast<int>(self->time.fraction*128.0/duration);
    }
    else
    {
        if(self->time.current<=8)
            self->alpha=128-static_cast<int>(self->time.fraction*128.0*0.125);
        else return 7;
    }
    AdvanceStageTimer(&self->time);return 1;
}
int __fastcall UpdateSceneTransitionRepeatingAlphaCallback(void *context)
{
    SceneTransitionView *self=static_cast<SceneTransitionView *>(context);
    unsigned int alpha=self->value1>>24;
    if(g_EndingAuxiliary)return 0;
    int duration=self->duration;
    if(self->time.current<duration)
    {
        unsigned int reduction=static_cast<unsigned int>(self->time.fraction*alpha/duration);
        self->alpha=static_cast<int>(alpha-reduction);
        if(self->alpha<0)self->alpha=0;
    }
    else
    {
        int &cycles=reinterpret_cast<int &>(self->value0);
        --cycles;self->alpha=0;
        if(cycles<=0)return 0;
        SetStageTimer(&self->time,0);
    }
    AdvanceStageTimer(&self->time);return 1;
}
int __fastcall UpdateSceneTransitionLinearShakeCallback(void *context)
{
    SceneTransitionView *self=static_cast<SceneTransitionView *>(context);
    if(g_EndingAuxiliary)return 7;
    AdvanceStageTimer(&self->time);
    int duration=self->duration;
    if(self->time.current>=duration)return 7;
    int difference=static_cast<int>(self->value1-self->value0);
    float magnitude=difference*self->time.fraction;
    magnitude=magnitude/duration;
    magnitude=magnitude+static_cast<int>(self->value0);
    Shake(magnitude);return 1;
}
int __fastcall UpdateSceneTransitionEnvelopeShakeCallback(void *context)
{
    SceneTransitionView *self=static_cast<SceneTransitionView *>(context);
    if(g_EndingAuxiliary)return 7;
    if(g_SecondaryDialogueSession)
    {
        unsigned int flags=SessionFlags();
        if(!(((flags>>2)|flags)&1) && !(flags&0x72))
        {
            AdvanceStageTimer(&self->time);
            float factor;
            if(self->time.current<static_cast<int>(self->value0))
                factor=self->time.fraction/static_cast<int>(self->value0);
            else if(self->time.current<static_cast<int>(self->value0+self->value1))factor=1;
            else if(self->time.current<static_cast<int>(self->value0+self->value1+self->value2))
            {
                float remaining=self->value0+self->value1+self->value2-self->time.fraction;
                factor=remaining/self->value2;
            }
            else return 7;
            float magnitude=self->duration*factor;
            Shake(magnitude);
        }
    }
    return 1;
}
