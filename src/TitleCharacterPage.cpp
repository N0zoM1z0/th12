#include "TitleCharacterPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmFlagBit.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "SessionHostState.hpp"
#include "SoundEffectEnqueue.hpp"

extern int g_SecondaryActorDifficulty;
extern int g_TitleSavedCharacterIndex, g_TitleSavedShotIndex;

namespace
{
struct CharacterClearFlags
{
    unsigned char unknown000[0x1e9d0];
    unsigned char flags[6];
};
__forceinline unsigned int &Slot(TitleSceneView *scene, int slot)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[slot];
}
__forceinline bool CharacterLocked(const CharacterClearFlags *stored, int index)
{
    return !(stored->flags[index * 2] & 0x10) &&
        !(stored->flags[index * 2 + 1] & 0x10);
}
__forceinline void SetRow(MenuSelectionView &selection, int row)
{
    int count = selection.position.count;
    if (count && row >= count) row = count - 1;
    selection.position.current = row;
}
__forceinline unsigned int RelatedId(RenderBatchView *renderer, unsigned int &id, int script)
{
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer, AnimationVmId(id)));
    if (!root) id = 0;
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script)
            return node->vm->id;
    return 0;
}
__forceinline void HideIncompleteCharacter(RenderBatchView *renderer,
    unsigned int &root, ScoreRecordingWorkspaceView *workspace, int character)
{
    int rank = g_SecondaryActorDifficulty;
    if (!workspace->records[character * 2].difficultyCounts[rank] ||
        !workspace->records[character * 2 + 1].difficultyCounts[rank])
    {
        unsigned int id = RelatedId(renderer, root, 136 + character);
        ClearSecondaryAnimationFlagBit1(&id);
    }
}
}

int __stdcall UpdateTitleState6(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    MenuSelectionView &selection = scene->selection;
    switch (menu->state)
    {
    case 0:
    {
        selection.position.count = 3;
        if (g_SecondaryActorDifficulty == 4)
        {
            const CharacterClearFlags *stored =
                reinterpret_cast<const CharacterClearFlags *>(g_ReplayRecordingWorkspace);
            if (CharacterLocked(stored, 0))
            {
                if (selection.position.current == 0) SetRow(selection, 1);
                selection.excluded[selection.excludedCount++] = 0;
            }
            if (CharacterLocked(stored, 1))
            {
                if (selection.position.current == 1)
                    SetRow(selection, CharacterLocked(stored, 0) ? 2 : 0);
                selection.excluded[selection.excludedCount++] = 1;
            }
            if (CharacterLocked(stored, 2))
            {
                if (selection.position.current == 2)
                    SetRow(selection, CharacterLocked(stored, 0) ? 1 : 0);
                selection.excluded[selection.excludedCount++] = 2;
            }
        }
        Slot(scene, 111) = CreateSceneAnimationVmId(scene->menuFile, 111, 23, 0, 0).value;
        SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, 143)), 1);
        Slot(scene, 143) = 0;
        Slot(scene, 143) = CreateSceneAnimationVmId(scene->menuFile, 143, 23, 0, 0).value;
        SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 143)), 3);
        SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, 143)),
            static_cast<short>(selection.position.current + 17));
        SetConfigurationMenuState(menu, 1);
        ScoreRecordingWorkspaceView *workspace =
            static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace);
        RenderBatchView *renderer = g_RenderBatch;
        HideIncompleteCharacter(renderer, Slot(scene, 143), workspace, 0);
        HideIncompleteCharacter(renderer, Slot(scene, 143), workspace, 1);
        HideIncompleteCharacter(renderer, Slot(scene, 143), workspace, 2);
        // Opening delay is also checked on the setup frame.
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
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 143)), 3);
            SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, 143)),
                static_cast<short>(selection.position.current + 7));
        }
        if (g_InputState.pressed & 0x102)
        {
            SetConfigurationMenuState(menu, 4);
            QueueMenuSound(0, 9);
        }
        else if (g_InputState.pressed & 0x80001)
        {
            unsigned int &id = Slot(scene, 143);
            SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(
                &id, 140 + selection.position.current), 6);
            SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(
                &id, 133 + selection.position.current), 6);
            SignalSecondaryAnimationEvent(AnimationVmId(RelatedId(g_RenderBatch, id, 95)), 6);
            SignalSecondaryAnimationEvent(AnimationVmId(RelatedId(g_RenderBatch, id, 96)), 6);
            SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(
                &id, 133 + (selection.position.current + 1) % 3), 1);
            SignalSecondaryAnimationEvent(FindSecondaryAnimationByScript(
                &id, 133 + (selection.position.current + 2) % 3), 1);
            SignalSecondaryAnimationEvent(AnimationVmId(RelatedId(g_RenderBatch, id, 136)), 1);
            SignalSecondaryAnimationEvent(AnimationVmId(RelatedId(g_RenderBatch, id, 137)), 1);
            SignalSecondaryAnimationEvent(AnimationVmId(RelatedId(g_RenderBatch, id, 138)), 1);
            QueueMenuSound(0, 7);
            SetConfigurationMenuState(menu, 3);
        }
        break;
    case 3:
        if (scene->time.current >= 14)
        {
            RetireTitleAnimationSlot(scene, 111);
            SetConfigurationMenuPage(menu, 7);
            int old = g_SessionHostPrimarySelection;
            int character = selection.position.current;
            g_SessionHostPrimarySelection = character;
            g_TitleSavedCharacterIndex = character;
            PushMenuSelection(&selection);
            selection.position.count = 3;
            if (old == character)
            {
                int shot = g_TitleSavedShotIndex;
                SelectMenuItem(shot, &selection.position);
                g_SessionHostSecondarySelection = shot;
            }
            else
            {
                SetRow(selection, 0);
                g_TitleSavedShotIndex = 0;
            }
        }
        break;
    case 4:
        if (scene->time.current >= 6)
        {
            RetireTitleAnimationSlot(scene, 143);
            RetireTitleAnimationSlot(scene, 111);
            SetConfigurationMenuPage(menu, 5);
            g_SessionHostPrimarySelection = selection.position.current;
            PopMenuSelection(&selection);
            g_TitleSavedCharacterIndex = g_SessionHostPrimarySelection;
        }
        break;
    }
    return 1;
}
