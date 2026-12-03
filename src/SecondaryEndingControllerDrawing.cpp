#include "SecondaryEndingController.hpp"
#include "SessionOwner4534Initialization.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SecondaryActorLookup.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryActorServices.hpp"
#include "AnimationVmBindings.hpp"
#include "AsciiGroupedNumber.hpp"

namespace
{
struct AsciiSceneTextOptionsView
{
    unsigned int value124, font, value128, value12c;
};
typedef char AsciiSceneTextOptionsSize[(sizeof(AsciiSceneTextOptionsView)==0x10)?1:-1];
__forceinline AsciiSceneTextOptionsView &TextOptions(AsciiSceneView *scene)
{
    return *reinterpret_cast<AsciiSceneTextOptionsView *>(scene->unknown18f94);
}
}

static __declspec(noinline) int __fastcall DrawSessionOwner4534Summary(
    SecondaryEndingControllerView *self)
{
    if(self->secondaryActorId && self->time.current>=20)
    {
        CameraVector position={512.0f,260.0f,0.0f};
        AsciiSceneView *scene=g_AsciiScene;
        TextOptions(scene).font=3;
        scene->DrawTextFormat(&position,"%3d",self->firstCount);
        position.y=static_cast<float>(position.y+20.0);
        scene=g_AsciiScene;
        scene->DrawTextFormat(&position,"%3d",self->secondCount);
        position.y=static_cast<float>(position.y+30.0);
        scene=g_AsciiScene;
        TextOptions(scene).font=2;
        scene->DrawTextFormat(&position,"%3d%%",static_cast<int>(
            static_cast<double>(self->factor)*100.0));
        scene=g_AsciiScene;
        TextOptions(scene).font=0;
    }
    return 1;
}

__declspec(noinline) int __fastcall SessionOwner4534DrawCallback(void *context)
{
    return DrawSessionOwner4534Summary(
        static_cast<SecondaryEndingControllerView *>(context));
}

static __declspec(noinline) int __fastcall DrawSessionOwner4534Auxiliary(
    SecondaryEndingControllerView *self)
{
    AsciiSceneView *scene=g_AsciiScene;
    if(self->notificationDuration>0)
    {
        AsciiSceneTextOptionsView &options=TextOptions(scene);
        scene->scaleX=2.0f;
        scene->scaleY=2.0f;
        options.font=4;
        options.value128=1;
        scene->mode=0;
        scene->alignment=0;
        scene->selectedIndex=static_cast<int>(
            self->notificationDuration%10>=5?0xff808080u:0xffffff00u);
        scene->DrawTextFormat(&self->notificationPosition,"*%1.1f",self->notificationFactor);
        scene=g_AsciiScene;
        scene->scaleX=1.0f;
        scene->scaleY=1.0f;
        scene->selectedIndex=-1;
        if(self->notificationAmount>0)
            DrawGroupedAsciiNumber(self->notificationAmount,&self->notificationPosition);
        scene=g_AsciiScene;
        scene->scaleX=1.0f;
        scene->scaleY=1.0f;
        scene->selectedIndex=-1;
        TextOptions(scene).value128=0;
        scene->mode=1;
        scene->alignment=1;
    }

    if(self->secondaryActorId && self->time.current>59)
    {
        SecondaryMasterActorNodeView *node=g_SecondaryMaster->first;
        for(;node;node=node->next)
        {
            SecondaryActorConstructionView *candidate=
                reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
            if(candidate->unknown27b4==self->secondaryActorId)break;
        }
        if(!node)return 1;

        AsciiSceneTextOptionsView &options=TextOptions(scene);
        options.font=2;
        options.value128=1;
        SecondaryActorConstructionView *actor=FindSecondaryActorById(self->secondaryActorId);
        scene->selectedIndex=static_cast<int>(0xc080ffc0u);
        CameraVector position;
        position.x=static_cast<float>(actor->state.world.position.x+32.0+192.0);
        position.y=static_cast<float>(actor->state.world.position.y+16.0);
        position.z=actor->state.world.position.z;
        const int remainingFrames=static_cast<int>(
            static_cast<unsigned int>(self->countdownEndFrame)-
            static_cast<unsigned int>(self->time.current));
        const float seconds=static_cast<float>(static_cast<double>(remainingFrames)/60.0);
        const int centiseconds=static_cast<int>(static_cast<double>(seconds)*100.0);
        scene->DrawTextFormat(&position,"%2d:%.2d",static_cast<int>(seconds),centiseconds%100);
        scene=g_AsciiScene;
        TextOptions(scene).value128=0;
        scene->selectedIndex=-1;

        AnimationVmView *found=FindAnimationVmById(g_RenderBatch,
            AnimationVmId(self->notificationVmId));
        if(!found)self->notificationVmId=0;
        AnimationBindingVmView *vm=reinterpret_cast<AnimationBindingVmView *>(found);
        vm->flags|=8u;
        vm->scaleX=static_cast<float>(actor->state.counter.value)/
            static_cast<float>(actor->state.counter.unknown004);
        PositionSecondaryAnimationById(&self->notificationVmId,&position);
    }
    return 1;
}

__declspec(noinline) int __fastcall SessionOwner4534AuxiliaryCallback(void *context)
{
    return DrawSessionOwner4534Auxiliary(
        static_cast<SecondaryEndingControllerView *>(context));
}

