#include "TitleMainPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "TitleAnimationSlotEvents.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationVmRelatedScript.hpp"
#include "AnimationVmBindings.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "StageTween.hpp"
#include "SoundEffectEnqueue.hpp"

extern int g_SecondaryActorDifficulty;
int g_TitleMainDifficulty = 1;
int __cdecl HasStoredClearFlag10();

namespace
{
struct MainMenuFields
{
    unsigned char unknown000[0x14];
    void *file, *verticalFile;
    int page, previousPage, state;
    unsigned char unknown028[0x720 - 0x28];
    unsigned int verticalVmId;
    unsigned char unknown724[0x598c - 0x724];
    int savedDifficulty;
    unsigned char unknown5990[0x5c18 - 0x5990];
    unsigned int flags;
};
typedef char MainMenuLayout[(offsetof(MainMenuFields, verticalFile) == 0x18 &&
    offsetof(MainMenuFields, state) == 0x24 &&
    offsetof(MainMenuFields, verticalVmId) == 0x720 &&
    offsetof(MainMenuFields, savedDifficulty) == 0x598c &&
    offsetof(MainMenuFields, flags) == 0x5c18) ? 1 : -1];

// Same clamp as SelectMenuItem, expanded inline by the page owners.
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
__forceinline unsigned int &Slot(TitleSceneView *scene, int index)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[index];
}

// The animation services take the stored word by reference as an id.
__forceinline const AnimationVmId &VmId(const unsigned int &value)
{
    return reinterpret_cast<const AnimationVmId &>(value);
}

// Native main menu sometimes calls the general VM services and sometimes
// inlines the two registry-list searches and the related-script traversal.
__forceinline SceneAnimationVmView *LookupMenuVm(unsigned int id)
{
    if (!id) return 0;
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    for (SceneVmNodeView *node = registry->first; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    for (SceneVmNodeView *node = registry->second; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    return 0;
}
__forceinline SceneAnimationVmView *LookupRelated(SceneAnimationVmView *root, int script)
{
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script || (script == -1 && node->vm != root))
            return node->vm;
    return 0;
}
__forceinline SceneAnimationVmView *FindMainRelated(TitleSceneView *scene, int script)
{
    unsigned int &id = Slot(scene, 0);
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, reinterpret_cast<const AnimationVmId &>(id)));
    if (!root) id = 0;
    return FindRelatedAnimationVmByScript(root, script);
}
__forceinline SceneAnimationVmView *FindMainRelatedInline(TitleSceneView *scene, int script)
{
    unsigned int &id = Slot(scene, 0);
    SceneAnimationVmView *root = LookupMenuVm(id);
    if (!root) id = 0;
    return LookupRelated(root, script);
}
__forceinline SceneAnimationVmView *FindMainRelatedWithLookup(TitleSceneView *scene, int script)
{
    unsigned int &id = Slot(scene, 0);
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, reinterpret_cast<const AnimationVmId &>(id)));
    if (!root) id = 0;
    return LookupRelated(root, script);
}
__forceinline void NotifyAndRun(SceneAnimationVmView *vm, short event)
{
    vm->Notify(event);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
}
__forceinline bool ExtraLocked()
{
    struct ClearFlags { unsigned char unknown000[0x1e9d0], flags[6]; };
    ClearFlags *stored = reinterpret_cast<ClearFlags *>(g_ReplayRecordingWorkspace);
    return !(stored->flags[0] & 0x10) && !(stored->flags[1] & 0x10) &&
        !(stored->flags[2] & 0x10) && !(stored->flags[3] & 0x10) &&
        !(stored->flags[4] & 0x10) && !(stored->flags[5] & 0x10);
}
__forceinline void RetireMainSideAnimations(TitleSceneView *scene, MainMenuFields *fields)
{
    SignalSecondaryAnimationEvent(VmId(Slot(scene, 106)), 1);
    Slot(scene, 106) = 0;
    SignalSecondaryAnimationEvent(VmId(Slot(scene, 107)), 1);
    Slot(scene, 107) = 0;
    SignalSecondaryAnimationEvent(VmId(fields->verticalVmId), 1);
}
// Up and down move the cursor; returns whether the row changed.
__forceinline bool NavigateMainList(MenuSelectionView &selection)
{
    selection.position.previous = selection.position.current;
    if ((g_InputState.pressed & 0x10) ||
        (g_InputState.repeat & 0x10))
        MoveMenuSelection(&selection, -1);
    if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
        MoveMenuSelection(&selection, 1);
    return selection.position.previous != selection.position.current;
}
// A lookup also forgets an id whose animation no longer exists.
__forceinline void *ValidateVm(unsigned int &id)
{
    void *vm = FindAnimationVmById(g_RenderBatch, reinterpret_cast<const AnimationVmId &>(id));
    if (!vm) id = 0;
    return vm;
}
}

