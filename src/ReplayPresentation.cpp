#include "ReplayPresentation.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "InputBackend.hpp"
#include "AsciiSceneLifetime.hpp"

const char g_ReplayFpsFormat[]="%3d";

int __fastcall ReplayAuxiliaryUpdateCallback(void *context)
{
    ReplayPresentationView *self=static_cast<ReplayPresentationView *>(context);
    if(g_SecondaryDialogueSession &&
       !(reinterpret_cast<RuntimeSessionUpdateView *>(g_SecondaryDialogueSession)->flags&4) &&
       self->mode==1 && (g_InputState.current&0x200) && self->frameCounter%6)return 6;
    return 1;
}

int __fastcall ReplayFpsDrawCallback(void *context)
{
    if(g_SecondaryDialogueSession &&
       (reinterpret_cast<RuntimeSessionUpdateView *>(g_SecondaryDialogueSession)->flags&4))return 1;
    return static_cast<ReplayPresentationView *>(context)->DrawFps();
}

int ReplayPresentationView::DrawFps()
{
    if(!g_SecondaryDialogueSession)return 1;
    if(mode==0)return 1;
    if(mode==1)
    {
            CameraVector position={383.0f,450.0f,0.0f};
            double rate=fps;
            unsigned int color;
            if(rate<30.0)color=0xff5050ffu;
            else if(rate<50.0)color=0xffa0a0ffu;
            else color=0xffffffffu;
            AsciiSceneView *ascii=g_AsciiScene;
            ascii->selectedIndex=color;
            ascii->QueueTextFormat(&position,g_ReplayFpsFormat,fps);
            g_AsciiScene->selectedIndex=-1;
    }
    return 1;
}
