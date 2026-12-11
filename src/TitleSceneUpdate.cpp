#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "ReplayStartup.hpp"
#include "ReplayPauseStates.hpp"
#include "InputBackend.hpp"
#include "MainRuntime.hpp"
#include "SessionHostState.hpp"
#include "MusicWaveRequest.hpp"
#include "SoundQueue.hpp"
#include <string.h>

extern int g_RuntimeTitleEntrySelection;
extern int g_SecondaryActorDifficulty;
extern int g_TitleIdleFrames, g_TitleDemoIndex, g_TitleSavedDifficulty;
extern const char *g_SessionHostAssetTables[8][16];
const char *g_TitleDemoReplayFiles[3] = {"demo/demo2.rpy", "demo/demo1.rpy", "demo/demo0.rpy"};
extern const char g_TitleMusicWaveFilename[] = "bgm/th12_01.wav";

void __cdecl ReleaseAsciiTransition();
int __cdecl QueueSessionDummyMusic();
// The individual page owners retain their separate, as yet unrecovered
// bodies. These are logical source interfaces, not private register ABIs.
void __stdcall UpdateTitleState1(TitleSceneView *);
void __stdcall UpdateTitleState3(TitleSceneView *);
void __stdcall UpdateTitleState4(TitleSceneView *);
void __stdcall UpdateTitleState5(TitleSceneView *);
void __stdcall UpdateTitleState6(TitleSceneView *);
void __stdcall UpdateTitleState7(TitleSceneView *);
void __stdcall UpdateTitleState8(TitleSceneView *);
void __stdcall UpdateTitleState10(TitleSceneView *);
void __stdcall UpdateTitleState11(TitleSceneView *);
void __stdcall UpdateTitleState13(TitleSceneView *);
void __stdcall UpdateTitleState14(TitleSceneView *);
void __stdcall UpdateTitleState15(TitleSceneView *);

namespace
{
struct TitleMusicFields
{
    unsigned char unknown000[0x5c14];
    int delay;
    unsigned int flags;
};
struct TitleStoredMusicFields
{
    unsigned char unknown000[0x1e9da];
    unsigned char heard;
};
typedef char TitleMusicLayout[(offsetof(TitleMusicFields, delay) ==
    offsetof(TitleSceneView, unknown5c14) &&
    offsetof(TitleMusicFields, flags) == 0x5c18) ? 1 : -1];

__forceinline void SelectTitleEntry(TitleSceneView *scene, int page)
{
    SetConfigurationMenuPage(reinterpret_cast<MenuJoystickView *>(scene), page);
    scene->drawChain->flags |= 2;
}
__forceinline void EnterTitleSubmenu(TitleSceneView *scene, int page, int selection)
{
    scene->selection.position.count = 10;
    scene->selection.position.current = selection;
    PushMenuSelection(&scene->selection);
    SelectTitleEntry(scene, page);
    g_RuntimeTitleEntrySelection = 1;
}
}

