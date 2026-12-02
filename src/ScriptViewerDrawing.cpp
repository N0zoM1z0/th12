#include "ScriptViewerDrawing.hpp"
#include "AsciiTextQueue.hpp"
#include "SecondaryProgramExtension.hpp"
#include "AnimationDrawing.hpp"

extern const char g_ScriptViewerHeading[]="SprtView\n";
extern const char g_ScriptViewerLoading[]="Loading %s";
extern const char g_ScriptViewerFile[]="File %s";
extern const char g_ScriptViewerMissingFile[]="File not found.";
extern const char g_ScriptViewerEntryName[]="Ecl %s";
extern const char g_ScriptViewerEntryIndex[]="Ecl %d";
extern const char g_ScriptViewerQuit[]="Quit";
extern const char g_ScriptViewerCursor[]=">";
extern const char g_ScriptViewerEnemyCount[]="Enemy %d";
extern const char g_ScriptViewerPosition[]="Pos %.3d %.3d";

namespace
{
// Local numeric value construction; this does not establish nominal ancestry.
struct ViewerPosition : CameraVector
{
    ViewerPosition(float first,float second,float third)
    {x=first;y=second;z=third;}
};
__forceinline void DrawViewerPreview(ScriptViewerLifetimeView *viewer)
{
    if(viewer->flags & 2u)
    {
        ViewerPosition position(320.0f,240.0f,0.0f);
        RenderBatchView *renderer=g_RenderBatch;
        viewer->vm.position=position;
        DrawUnrotatedAnimationVm(renderer,reinterpret_cast<AnimationVmView *>(&viewer->vm));
    }
}
}

int ScriptViewerLifetimeView::Draw()
{
    ViewerPosition textPosition(0.0f,0.0f,0.0f);
    g_AsciiScene->QueueSmallTextFormat(&textPosition,g_ScriptViewerHeading);
    switch(state)
    {
    case 2:
        g_AsciiScene->selectedIndex=static_cast<int>(0xffff4040u);
        textPosition.x=32.0f;textPosition.y=16.0f;textPosition.z=0.0f;
        g_AsciiScene->QueueSmallTextFormat(&textPosition,g_ScriptViewerLoading,scriptNames[files.position.current]);
        g_AsciiScene->selectedIndex=-1;
        return 1;
    case 1:
        textPosition.x=42.0f;textPosition.y=16.0f;textPosition.z=0.0f;
        if(scriptNameCount)
            g_AsciiScene->QueueSmallTextFormat(&textPosition,g_ScriptViewerFile,scriptNames[files.position.current]);
        else
            g_AsciiScene->QueueSmallTextFormat(&textPosition,g_ScriptViewerMissingFile);
        textPosition.y=26.0f;
        if(g_SecondaryMaster)
            g_AsciiScene->QueueSmallTextFormat(&textPosition,g_ScriptViewerEntryName,
                g_SecondaryMaster->program->subroutines[entries.position.current].name);
        else
            g_AsciiScene->QueueSmallTextFormat(&textPosition,g_ScriptViewerEntryIndex,entries.position.current);
        textPosition.y=36.0f;
        g_AsciiScene->QueueSmallTextFormat(&textPosition,g_ScriptViewerQuit);
        textPosition.x=32.0f;
        textPosition.y=static_cast<float>(folders.position.current*10.0+16.0);
        g_AsciiScene->QueueSmallTextFormat(&textPosition,g_ScriptViewerCursor);
        g_AsciiScene->selectedIndex=-1;
        DrawViewerPreview(this);break;
    case 4:
        textPosition.x=500.0f;textPosition.y=240.0f;textPosition.z=0.0f;
        g_AsciiScene->QueueSmallTextFormat(&textPosition,g_ScriptViewerEnemyCount,g_SecondaryMaster->count);
        return 1;
    case 3:
        {
            g_AsciiScene->selectedIndex=static_cast<int>(0xffa0a0a0u);
            ViewerPosition statusPosition(32.0f,16.0f,0.0f);
            const CameraVector &position=*reinterpret_cast<const CameraVector *>(unknown77c);
            g_AsciiScene->QueueSmallTextFormat(&statusPosition,g_ScriptViewerPosition,
                static_cast<int>(position.x),static_cast<int>(position.y));
            g_AsciiScene->selectedIndex=-1;
            DrawViewerPreview(this);break;
        }
    default:
        return 1;
    }
    return 1;
}

int __fastcall ScriptViewerDrawCallback(void *context)
{
    return static_cast<ScriptViewerLifetimeView *>(context)->Draw();
}
