#include "ReplayPresentation.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "InputBackend.hpp"
#include "AsciiTextQueue.hpp"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

SecondaryDialogueSessionView *g_SecondaryDialogueSession;
InputStateView g_InputState;
AsciiSceneView *g_AsciiScene;
namespace
{
union ReplayStorage {double align;unsigned char bytes[0x2e0];} replay,savedReplay;
union AsciiStorage {double align;unsigned char bytes[sizeof(AsciiSceneView)];} ascii[2],wanted[2];
RuntimeSessionUpdateView session,savedSession;
InputStateView savedInput;
int cases,calls;unsigned int wantedColor;int wantedFps;
bool replaceAscii,throwFormat;
ReplayPresentationView *Self(){return reinterpret_cast<ReplayPresentationView *>(replay.bytes);}
AsciiSceneView *Ascii(int i){return reinterpret_cast<AsciiSceneView *>(ascii[i].bytes);}
void Setup()
{
    memset(&replay,0xa5,sizeof(replay));memset(&session,0xa5,sizeof(session));
    memset(&g_InputState,0,sizeof(g_InputState));memset(ascii,0xa5,sizeof(ascii));
    session.flags=0;g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&session);
    Self()->mode=1;Self()->frameCounter=0;Self()->fps=60;
    for(int i=0;i<2;++i)
    {
        Ascii(i)->selectedIndex=0x12345678;Ascii(i)->scaleX=1.25f;Ascii(i)->scaleY=0.75f;
        reinterpret_cast<AsciiTextQueueFields *>(Ascii(i))->count=0;
    }
    g_AsciiScene=Ascii(0);calls=0;replaceAscii=throwFormat=false;
}
void Snapshot(){savedReplay=replay;savedSession=session;savedInput=g_InputState;memcpy(wanted,ascii,sizeof(ascii));}
void Check()
{
    assert(!memcmp(&replay,&savedReplay,sizeof(replay)));
    assert(!memcmp(&session,&savedSession,sizeof(session)));
    assert(!memcmp(&g_InputState,&savedInput,sizeof(g_InputState)));
    assert(!memcmp(ascii,wanted,sizeof(ascii)));
}
void Aux(int frame,int result)
{
    Setup();Self()->frameCounter=frame;g_InputState.current=0x200;Snapshot();
    assert(ReplayAuxiliaryUpdateCallback(Self())==result);Check();++cases;
}
void Draw(unsigned char fps,unsigned int color,int operation=1,int startCount=0,bool replace=false,bool fail=false,bool flagged=false)
{
    Setup();Self()->fps=fps;wantedColor=color;wantedFps=fps;
    if(flagged)session.flags=4;
    reinterpret_cast<AsciiTextQueueFields *>(Ascii(0))->count=startCount;
    replaceAscii=replace;throwFormat=fail;Snapshot();
    AsciiSceneView *first=reinterpret_cast<AsciiSceneView *>(wanted[0].bytes);
    first->selectedIndex=color;
#ifdef REAL_QUEUE
    if(startCount<320)
    {
        AsciiTextQueueFields *queue=reinterpret_cast<AsciiTextQueueFields *>(first);
        AsciiQueuedText &request=queue->requests[startCount];
        sprintf(request.text,"%3d",fps);request.position.x=383.0f;request.position.y=450.0f;request.position.z=0;
        request.color=color;request.scaleX=1.25f;request.scaleY=0.75f;
        request.flags=first->unknown18f8c;
        unsigned int *values=reinterpret_cast<unsigned int *>(first->unknown18f94);
        request.font=values[1];request.value124=values[0];request.value128=values[2];request.value12c=values[3];
        request.mode=first->mode;request.alignment=first->alignment;queue->count=startCount+1;
    }
#endif
    if(!fail)reinterpret_cast<AsciiSceneView *>(wanted[replace?1:0].bytes)->selectedIndex=-1;
    bool caught=false;try{assert((operation?ReplayFpsDrawCallback(Self()):Self()->DrawFps())==1);}
    catch(int code){assert(code==27);caught=true;}
    assert(caught==fail);Check();assert(g_AsciiScene==Ascii(replace?1:0));
#ifndef REAL_QUEUE
    assert(calls==1);
#endif
    ++cases;
}
void Gates()
{
    Setup();g_SecondaryDialogueSession=0;Snapshot();
    assert(ReplayAuxiliaryUpdateCallback(0)==1);assert(ReplayFpsDrawCallback(Self())==1);assert(Self()->DrawFps()==1);Check();++cases;
    Setup();session.flags=4;Snapshot();
    assert(ReplayAuxiliaryUpdateCallback(0)==1);assert(ReplayFpsDrawCallback(0)==1);Check();++cases;
    const int modes[]={0,2,-1,INT_MIN,INT_MAX};
    for(unsigned int i=0;i<sizeof(modes)/sizeof(*modes);++i)
    {
        Setup();Self()->mode=modes[i];g_InputState.current=0x200;Self()->frameCounter=1;Snapshot();
        assert(ReplayAuxiliaryUpdateCallback(Self())==1);assert(ReplayFpsDrawCallback(Self())==1);assert(Self()->DrawFps()==1);Check();++cases;
    }
    Setup();Self()->frameCounter=1;g_InputState.pressed=g_InputState.repeat=0x200;Snapshot();
    assert(ReplayAuxiliaryUpdateCallback(Self())==1);Check();++cases;
    Setup();session.flags=2;Self()->frameCounter=1;g_InputState.current=0x200;Snapshot();
    assert(ReplayAuxiliaryUpdateCallback(Self())==6);Check();++cases;
}
}
#ifndef REAL_QUEUE
// Explicit formatter observation boundary for global replacement and throwing.
void AsciiSceneView::QueueTextFormat(const CameraVector *position,const char *format,...)
{
    assert(this==Ascii(0));assert(static_cast<unsigned int>(selectedIndex)==wantedColor);
    assert(position->x==383.0f && position->y==450.0f && position->z==0);
    assert(!strcmp(format,"%3d"));va_list args;va_start(args,format);assert(va_arg(args,int)==wantedFps);va_end(args);++calls;
    if(replaceAscii)g_AsciiScene=Ascii(1);
    if(throwFormat)throw 27;
}
#endif
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);Gates();
    Aux(INT_MIN,6);Aux(-12,1);Aux(-7,6);Aux(-6,1);Aux(-1,6);Aux(0,1);Aux(1,6);Aux(5,6);Aux(6,1);Aux(7,6);Aux(12,1);Aux(INT_MAX,6);
    const unsigned char rates[]={0,29,30,49,50,60,255};
    const unsigned int colors[]={0xff5050ff,0xff5050ff,0xffa0a0ff,0xffa0a0ff,0xffffffff,0xffffffff,0xffffffff};
    for(int i=0;i<7;++i){Draw(rates[i],colors[i],0);Draw(rates[i],colors[i],1);}
    Draw(60,0xffffffff,0,0,false,false,true); // Flag4 is a callback gate only.
#ifdef REAL_QUEUE
    Draw(30,0xffa0a0ff,1,319);Draw(49,0xffa0a0ff,1,320);
#else
    Draw(29,0xff5050ff,1,0,true);Draw(30,0xffa0a0ff,1,0,false,true);Draw(50,0xffffffff,1,0,true,true);
#endif
    printf("Replay presentation protocols passed (%d cases)\n",cases);return 0;
}
