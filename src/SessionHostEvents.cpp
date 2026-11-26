#include "SessionHostEvents.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationSpriteBinding.hpp"
#include "AnimationVmFlagBit.hpp"

void __stdcall DispatchSessionHostEvent(SessionHostStorageView *self,int code,int value)
{
    SessionHostEventFieldsView *fields=reinterpret_cast<SessionHostEventFieldsView *>(self);
    switch(code)
    {
    case 0:
    {
        ReleaseSecondaryAnimation(AnimationVmId(self->transitionIds[0]));
        self->transitionIds[0]=0;
        self->transitionIds[0]=CreateSceneAnimationVmId(self->attachedFile,0x2b,0x17,0,0).value;
        int remaining=value;
        int divisor=10000000;
        int significant=0;
        for(int i=0;i<8;++i)
        {
            unsigned int *slot=&self->animationIds[i];
            ReleaseSecondaryAnimation(AnimationVmId(*slot));
            *slot=0;
            AnimationVmId id=CreateSceneAnimationVmId(g_AsciiScene->transitionFile,i+5,0x17,0,0);
            int digit=remaining/divisor;
            *slot=id.value;
            remaining%=divisor;
            if(digit)significant=1;
            AnimationVmView *vm=FindAnimationVmById(g_RenderBatch,id);
            if(vm)
                BindAnimationSprite(reinterpret_cast<AnimationSpriteBindingVmView *>(vm)->file,digit+0xf3,vm);
            if(significant)SetSecondaryAnimationFlagBit1(slot);
            else ClearSecondaryAnimationFlagBit1(slot);
            divisor/=10;
        }
        ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[8]));
        self->animationIds[8]=0;
        if(value>=1000000)
        {
            AnimationVmId id=CreateSceneAnimationVmId(g_AsciiScene->transitionFile,0xd,0x17,0,0);
            self->animationIds[8]=id.value;
            AnimationVmView *vm=FindAnimationVmById(g_RenderBatch,id);
            if(vm)BindAnimationSprite(reinterpret_cast<AnimationSpriteBindingVmView *>(vm)->file,0x101,vm);
        }
        ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[9]));
        self->animationIds[9]=0;
        if(value>=1000)
        {
            AnimationVmId id=CreateSceneAnimationVmId(g_AsciiScene->transitionFile,0xe,0x17,0,0);
            self->animationIds[9]=id.value;
            AnimationVmView *vm=FindAnimationVmById(g_RenderBatch,id);
            if(vm)BindAnimationSprite(reinterpret_cast<AnimationSpriteBindingVmView *>(vm)->file,0x101,vm);
        }
        fields->effectActive=1;
        fields->effectId=CreateSceneAnimationVmId(self->attachedFile,0x4e,0x17,0,0).value;
        break;
    }
    case 1:
        ReleaseSecondaryAnimation(AnimationVmId(self->transitionIds[0]));
        self->transitionIds[0]=0;
        self->transitionIds[0]=CreateSceneAnimationVmId(self->attachedFile,0x2c,0x17,0,0).value;
        fields->effectActive=1;
        fields->effectId=CreateSceneAnimationVmId(self->attachedFile,0x4e,0x17,0,0).value;
        break;
    case 2:
        ReleaseSecondaryAnimation(AnimationVmId(self->transitionIds[1]));
        self->transitionIds[1]=0;
        self->transitionIds[1]=CreateSceneAnimationVmId(self->attachedFile,0x2d,0x17,0,0).value;
        break;
    case 3:
        ReleaseSecondaryAnimation(AnimationVmId(self->transitionIds[1]));
        self->transitionIds[1]=0;
        self->transitionIds[1]=CreateSceneAnimationVmId(self->attachedFile,0x2e,0x17,0,0).value;
        break;
    case 4:
        ReleaseSecondaryAnimation(AnimationVmId(self->transitionIds[1]));
        self->transitionIds[1]=0;
        self->transitionIds[1]=CreateSceneAnimationVmId(self->attachedFile,0x2f,0x17,0,0).value;
        break;
    case 5:
        break;
    case 6:
        ReleaseSecondaryAnimation(AnimationVmId(self->transitionIds[0]));
        self->transitionIds[0]=0;
        self->transitionIds[0]=CreateSceneAnimationVmId(self->attachedFile,0x30,0x17,0,0).value;
        break;
    }
}
