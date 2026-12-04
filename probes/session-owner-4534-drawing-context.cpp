#include "SecondaryEndingController.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "RenderBatch.hpp"
#include "MainRuntime.hpp"
#include "Chain.hpp"
#include "StageScript.hpp"

AsciiSceneView *g_AsciiScene;
SecondaryMasterView *g_SecondaryMaster;
RenderBatchView *g_RenderBatch;
MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
float g_AnimationTimeScale=1.0f;
const char g_AsciiNumberFormat[]="%d";
const char g_AsciiThousandsFormat[]="%d,%.3d";
const char g_AsciiMillionsFormat[]="%d,%.3d,%.3d";

int __fastcall SessionOwner4534DrawCallback(void *context);
int __fastcall SessionOwner4534AuxiliaryCallback(void *context);

// Address-anchor probe only; this image is not a runnable game or test.
extern "C" int __stdcall SessionOwner4534DrawingProbe(int operation,
    SecondaryEndingControllerView *owner, AsciiSceneView *ascii,
    SecondaryMasterView *master, RenderBatchView *renderer)
{
    g_AsciiScene=ascii;
    g_SecondaryMaster=master;
    g_RenderBatch=renderer;
    if(operation==0)
    {
        ChainCallback volatile callback=SessionOwner4534DrawCallback;
        return callback(owner);
    }
    if(operation==1)
    {
        ChainCallback volatile callback=SessionOwner4534AuxiliaryCallback;
        return callback(owner);
    }
    return 0;
}
