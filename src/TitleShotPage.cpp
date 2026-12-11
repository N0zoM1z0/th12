#include "TitleShotPage.hpp"
#include "TitleMenuState.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmFlagBit.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntime.hpp"
#include "SessionHostState.hpp"
#include "SessionMusicFade.hpp"
#include "SceneTransitionCreation.hpp"
#include "SoundEffectEnqueue.hpp"

extern int g_SecondaryActorDifficulty;
extern const char *g_SessionHostAssetTables[8][16];

namespace
{
struct ShotClearFlags
{
    unsigned char unknown000[0x1e9d0];
    unsigned char flags[6];
};
__forceinline unsigned int &Slot(TitleSceneView *scene, int index)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[index];
}
__forceinline void SetRow(MenuSelectionView &selection, int row)
{
    int count = selection.position.count;
    if (count && row >= count) row = count - 1;
    selection.position.current = row;
}
__forceinline unsigned int RelatedId(unsigned int &id, int script)
{
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
    if (!root) id = 0;
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script)
            return node->vm->id;
    return 0;
}
__forceinline void RememberShot(MenuSelectionView &selection)
{
    g_SessionHostSecondarySelection = selection.position.current;
    g_TitleSavedShotIndex = selection.position.current;
}
}

int __stdcall UpdateTitleState7(TitleSceneView *scene)
{
    int baseSlot = g_SecondaryActorDifficulty == 4 ? 178 : 175;
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    MenuSelectionView &selection = scene->selection;
    switch (menu->state)
    {
    case 0:
    {
        selection.position.count = 2;
        if (g_SecondaryActorDifficulty == 4)
        {
            const ShotClearFlags *stored =
                reinterpret_cast<const ShotClearFlags *>(g_ReplayRecordingWorkspace);
            if (!(stored->flags[g_SessionHostPrimarySelection * 2] & 0x10))
            {
                if (selection.position.current == 0) SetRow(selection, 1);
                selection.excluded[selection.excludedCount++] = 0;
            }
            if (!(stored->flags[g_SessionHostPrimarySelection * 2 + 1] & 0x10))
            {
                if (selection.position.current == 1) SetRow(selection, 0);
                selection.excluded[selection.excludedCount++] = 1;
            }
        }
        Slot(scene, 112) = CreateSceneAnimationVmId(scene->menuFile, 112, 23, 0, 0).value;
        int slot = baseSlot + g_SessionHostPrimarySelection;
        SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, slot)), 1);
        Slot(scene, slot) = 0;
        CreateTitleAnimationSlot(scene, baseSlot + g_SessionHostPrimarySelection);
        SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, baseSlot + g_SessionHostPrimarySelection)), 3);
        SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, baseSlot + g_SessionHostPrimarySelection)),
            static_cast<short>(selection.position.current + 17));
        SetConfigurationMenuState(menu, 1);
        ScoreRecordingWorkspaceView *workspace =
            static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace);
        if (!workspace->records[g_SessionHostPrimarySelection * 2].difficultyCounts[g_SecondaryActorDifficulty])
        {
            unsigned int id = RelatedId(Slot(scene, baseSlot + g_SessionHostPrimarySelection), 168);
            ClearSecondaryAnimationFlagBit1(&id);
        }
        if (!workspace->records[g_SessionHostPrimarySelection * 2 + 1].difficultyCounts[g_SecondaryActorDifficulty])
        {
            unsigned int id = RelatedId(Slot(scene, baseSlot + g_SessionHostPrimarySelection), 169);
            ClearSecondaryAnimationFlagBit1(&id);
        }
        // The opening delay runs on the setup frame as well.
    }
    case 1:
        if (scene->time.current > 6)
            SetConfigurationMenuState(menu, 2);
        break;
    case 2:
        selection.position.previous = selection.position.current;
        if ((g_InputState.pressed & 0x10) || (g_InputState.repeat & 0x10))
            MoveMenuSelection(&selection, -1);
        if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
            MoveMenuSelection(&selection, 1);
        if (selection.position.previous != selection.position.current)
        {
            QueueMenuSound(0, 10);
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, baseSlot + g_SessionHostPrimarySelection)), 3);
            SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, baseSlot + g_SessionHostPrimarySelection)),
                static_cast<short>(selection.position.current + 7));
        }
        if (g_InputState.pressed & 0x102)
        {
            SetConfigurationMenuState(menu, 4);
            QueueMenuSound(0, 9);
        }
        else if (g_InputState.pressed & 0x80001)
        {
            SetConfigurationMenuState(menu, 3);
            QueueMenuSound(0, 7);
            SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(
                &Slot(scene, baseSlot + g_SessionHostPrimarySelection),
                144 + g_SessionHostPrimarySelection * 4 + selection.position.current), 6);
            if (!(g_StageResourceFlags & 0x10))
                QueueSessionMusicFade(1.0f);
        }
        break;
    case 3:
        if (scene->time.current == 10)
        {
            if (!(g_StageResourceFlags & 0x10))
            {
                ShowSessionTransitionOverlay(480.0f, 392.0f);
                CreateStageTransition(5, 32, 0, 0, 0, 64);
            }
            else
            {
                RememberShot(selection);
                PushMenuSelection(&selection);
                RetireTitleAnimationSlot(scene, 112);
                SetConfigurationMenuPage(menu, 8);
            }
        }
        if (scene->time.current >= 40)
        {
            RememberShot(selection);
            PushMenuSelection(&selection);
            if (g_StageResourceFlags & 0x10)
            {
                RetireTitleAnimationSlot(scene, 112);
                SetConfigurationMenuPage(menu, 8);
            }
            else
            {
                SetConfigurationMenuPage(menu, 2);
                SessionMainRuntimePrefixView *runtime =
                    reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime);
                if (g_SecondaryActorDifficulty < 4)
                {
                    runtime->mode = 7;
                    g_SessionHostAssetTable = g_SessionHostAssetTables[1];
                    g_StageVariant = g_NextStageVariant = 1;
                }
                else
                {
                    g_StageVariant = g_NextStageVariant = 7;
                    runtime->mode = 7;
                    g_SessionHostAssetTable = g_SessionHostAssetTables[7];
                }
            }
        }
        break;
    case 4:
        if (scene->time.current >= 6)
        {
            RememberShot(selection);
            RetireTitleAnimationSlot(scene, baseSlot + g_SessionHostPrimarySelection);
            RetireTitleAnimationSlot(scene, 112);
            SetConfigurationMenuPage(menu, 6);
            PopMenuSelection(&selection);
        }
        break;
    }
    return 1;
}
