#include "ScriptViewerDrawing.hpp"
#include "ScriptTestDrawing.hpp"
#include "AsciiTextQueue.hpp"
#include "SecondaryProgramExtension.hpp"
#include "AnimationDrawing.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <float.h>

AsciiSceneView *g_AsciiScene;
SecondaryMasterView *g_SecondaryMaster;
RenderBatchView *g_RenderBatch;

namespace
{
struct SceneFixture
{
    unsigned char *storage;
    AsciiSceneView *scene;
    AsciiTextQueueFields *queue;
    SceneFixture()
    {
        storage=static_cast<unsigned char *>(malloc(sizeof(AsciiSceneView)+32));assert(storage);
        scene=reinterpret_cast<AsciiSceneView *>(storage+16);
        queue=reinterpret_cast<AsciiTextQueueFields *>(scene);
    }
    ~SceneFixture() {free(storage);}
    void Reset()
    {
        memset(storage,0xa5,sizeof(AsciiSceneView)+32);queue->count=0;
        scene->selectedIndex=0x12345678;scene->scaleX=1.5f;scene->scaleY=-2.5f;
        scene->unknown18f8c=0x98765432;scene->mode=15;scene->alignment=16;
        unsigned int options[]={11,12,13,14};memcpy(scene->unknown18f94,options,sizeof(options));
    }
    void Guards()
    {
        for(int i=0;i<16;++i)assert(storage[i]==0xa5 && storage[16+sizeof(AsciiSceneView)+i]==0xa5);
    }
};
SceneFixture scenes[3];
union ViewerBytes {unsigned int alignment;unsigned char bytes[0x790];} viewerBytes,expectedBytes;
union MasterBytes {unsigned int alignment;unsigned char bytes[0x7c];} masterBytes[2];
union ProgramBytes {unsigned int alignment;unsigned char bytes[sizeof(SecondaryProgramView)];} programBytes[2];
ScriptViewerLifetimeView *viewer,*expected;
SecondaryMasterView *masters[2];
SecondaryProgramView *programs[2];
SecondarySubroutine routines[2][2];
char firstFile[]="one.ecl",secondFile[]="two.ecl";
char *names[]={firstFile,secondFile};
int mode,draws,rendererReads,formats;
RenderBatchView *capturedRenderer;
CameraVector positionBeforeRead;

void Reset(int state,unsigned int flags,int fileCount,bool master,int hook)
{
    for(int i=0;i<3;++i)scenes[i].Reset();
    memset(&viewerBytes,0xa5,sizeof(viewerBytes));
    viewer=reinterpret_cast<ScriptViewerLifetimeView *>(&viewerBytes);
    viewer->state=state;viewer->flags=flags;viewer->scriptNames=names;viewer->scriptNameCount=fileCount;
    viewer->files.position.current=0;viewer->entries.position.current=1;viewer->folders.position.current=2;
    CameraVector position={-12.75f,45.875f,7.0f};memcpy(viewer->unknown77c,&position,sizeof(position));
    expectedBytes=viewerBytes;expected=reinterpret_cast<ScriptViewerLifetimeView *>(&expectedBytes);
    for(int i=0;i<2;++i) {memset(&masterBytes[i],0,sizeof(masterBytes[i]));masters[i]=reinterpret_cast<SecondaryMasterView *>(&masterBytes[i]);}
    memset(&programBytes,0,sizeof(programBytes));
    for(int i=0;i<2;++i)
    {
        programs[i]=reinterpret_cast<SecondaryProgramView *>(&programBytes[i]);
        routines[i][0].name="unused";routines[i][1].name=i?"entryB":"entryA";
        programs[i]->subroutines=routines[i];masters[i]->program=programs[i];
    }
    masters[0]->count=-27;masters[1]->count=98;
    g_SecondaryMaster=master?masters[0]:0;g_AsciiScene=scenes[0].scene;
    capturedRenderer=reinterpret_cast<RenderBatchView *>(0x12340000u);g_RenderBatch=capturedRenderer;
    positionBeforeRead=viewer->vm.position;mode=hook;draws=rendererReads=formats=0;
}
void Request(int scene,int index,const char *text,float x,float y,unsigned int color)
{
    const AsciiQueuedText &r=scenes[scene].queue->requests[index];
    assert(!strcmp(r.text,text));assert(r.position.x==x && r.position.y==y && !r.position.z);
    assert(r.color==color && r.font==1 && r.flags==0x98765432);
    assert(r.scaleX==1.5f && r.scaleY==-2.5f && r.mode==15 && r.alignment==16);
    assert(r.untouched118==0xa5a5a5a5 && r.value124==11 && r.value128==13 && r.value12c==14);
}
void Run(bool wantDraw)
{
    ChainCallback callback=ScriptViewerDrawCallback;
    assert(callback(viewer)==1);
    assert(draws==(wantDraw?1:0) && rendererReads==(wantDraw?1:0));
    if(wantDraw) {expected->vm.position.x=320.0f;expected->vm.position.y=240.0f;expected->vm.position.z=0.0f;}
    assert(!memcmp(&viewerBytes,&expectedBytes,sizeof(viewerBytes)));
    for(int i=0;i<3;++i)scenes[i].Guards();
}
void Menu(int count,bool master,unsigned int flags)
{
    Reset(1,flags,count,master,0);Run((flags&2)!=0);assert(formats==5 && scenes[0].queue->count==5);
    Request(0,0,"SprtView\n",0.0f,0.0f,0x12345678);
    Request(0,1,count?"File one.ecl":"File not found.",42.0f,16.0f,0x12345678);
    Request(0,2,master?"Ecl entryA":"Ecl 1",42.0f,26.0f,0x12345678);
    Request(0,3,"Quit",42.0f,36.0f,0x12345678);Request(0,4,">",32.0f,36.0f,0x12345678);
    assert(scenes[0].scene->selectedIndex==-1);
}
}