int __stdcall UpdateTitleState1(TitleSceneView *scene)
{
    MainMenuFields *fields = reinterpret_cast<MainMenuFields *>(scene);
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    switch (fields->state)
    {
    case 0:
        scene->selection.position.count = 8;
        if (!HasStoredClearFlag10())
            scene->selection.excluded[scene->selection.excludedCount++] = 1;
        if (g_StageResourceFlags & 0x10)
        {
            SetRow(scene->selection, 2);
            g_StageResourceFlags &= ~0x10u;
        }
        SetConfigurationMenuState(menu, 1);
        if (fields->flags & 2)
        {
            CreateTitleAnimationSlot(scene, 99);
            CreateTitleAnimationSlot(scene, 106);
            fields->flags &= ~2u;
        }
        else
        {
            if (!FindAnimationVmById(g_RenderBatch, VmId(Slot(scene, 99))))
            {
                CreateTitleAnimationSlot(scene, 99);
                SignalAndExecuteAnimationEvent(VmId(Slot(scene, 99)), 2);
            }
            if (fields->previousPage != 3)
                SignalAndExecuteAnimationEvent(VmId(Slot(scene, 99)), 2);
            RenderBatchView *renderer = g_RenderBatch;
            if (!FindAnimationVmById(renderer, VmId(Slot(scene, 106))) &&
                !FindAnimationVmById(renderer, VmId(Slot(scene, 107))))
                CreateTitleAnimationSlot(scene, 107);
            SetStageTimer(&scene->time, 180);
        }
        // The opening state is also processed on the initialization frame.
    case 1:
        if (scene->time.current == 180)
        {
            {
                const AnimationVmId rootId = static_cast<SceneAnimationFileView *>(fields->file)
                    ->CreateVmId(0, 0, 23, 0);
                Slot(scene, 0) = rootId.value;
            }
            if (!ValidateVm(fields->verticalVmId))
            {
                AnimationVmId verticalId = static_cast<SceneAnimationFileView *>(fields->verticalFile)->CreateVmId(0, 0, 23, 0);
                fields->verticalVmId = verticalId.value;
            }
            int item = 0;
            for (; item < scene->selection.position.current; ++item)
            {
                NotifyAndRun(FindMainRelated(scene, item + 3), 30);
                NotifyAndRun(FindMainRelated(scene, item + 11), 30);
            }
            for (++item; item < 8; ++item)
            {
                NotifyAndRun(FindMainRelatedInline(scene, item + 3), 31);
                NotifyAndRun(FindMainRelatedInline(scene, item + 11), 31);
            }
            if (ExtraLocked())
            {
                FindMainRelatedWithLookup(scene, 4)->Notify(29);
                FindMainRelatedWithLookup(scene, 12)->Notify(29);
            }
        }
        if (scene->time.current > 190)
        {
            fields->state = 2;
            scene->time.SetFrame(-1);
            SignalAndExecuteAnimationEvent(VmId(Slot(scene, 0)), 3);
            SignalSecondaryAnimationEvent(VmId(Slot(scene, 0)),
                static_cast<short>(scene->selection.position.current + 17));
            int item = 0;
            for (; item < scene->selection.position.current; ++item)
            {
                NotifyAndRun(FindMainRelatedInline(scene, item + 3), 30);
                NotifyAndRun(FindMainRelatedInline(scene, item + 11), 30);
            }
            for (++item; item < 8; ++item)
            {
                NotifyAndRun(FindMainRelatedInline(scene, item + 3), 31);
                NotifyAndRun(FindMainRelatedInline(scene, item + 11), 31);
            }
            if (ExtraLocked())
            {
                FindMainRelatedInline(scene, 4)->Notify(29);
                FindMainRelatedInline(scene, 12)->Notify(29);
            }
        }
        break;
    case 2:
    {
        if (NavigateMainList(scene->selection))
        {
            QueueMenuSound(0, 10);
            SignalAndExecuteAnimationEvent(VmId(Slot(scene, 0)), 3);
            SignalSecondaryAnimationEvent(VmId(Slot(scene, 0)),
                static_cast<short>(scene->selection.position.current + 7));
            int item = 0;
            for (; item < scene->selection.position.current; ++item)
            {
                SignalAndExecuteTitleSlotRelatedAnimation(scene, 0, item + 3, 30);
                SignalAndExecuteTitleSlotRelatedAnimation(scene, 0, item + 11, 30);
            }
            for (++item; item < 8; ++item)
            {
                NotifyAndRun(FindMainRelatedWithLookup(scene, item + 3), 31);
                NotifyAndRun(FindMainRelatedWithLookup(scene, item + 11), 31);
            }
            if (ExtraLocked())
            {
                SignalTitleRootRelatedAnimation(scene, 4);
                SignalTitleRootRelatedAnimation(scene, 12);
            }
        }
        if (g_InputState.pressed & 0x102)
        {
            if (scene->selection.position.current == 7)
            {
                goto ExitMain;
            }
            QueueMenuSound(0, 9);
            SetRow(scene->selection, 7);
            SignalAndExecuteAnimationEvent(VmId(Slot(scene, 0)), 3);
            SignalSecondaryAnimationEvent(VmId(Slot(scene, 0)),
                static_cast<short>(scene->selection.position.current + 7));
            int item = 0;
            for (; item < scene->selection.position.current; ++item)
            {
                NotifyAndRun(FindMainRelatedWithLookup(scene, item + 3), 30);
                NotifyAndRun(FindMainRelatedWithLookup(scene, item + 11), 30);
            }
            for (++item; item < 8; ++item)
            {
                NotifyAndRun(FindMainRelatedInline(scene, item + 3), 31);
                NotifyAndRun(FindMainRelatedInline(scene, item + 11), 31);
            }
            if (ExtraLocked())
            {
                FindMainRelatedInline(scene, 4)->Notify(29);
                FindMainRelatedInline(scene, 12)->Notify(29);
            }
        }
        if (g_InputState.pressed & 0x80001)
        {
            SignalSecondaryAnimationEvent(VmId(Slot(scene, 0)), 6);
            // Every row leaves through its own arm; the compiler merges the
            // shared tails.
            switch (scene->selection.position.current)
            {
            case 0:
                QueueMenuSound(0, 7);
                RetireMainSideAnimations(scene, fields);
                SetConfigurationMenuState(menu, 4);
                break;
            case 1:
                QueueMenuSound(0, 7);
                RetireMainSideAnimations(scene, fields);
                SetConfigurationMenuState(menu, 4);
                break;
            case 2:
                QueueMenuSound(0, 7);
                RetireMainSideAnimations(scene, fields);
                SetConfigurationMenuState(menu, 4);
                break;
            case 3:
                QueueMenuSound(0, 7);
                RetireMainSideAnimations(scene, fields);
                SetConfigurationMenuState(menu, 4);
                break;
            case 4:
                QueueMenuSound(0, 7);
                RetireMainSideAnimations(scene, fields);
                SetConfigurationMenuState(menu, 4);
                break;
            case 5:
                QueueMenuSound(0, 7);
                RetireMainSideAnimations(scene, fields);
                SetConfigurationMenuState(menu, 4);
                QueueMenuSound(0, 7);
                break;
            case 6:
                QueueMenuSound(0, 7);
                SetConfigurationMenuState(menu, 4);
                break;
            case 7:
            ExitMain:
                QueueMenuSound(0, 9);
                SetConfigurationMenuState(menu, 4);
                break;
            default:
                break;
            }
        }
        break;
    }
    case 3:
        break;
    case 4:
        if (scene->time.current < 20) break;
        switch (scene->selection.position.current)
        {
        case 0:
            g_StageResourceFlags &= ~0x10u;
            SignalAndExecuteAnimationEvent(VmId(Slot(scene, 99)), 3);
            SetConfigurationMenuPage(menu, 5);
            PushMenuSelection(&scene->selection);
            {
                int difficulty = g_TitleMainDifficulty;
                if (difficulty >= 4)
                {
                    difficulty = 1;
                    g_TitleMainDifficulty = difficulty;
                    g_SecondaryActorDifficulty = difficulty;
                }
                scene->selection.position.SelectMenuItem(difficulty);
                g_SecondaryActorDifficulty = difficulty;
            }
            break;
        case 1:
        {
            g_StageResourceFlags &= ~0x10u;
            SignalAndExecuteAnimationEvent(VmId(Slot(scene, 99)), 3);
            SetConfigurationMenuPage(menu, 5);
            PushMenuSelection(&scene->selection);
            // Save the actor difficulty before publishing the Extra settings.
            fields->savedDifficulty = g_SecondaryActorDifficulty;
            g_TitleMainDifficulty = 4;
            g_SecondaryActorDifficulty = 4;
            SetRow(scene->selection, 0);
            break;
        }
        case 2:
            g_StageResourceFlags |= 0x10;
            SignalAndExecuteAnimationEvent(VmId(Slot(scene, 99)), 3);
            SetConfigurationMenuPage(menu, 5);
            PushMenuSelection(&scene->selection);
            {
                int difficulty = g_TitleMainDifficulty;
                if (difficulty >= 4)
                {
                    difficulty = 1;
                    g_TitleMainDifficulty = difficulty;
                    g_SecondaryActorDifficulty = difficulty;
                }
                scene->selection.position.SelectMenuItem(difficulty);
                g_SecondaryActorDifficulty = difficulty;
            }
            break;
        case 3:
            SignalAndExecuteAnimationEvent(VmId(Slot(scene, 99)), 3);
            SetConfigurationMenuPage(menu, 11);
            PushMenuSelection(&scene->selection);
            break;
        case 4:
            SignalAndExecuteAnimationEvent(VmId(Slot(scene, 99)), 3);
            SetConfigurationMenuPage(menu, 10);
            PushMenuSelection(&scene->selection);
            break;
        case 5:
            SignalAndExecuteAnimationEvent(VmId(Slot(scene, 99)), 3);
            SetConfigurationMenuPage(menu, 13);
            PushMenuSelection(&scene->selection);
            break;
        case 6:
            SetConfigurationMenuPage(menu, 3);
            PushMenuSelection(&scene->selection);
            break;
        case 7:
            SetConfigurationMenuPage(menu, 2);
            break;
        }
        break;
    }
    return 1;
}
