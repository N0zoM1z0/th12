#include "TitleCharacterPage.hpp"
#include "TitleMenuState.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationVmFlagBit.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "SessionHostState.hpp"
#include "SoundEffectEnqueue.hpp"

extern int g_SecondaryActorDifficulty;

namespace
{
__forceinline bool MenuInputActive(unsigned int buttons)
{
    return (g_InputState.pressed & buttons) || (g_InputState.repeat & buttons);
}

struct CharacterClearFlags
{
    unsigned char unknown000[0x1e9d0];
    unsigned char flags[6];
};
__forceinline unsigned int &Slot(TitleSceneView *scene, int slot)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[slot];
}
// The animation services take the stored word by reference as an id.
__forceinline const AnimationVmId &VmId(const unsigned int &value)
{
    return reinterpret_cast<const AnimationVmId &>(value);
}
__forceinline bool CharacterLocked(const CharacterClearFlags *stored, int index)
{
    return !(stored->flags[index * 2] & 0x10) &&
        !(stored->flags[index * 2 + 1] & 0x10);
}
__forceinline int ClampRow(int value, int count)
{
    if (value >= count) return count - 1;
    const int nonnegativeMask = value < 0 ? 0 : -1;
    return value & nonnegativeMask;
}
__forceinline void SetRow(MenuSelectionView &selection, int value)
{
    const int count = selection.position.count;
    if (count) selection.position.current = ClampRow(value, count);
    else selection.position.current = value;
}
// Up and down move the cursor; returns whether the row changed.
__forceinline bool NavigateList(MenuSelectionView &selection)
{
    selection.position.previous = selection.position.current;
    if (MenuInputActive(0x10))
        MoveMenuSelection(&selection, -1);
    if (MenuInputActive(0x20))
        MoveMenuSelection(&selection, 1);
    return selection.position.previous != selection.position.current;
}
__forceinline AnimationVmId RelatedId(RenderBatchView *renderer, unsigned int &id, int script)
{
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer, VmId(id)));
    if (!root) id = 0;
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script)
            return reinterpret_cast<const AnimationVmId &>(node->vm->id);
    return AnimationVmId(0);
}
__forceinline void SignalScript(unsigned int &id, int script, short event)
{
    const AnimationVmId found = FindSecondaryAnimationByScript(&id, script);
    SignalSecondaryAnimationEvent(found, event);
}
__forceinline void HideIncompleteCharacter(RenderBatchView *renderer,
    unsigned int &root, ScoreRecordingWorkspaceView *workspace, int character)
{
    int rank = g_SecondaryActorDifficulty;
    if (!workspace->records[character * 2].difficultyCounts[rank] ||
        !workspace->records[character * 2 + 1].difficultyCounts[rank])
    {
        AnimationVmId id = RelatedId(renderer, root, 136 + character);
        ClearSecondaryAnimationFlagBit1(&id.value);
    }
}
}

int __stdcall UpdateTitleState6(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    switch (menu->state)
    {
    case 0:
    {
        scene->selection.position.count = 3;
        if (g_SecondaryActorDifficulty == 4)
        {
            const CharacterClearFlags *stored =
                reinterpret_cast<const CharacterClearFlags *>(g_ReplayRecordingWorkspace);
            if (CharacterLocked(stored, 0))
            {
                if (scene->selection.position.current == 0) SetRow(scene->selection, 1);
                scene->selection.excluded[scene->selection.excludedCount++] = 0;
            }
            if (CharacterLocked(stored, 1))
            {
                if (scene->selection.position.current == 1)
                {
                    if (CharacterLocked(stored, 0)) SetRow(scene->selection, 2);
                    else SetRow(scene->selection, 0);
                }
                scene->selection.excluded[scene->selection.excludedCount++] = 1;
            }
            if (CharacterLocked(stored, 2))
            {
                if (scene->selection.position.current == 2)
                {
                    if (CharacterLocked(stored, 0)) SetRow(scene->selection, 1);
                    else SetRow(scene->selection, 0);
                }
                scene->selection.excluded[scene->selection.excludedCount++] = 2;
            }
        }
        {
            const AnimationVmId id = static_cast<SceneAnimationFileView *>(scene->menuFile)->CreateVmId(111, 0, 23, 0);
            Slot(scene, 111) = id.value;
        }
        SignalSecondaryAnimationEvent(VmId(Slot(scene, 143)), 1);
        Slot(scene, 143) = 0;
        {
            const AnimationVmId id = static_cast<SceneAnimationFileView *>(scene->menuFile)->CreateVmId(143, 0, 23, 0);
            Slot(scene, 143) = id.value;
        }
        SignalAndExecuteAnimationEvent(VmId(Slot(scene, 143)), 3);
        SignalSecondaryAnimationEvent(VmId(Slot(scene, 143)),
            static_cast<short>(scene->selection.position.current + 17));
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
        if (NavigateList(scene->selection))
        {
            QueueMenuSound(0, 10);
            SignalAndExecuteAnimationEvent(VmId(Slot(scene, 143)), 3);
            SignalSecondaryAnimationEvent(VmId(Slot(scene, 143)),
                static_cast<short>(scene->selection.position.current + 7));
        }
        if (g_InputState.pressed & 0x102)
        {
            SetConfigurationMenuState(menu, 4);
            QueueMenuSound(0, 9);
        }
        else if (g_InputState.pressed & 0x80001)
        {
            unsigned int &id = Slot(scene, 143);
            SignalScript(id, 140 + scene->selection.position.current, 6);
            SignalScript(id, 133 + scene->selection.position.current, 6);
            SignalSecondaryAnimationEvent(RelatedId(g_RenderBatch, id, 95), 6);
            SignalSecondaryAnimationEvent(RelatedId(g_RenderBatch, id, 96), 6);
            SignalScript(id, 133 + (scene->selection.position.current + 1) % 3, 1);
            SignalScript(id, 133 + (scene->selection.position.current + 2) % 3, 1);
            SignalSecondaryAnimationEvent(RelatedId(g_RenderBatch, id, 136), 1);
            SignalSecondaryAnimationEvent(RelatedId(g_RenderBatch, id, 137), 1);
            SignalSecondaryAnimationEvent(RelatedId(g_RenderBatch, id, 138), 1);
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
            int character = scene->selection.position.current;
            g_SessionHostPrimarySelection = scene->selection.position.current;
            g_TitleSavedCharacterIndex = g_SessionHostPrimarySelection;
            PushMenuSelection(&scene->selection);
            scene->selection.position.count = 3;
            if (old != character)
            {
                SetRow(scene->selection, 0);
                g_TitleSavedShotIndex = 0;
            }
            else
            {
                int shot = g_TitleSavedShotIndex;
                scene->selection.position.SelectMenuItem(shot);
                g_SessionHostSecondarySelection = shot;
            }
        }
        break;
    case 4:
        if (scene->time.current >= 6)
        {
            RetireTitleAnimationSlot(scene, 143);
            RetireTitleAnimationSlot(scene, 111);
            SetConfigurationMenuPage(menu, 5);
            g_SessionHostPrimarySelection = scene->selection.position.current;
            PopMenuSelection(&scene->selection);
            g_TitleSavedCharacterIndex = g_SessionHostPrimarySelection;
        }
        break;
    }
    return 1;
}