int __stdcall UpdateTitleScene(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    TitleMusicFields *music = reinterpret_cast<TitleMusicFields *>(scene);
    SessionMainRuntimePrefixView *runtime =
        reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime);

    if (menu->page == 1)
    {
        ++g_TitleIdleFrames;
        if (static_cast<unsigned short>(g_InputState.current) != 0)
            g_TitleIdleFrames = 0;
        else if (g_TitleIdleFrames >= 1800)
        {
            g_StageResourceFlags = (g_StageResourceFlags & ~0x40u) | 0x20u;
            strcpy(g_ReplaySessionFilename, g_TitleDemoReplayFiles[g_TitleDemoIndex]);
            ReplaySessionView *replay = LoadReplayMenuSlot(g_ReplaySessionFilename);
            g_TitleDemoIndex = (g_TitleDemoIndex + 1) % 3;
            unsigned int stage = 0;
            while (stage < 8)
            {
                if (reinterpret_cast<ReplayPreparationCursorView *>(&replay->cursors[stage])->stage) break;
                ++stage;
            }
            g_StageVariant = g_NextStageVariant = stage;
            runtime->mode = 13;
            ReplayStartupPayloadView *payload =
                static_cast<ReplayStartupPayloadView *>(replay->payload);
            g_SessionHostPrimarySelection = payload->primarySelection;
            g_SessionHostAssetTable = g_SessionHostAssetTables[stage];
            g_SessionHostSecondarySelection = payload->secondarySelection;
            g_TitleSavedDifficulty = g_SecondaryActorDifficulty;
            g_SecondaryActorDifficulty = payload->difficulty;
            delete replay;
            g_RuntimeTitleEntrySelection = 1;
            g_TitleIdleFrames = 0;
        }
    }

    if ((music->flags & 1) && ++music->delay >= 5)
    {
        QueueMusicWaveRequest(0, g_TitleMusicWaveFilename);
        if (runtime->settings & 0x10)
            EnqueueSoundCommand(&g_SoundManagerQueue, 4, 0, "dummy");
        EnqueueSoundCommand(&g_SoundManagerQueue, 2, 0, "dummy");
        reinterpret_cast<TitleStoredMusicFields *>(g_ReplayRecordingWorkspace)->heard = 1;
        music->flags &= ~1u;
        music->delay = 0;
    }

    switch (menu->page)
    {
    case 0:
    {
        RenderBatchView *renderer = g_RenderBatch;
        AnimationDocumentSlotsView *slots =
            reinterpret_cast<AnimationDocumentSlotsView *>(renderer);
        MarkMenuFileAnimations(renderer, reinterpret_cast<AnimationFileView *>(slots->files[5]));
        MarkMenuFileAnimations(renderer, reinterpret_cast<AnimationFileView *>(slots->files[6]));
        MarkMenuFileAnimations(renderer, reinterpret_cast<AnimationFileView *>(slots->files[2]));
        MarkMenuFileAnimations(renderer, reinterpret_cast<AnimationFileView *>(slots->files[0]));
        ReleaseAsciiTransition();
        int entry = g_RuntimeTitleEntrySelection;
        if (entry == 3)
        {
            EnterTitleSubmenu(scene, 14, 0);
            UpdateTitleState14(scene);
            break;
        }
        if (!(g_StageResourceFlags & 0x20))
        {
            music->flags |= 1;
            music->delay = 0;
        }
        else
        {
            music->flags &= ~1u;
            g_SecondaryActorDifficulty = g_TitleSavedDifficulty;
        }
        g_StageResourceFlags &= ~0x20u;
        if (entry == 0)
        {
            music->flags |= 2;
            SetConfigurationMenuPage(menu, 1);
            g_RuntimeTitleEntrySelection = 1;
        }
        else
        {
            music->flags &= ~2u;
            if (entry == 1)
            {
                if (g_SecondaryActorDifficulty == 4)
                {
                    int count = scene->selection.position.count;
                    scene->selection.position.current = count && count < 2 ? count - 1 : 1;
                }
                SetConfigurationMenuPage(menu, 1);
            }
            else if (entry == 2)
            {
                EnterTitleSubmenu(scene, 11, 3);
                UpdateTitleState11(scene);
                break;
            }
        }
        // Page zero also runs the initial main-menu update on this frame.
    }
    case 1:
        scene->drawChain->flags |= 2;
        UpdateTitleState1(scene);
        break;
    case 2:
        runtime->mode = 2 | ((~g_InputRuntimeFlags >> 13) & 1);
        // Fall through to the common dummy-music path.
    case 9:
    case 12:
        QueueSessionDummyMusic();
        break;
    case 3: UpdateTitleState3(scene); break;
    case 4: UpdateTitleState4(scene); break;
    case 5: UpdateTitleState5(scene); break;
    case 6: UpdateTitleState6(scene); break;
    case 7: UpdateTitleState7(scene); break;
    case 8: UpdateTitleState8(scene); break;
    case 10: UpdateTitleState10(scene); break;
    case 11: UpdateTitleState11(scene); break;
    case 13: UpdateTitleState13(scene); break;
    case 14: UpdateTitleState14(scene); break;
    case 15: UpdateTitleState15(scene); break;
    }

    StageTimerView &time = scene->time;
    int previous = time.current;
    time.previous = previous;
    if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
    {
        time.current = previous + 1;
        time.fraction = static_cast<float>(time.fraction + 1.0);
    }
    else
    {
        time.fraction = *time.scale + time.fraction;
        time.current = static_cast<int>(time.fraction);
    }
    return 1;
}
