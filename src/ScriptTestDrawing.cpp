#include "ScriptTestDrawing.hpp"
#include "AsciiTextQueue.hpp"

extern const char g_ScriptTestHeading[] = "Spt Test\n";
extern const char g_ScriptTestMissingEntry[] = "Ecl not load";
extern const char g_ScriptViewerLoading[], g_ScriptViewerFile[], g_ScriptViewerMissingFile[];
extern const char g_ScriptViewerEntryName[], g_ScriptViewerQuit[], g_ScriptViewerCursor[], g_ScriptViewerPosition[];

int __stdcall DrawScriptTest(ScriptTestDrawingView *viewer)
{
    CameraVector position = {0.0f, 0.0f, 0.0f};
    g_AsciiScene->QueueSmallTextFormat(&position, g_ScriptTestHeading);
    switch (viewer->state)
    {
    case 3:
    {
        CameraVector statusPosition = {32.0f, 16.0f, 0.0f};
        g_AsciiScene->selectedIndex = static_cast<int>(0xffa0a0a0u);
        g_AsciiScene->QueueSmallTextFormat(&statusPosition, g_ScriptViewerPosition,
            static_cast<int>(viewer->x), static_cast<int>(viewer->y));
        g_AsciiScene->selectedIndex = -1;
        return 1;
    }
    case 2:
        position.x = 32.0f;
        g_AsciiScene->selectedIndex = static_cast<int>(0xffff4040u);
        position.y = 16.0f; position.z = 0.0f;
        g_AsciiScene->QueueSmallTextFormat(&position, g_ScriptViewerLoading,
            viewer->scriptNames[viewer->files.position.current]);
        g_AsciiScene->selectedIndex = -1;
        return 1;
    case 1:
        position.x = 42.0f; position.y = 16.0f; position.z = 0.0f;
        if (viewer->scriptNameCount)
            g_AsciiScene->QueueSmallTextFormat(&position, g_ScriptViewerFile,
                viewer->scriptNames[viewer->files.position.current]);
        else
            g_AsciiScene->QueueSmallTextFormat(&position, g_ScriptViewerMissingFile);
        position.y = 26.0f;
        if (viewer->program)
            g_AsciiScene->QueueSmallTextFormat(&position, g_ScriptViewerEntryName,
                viewer->program->subroutines[viewer->entries.position.current].name);
        else
            g_AsciiScene->QueueSmallTextFormat(&position, g_ScriptTestMissingEntry);
        position.y = 36.0f;
        g_AsciiScene->QueueSmallTextFormat(&position, g_ScriptViewerQuit);
        position.x = 32.0f;
        position.y = static_cast<float>(viewer->folders.position.current * 10.0 + 16.0);
        g_AsciiScene->QueueSmallTextFormat(&position, g_ScriptViewerCursor);
        g_AsciiScene->selectedIndex = -1;
        break;
    }
    return 1;
}
