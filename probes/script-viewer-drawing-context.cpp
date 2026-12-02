#include "ScriptViewerDrawing.hpp"
#include "AnimationDrawing.hpp"
#include "AsciiTextQueue.hpp"

extern "C" void __stdcall AsciiSmallTextProbe(AsciiSceneView *,
    const CameraVector *,const char *,int,double,const char *,int);
extern "C" int __stdcall AnimationDrawingProbe(int,RenderBatchView *,AnimationVmView *,
    CameraVector *,CameraVector *,CameraVector *,CameraVector *,unsigned int,
    const RenderVertex *,AnimationFloatPair *);

// Independent actual provider inputs and the registered callback edge.
// Never execute this diagnostic address-anchor image.
extern "C" int __stdcall ScriptViewerDrawingProbe(ScriptViewerLifetimeView *viewer,
    AsciiSceneView *ascii,const CameraVector *position,const char *format,
    int integer,double real,const char *text,int mode,RenderBatchView *renderer,
    AnimationVmView *vm,CameraVector *first,CameraVector *second,CameraVector *third,
    CameraVector *fourth,unsigned int flags,const RenderVertex *quad,AnimationFloatPair *uv,ChainElement *element)
{
    AsciiSmallTextProbe(ascii,position,format,integer,real,text,mode);
    AnimationDrawingProbe(mode,renderer,vm,first,second,third,fourth,flags,quad,uv);
    element->SetCallback(ScriptViewerDrawCallback);
    element->context=viewer;
    return element->callback(element->context);
}