// Observe only the drawing TU's renderer read. Native reads it before the VM
// Y/Z stores; this membrane makes that dependency visible to the source driver.
RenderBatchView *ObserveRenderBatch()
{
    if(memcmp(&viewer->vm.position.y,&positionBeforeRead.y,2*sizeof(float)))
    {fputs("renderer read after VM Y/Z coordinate writes\n",stderr);exit(42);}
    ++rendererReads;assert(g_RenderBatch==capturedRenderer);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(0x56780000u);return capturedRenderer;
}
int __stdcall DrawUnrotatedAnimationVm(RenderBatchView *renderer,AnimationVmView *vm)
{
    assert(renderer==capturedRenderer && vm==reinterpret_cast<AnimationVmView *>(&viewer->vm));
    assert(viewer->vm.position.x==320.0f && viewer->vm.position.y==240.0f && !viewer->vm.position.z);
    ++draws;return -987;
}
extern "C" int __cdecl FixtureVsprintf(char *output,const char *format,va_list arguments)
{
    int result=vsprintf(output,format,arguments);++formats;
    if(mode==1)
    {
        if(!strcmp(format,"SprtView\n"))
        {g_AsciiScene=scenes[1].scene;viewer->state=expected->state=2;viewer->files.position.current=expected->files.position.current=1;}
        else if(!strcmp(format,"Loading %s"))
        {g_AsciiScene=scenes[2].scene;viewer->state=expected->state=1;}
    }
    else if(mode==2)
    {
        if(!strcmp(format,"File %s")) {g_SecondaryMaster=masters[1];g_AsciiScene=scenes[1].scene;viewer->entries.position.current=expected->entries.position.current=1;}
        else if(!strcmp(format,"Ecl %s")) g_AsciiScene=scenes[2].scene;
        else if(!strcmp(format,"Quit"))
        {viewer->folders.position.current=expected->folders.position.current=16777217;}
        else if(!strcmp(format,">"))
        {g_AsciiScene=scenes[1].scene;viewer->flags=expected->flags=2;
         capturedRenderer=reinterpret_cast<RenderBatchView *>(0xabc40000u);g_RenderBatch=capturedRenderer;}
    }
    return result;
}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    int states[]={0,-1,5,0x7fffffff};
    for(int i=0;i<4;++i) {Reset(states[i],2,0,false,0);Run(false);assert(formats==1 && scenes[0].scene->selectedIndex==0x12345678);}
    Menu(0,false,0);Menu(-1,true,2);Menu(2,true,0);
    Reset(2,2,2,false,0);Run(false);assert(formats==2);
    Request(0,1,"Loading one.ecl",32.0f,16.0f,0xffff4040);assert(scenes[0].scene->selectedIndex==-1);
    Reset(4,2,0,true,0);Run(false);assert(formats==2);
    Request(0,1,"Enemy -27",500.0f,240.0f,0x12345678);assert(scenes[0].scene->selectedIndex==0x12345678);
    Reset(3,2,0,false,0);Run(true);assert(formats==2);
    Request(0,1,"Pos -012 045",32.0f,16.0f,0xffa0a0a0);assert(scenes[0].scene->selectedIndex==-1);
    unsigned int saved=_controlfp(0,0);_controlfp(_RC_UP,_MCW_RC);
    Reset(3,0,0,false,0);Run(false);Request(0,1,"Pos -012 045",32.0f,16.0f,0xffa0a0a0);
    _controlfp(saved,_MCW_RC);
    Reset(0,2,2,false,1);Run(false);assert(formats==2);
    assert(scenes[0].queue->count==1 && scenes[1].queue->count==1 && !scenes[2].queue->count);
    Request(1,0,"Loading two.ecl",32.0f,16.0f,0xffff4040);
    assert(scenes[1].scene->selectedIndex==static_cast<int>(0xffff4040u) && scenes[2].scene->selectedIndex==-1);
    Reset(1,0,2,true,2);viewer->entries.position.current=expected->entries.position.current=0;Run(true);assert(formats==5);
    assert(scenes[0].queue->count==2 && scenes[1].queue->count==1 && scenes[2].queue->count==2);
    Request(1,0,"Ecl entryB",42.0f,26.0f,0x12345678);Request(2,0,"Quit",42.0f,36.0f,0x12345678);
    unsigned int ybits=0x4d200002;float y;memcpy(&y,&ybits,sizeof(y));Request(2,1,">",32.0f,y,0x12345678);
    assert(scenes[1].scene->selectedIndex==-1 && scenes[2].scene->selectedIndex==0x12345678);
    // The distinct Spt Test drawing owner uses its own program and position
    // fields rather than the sprite viewer's master/VM projection.
    ScriptTestDrawingView test;
    memset(&test,0,sizeof(test));
    test.scriptNames=names;test.files.position.current=1;
    test.entries.position.current=1;test.folders.position.current=2;
    test.x=-12.75f;test.y=45.875f;
    Reset(0,0,0,false,0);
    assert(DrawScriptTest(&test)==1 && formats==1 && scenes[0].queue->count==1);
    Request(0,0,"Spt Test\n",0.0f,0.0f,0x12345678);
    assert(scenes[0].scene->selectedIndex==0x12345678);
    Reset(0,0,0,false,0);test.state=1;
    assert(DrawScriptTest(&test)==1 && formats==5 && scenes[0].queue->count==5);
    Request(0,1,"File not found.",42.0f,16.0f,0x12345678);
    Request(0,2,"Ecl not load",42.0f,26.0f,0x12345678);
    Request(0,3,"Quit",42.0f,36.0f,0x12345678);
    Request(0,4,">",32.0f,36.0f,0x12345678);
    assert(scenes[0].scene->selectedIndex==-1);
    Reset(0,0,0,false,0);test.scriptNameCount=2;test.program=programs[1];
    assert(DrawScriptTest(&test)==1 && formats==5);
    Request(0,1,"File two.ecl",42.0f,16.0f,0x12345678);
    Request(0,2,"Ecl entryB",42.0f,26.0f,0x12345678);
    Reset(0,0,0,false,0);test.state=2;
    assert(DrawScriptTest(&test)==1 && formats==2);
    Request(0,1,"Loading two.ecl",32.0f,16.0f,0xffff4040);
    assert(scenes[0].scene->selectedIndex==-1);
    Reset(0,0,0,false,0);test.state=3;
    assert(DrawScriptTest(&test)==1 && formats==2);
    Request(0,1,"Pos -012 045",32.0f,16.0f,0xffa0a0a0);
    assert(scenes[0].scene->selectedIndex==-1 && !draws && !rendererReads);
    scenes[0].Guards();
    puts("Script viewer and script test drawing state/position/color protocols passed");
    return 0;
}
