#include "SessionScriptPreview.hpp"
#include "InputBackend.hpp"
#include "RuntimeWorkerStart.hpp"
#include "MainRuntimeMode.hpp"
#include "SecondaryScriptCalls.hpp"
#include "SecondaryManagerLifecycle.hpp"
#include "ResourceFile.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

extern const char g_ScriptViewerFilePattern[];
extern const char g_AnimationPathFormat[];

namespace
{
__forceinline bool PreviewInput(unsigned int bit)
{
    return (g_InputState.pressed & bit) || (g_InputState.repeat & bit);
}
__forceinline void SelectPreviewItem(MenuSelectionView &selection, int item)
{
    if (selection.position.count)
        selection.position.current = item >= selection.position.count ? selection.position.count - 1 : item;
    else selection.position.current = 0;
}
__forceinline void ClearPreviewManager(SessionScriptPreviewView *owner)
{
    if (owner->manager)
    {
        delete owner->manager;
        owner->manager = 0;
    }
}
}

int __cdecl LoadSessionScriptPreview()
{
    SessionScriptPreviewView *owner = g_SessionScriptPreview;
    char filename[MAX_PATH];
    sprintf(filename, g_AnimationPathFormat, owner->scriptNames[owner->files.position.current]);
    ClearPreviewManager(owner);
    owner->manager = 0;
    if (owner->data)
    {
        free(owner->data);
        owner->data = 0;
    }
    owner->data = LoadResourceFile(filename, 0, 0);
    owner->program = new SecondaryProgramView;
    owner->program->Install(owner->data);
    owner->entries.position.count = owner->program->subroutineCount;
    SelectPreviewItem(owner->entries, 0);
    owner->state = 1;
    return 0;
}

unsigned __cdecl SessionScriptPreviewLoadWorker()
{
    LoadSessionScriptPreview();
    return 0;
}

int SessionScriptPreviewView::Update()
{
    WIN32_FIND_DATAA find;
    switch (state)
    {
    case 4:
        UpdateSecondaryScripts(manager, 1.0f);
        if (manager && manager->current->instruction) break;
        if (manager) delete manager;
        manager = 0;
        state = 1;
        break;
    case 1:
        folders.position.previous = folders.position.current;
        if (PreviewInput(0x20)) MoveMenuSelection(&folders, 1);
        if (PreviewInput(0x10)) MoveMenuSelection(&folders, -1);
        switch (folders.position.current)
        {
        case 2:
            if (g_InputState.pressed & 0x80001u) SetNextRuntimeMode(&g_MainRuntime, 3);
            break;
        case 1:
            if (program)
            {
                entries.position.previous = entries.position.current;
                if (PreviewInput(0x80)) MoveMenuSelection(&entries, 1);
                if (PreviewInput(0x40)) MoveMenuSelection(&entries, -1);
                if (g_InputState.released & 0x80001u)
                {
                    ClearPreviewManager(this);
                    manager = CreateSecondaryManager(program, program->subroutines[entries.position.current].name);
                    state = 4;
                }
            }
            break;
        case 0:
            files.position.previous = files.position.current;
            if (PreviewInput(0x80)) MoveMenuSelection(&files, 1);
            if (PreviewInput(0x40)) MoveMenuSelection(&files, -1);
            if (g_InputState.pressed & 0x80001u)
            {
                flags &= ~2u;
                StartRuntimeWorker(&worker, reinterpret_cast<RuntimeWorkerRoutine>(SessionScriptPreviewLoadWorker), this);
                state = 2;
            }
            break;
        }
        break;
    case 0:
        {
            ClearSessionFileNameList(reinterpret_cast<SessionFileNameListView *>(this));
            int count = 0;
            HANDLE search = FindFirstFileA(g_ScriptViewerFilePattern, &find);
            if (search != INVALID_HANDLE_VALUE)
                do { ++count; } while (FindNextFileA(search, &find));
            FindClose(search);
            scriptNameCount = count;
            if (count)
            {
                scriptNames = static_cast<char **>(malloc(count * sizeof(char *)));
                search = FindFirstFileA(g_ScriptViewerFilePattern, &find);
                for (int i = 0; i < count; ++i)
                {
                    scriptNames[i] = static_cast<char *>(malloc(strlen(find.cFileName) + 1));
                    strcpy(scriptNames[i], find.cFileName);
                    if (!FindNextFileA(search, &find)) break;
                }
                FindClose(search);
            }
            folders.position.count = 3;
            folders.wrapEnabled = 1;
            SelectPreviewItem(folders, 0);
            files.position.count = count;
            files.wrapEnabled = 1;
            SelectPreviewItem(files, 0);
            entries.position.count = 1;
            entries.wrapEnabled = 1;
            SelectPreviewItem(entries, 0);
            state = 1;
            position.x = 0.0f;
            limit = 1000;
            position.y = 32.0f;
            position.z = 0.0f;
            break;
        }
    }
    return 1;
}
