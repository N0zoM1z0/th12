#include "TitleOptionsPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "AnimationVmBindings.hpp"
#include "AnimationVmEvents.hpp"
#include "AnimationSpriteBinding.hpp"
#include "MainRuntime.hpp"
#include "SoundQueue.hpp"

extern const char g_TitleSetVolumeCommand[] = "SetVol";

namespace
{
struct TitleVolumeSettingsView
{
    unsigned char unknown000[0x1e8];
    signed char music, effects;
};
struct TitleSoundOutputView
{
    unsigned char unknown000[0x529c];
    int attenuation;
};
typedef char TitleOptionsVolumeLayout[(offsetof(TitleVolumeSettingsView, music) == 0x1e8 &&
    offsetof(TitleVolumeSettingsView, effects) == 0x1e9 &&
    offsetof(TitleSoundOutputView, attenuation) == 0x529c) ? 1 : -1];

__forceinline unsigned int &RootId(TitleSceneView *scene)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[1];
}

__forceinline SceneAnimationVmView *FindRelated(SceneAnimationVmView *root, int script)
{
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script || (script == -1 && node->vm != root))
            return node->vm;
    return 0;
}

__forceinline SceneAnimationVmView *LookupInline(unsigned int id)
{
    if (!id) return 0;
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    for (SceneVmNodeView *node = registry->first; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    for (SceneVmNodeView *node = registry->second; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    return 0;
}

__forceinline SceneAnimationVmView *ChildInline(TitleSceneView *scene, int script)
{
    unsigned int &id = RootId(scene);
    SceneAnimationVmView *root = LookupInline(id);
    if (!root) id = 0;
    return FindRelated(root, script);
}

__forceinline SceneAnimationVmView *ChildByLookup(TitleSceneView *scene,
    RenderBatchView *renderer, int script)
{
    unsigned int &id = RootId(scene);
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer, reinterpret_cast<const AnimationVmId &>(id)));
    if (!root) id = 0;
    return FindRelated(root, script);
}

__forceinline void Highlight(TitleSceneView *scene, int script, short event)
{
    SceneAnimationVmView *vm = ChildInline(scene, script);
    vm->Notify(event);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
}

__forceinline void HighlightByLookup(TitleSceneView *scene, int script, short event)
{
    SceneAnimationVmView *vm = ChildByLookup(scene, g_RenderBatch, script);
    vm->Notify(event);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
}

__forceinline unsigned int FindRelatedId(SceneAnimationVmView *root, int script)
{
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script || (script == -1 && node->vm != root))
            return node->vm->id;
    return 0;
}

// The volume display resolves a related script's ID from the refreshed root.
__forceinline unsigned int ChildIdByLookup(TitleSceneView *scene,
    RenderBatchView *renderer, int script)
{
    unsigned int &id = RootId(scene);
    SceneAnimationVmView *root = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer, reinterpret_cast<const AnimationVmId &>(id)));
    if (!root) id = 0;
    return FindRelatedId(root, script);
}

// The native volume-display owner first obtains a related script's ID,
// then resolves that ID through the same captured renderer.
__forceinline SceneAnimationVmView *VolumeChild(TitleSceneView *scene,
    RenderBatchView *renderer, int script)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(renderer,
        AnimationVmId(ChildIdByLookup(scene, renderer, script))));
}

__forceinline void Digit(TitleSceneView *scene, RenderBatchView *renderer,
    int script, signed char &volume, int divisor, int spriteBase)
{
    SceneAnimationVmView *vm = VolumeChild(scene, renderer, script);
    if (vm)
    {
        int digit = divisor == 100 ? volume / 100 : (volume / divisor) % 10;
        vm->file->BindSprite(reinterpret_cast<AnimationVmView *>(vm), digit + spriteBase);
    }
}

__forceinline void Visible(TitleSceneView *scene, RenderBatchView *renderer,
    int script, bool visible)
{
    unsigned int &flags = VolumeChild(scene, renderer, script)->flags.value;
    if (visible) flags |= 2;
    else flags &= ~2u;
}

__forceinline void LeadingDigits(TitleSceneView *scene, RenderBatchView *renderer,
    signed char &volume, int first, int second)
{
    if (volume < 10)
    {
        Visible(scene, renderer, first, false);
        Visible(scene, renderer, first + 1, false);
        Visible(scene, renderer, second, false);
        Visible(scene, renderer, second + 1, false);
        return;
    }

    AnimationVmId lastId(0);
    if (volume < 100)
    {
        Visible(scene, renderer, first, false);
        Visible(scene, renderer, first + 1, true);
        Visible(scene, renderer, second, false);
        lastId.value = ChildIdByLookup(scene, renderer, second + 1);
    }
    else
    {
        Visible(scene, renderer, first, true);
        Visible(scene, renderer, first + 1, true);
        Visible(scene, renderer, second, true);
        lastId.value = ChildIdByLookup(scene, renderer, second + 1);
    }
    // Share the final ID lookup and visibility store, not the related-script walks.
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer, lastId));
    unsigned int &lastFlags = vm->flags.value;
    lastFlags |= 2;
}
}

void __stdcall HighlightTitleOptions(TitleSceneView *scene)
{
    int row = 0;
    for (; row < scene->selection.position.current; ++row)
    {
        Highlight(scene, row + 0x13, 30);
        Highlight(scene, row + 0x18, 30);
    }
    for (++row; row < 5; ++row)
    {
        Highlight(scene, row + 0x13, 31);
        Highlight(scene, row + 0x18, 31);
    }
    if (scene->selection.position.current > 0)
    {
        Highlight(scene, 0x1d, 30);
        Highlight(scene, 0x1e, 30);
        Highlight(scene, 0x1f, 30);
        Highlight(scene, 0x20, 30);
        Highlight(scene, 0x21, 30);
        Highlight(scene, 0x22, 30);
        Highlight(scene, 0x23, 30);
        Highlight(scene, 0x24, 30);
    }
    if (scene->selection.position.current > 1)
    {
        Highlight(scene, 0x25, 30);
        Highlight(scene, 0x26, 30);
        Highlight(scene, 0x27, 30);
        Highlight(scene, 0x28, 30);
        Highlight(scene, 0x29, 30);
        Highlight(scene, 0x2a, 30);
        Highlight(scene, 0x2b, 30);
        Highlight(scene, 0x2c, 30);
    }
    else if (scene->selection.position.current < 1)
    {
        Highlight(scene, 0x25, 31);
        Highlight(scene, 0x26, 31);
        Highlight(scene, 0x27, 31);
        HighlightByLookup(scene, 0x28, 31);
        HighlightByLookup(scene, 0x29, 31);
        HighlightByLookup(scene, 0x2a, 31);
        HighlightByLookup(scene, 0x2b, 31);
        HighlightByLookup(scene, 0x2c, 31);
    }
}

void __stdcall ApplyTitleOptions(TitleSceneView *scene)
{
    TitleVolumeSettingsView &settings =
        *reinterpret_cast<TitleVolumeSettingsView *>(&g_MainRuntime);
    g_MusicVolume = settings.music;
    EnqueueSoundCommand(&g_SoundManagerQueue, 8, 0, g_TitleSetVolumeCommand);
    g_SoundEffectVolume = settings.effects;
    TitleSoundOutputView &output =
        *reinterpret_cast<TitleSoundOutputView *>(&g_SoundManagerQueue);
    if (g_SoundEffectVolume)
    {
        // Native gain uses the published music volume, not the second byte.
        float gain = static_cast<float>(g_MusicVolume / 100.0);
        gain = 1.0f - gain;
        gain *= gain;
        gain *= gain;
        gain = 1.0f - gain;
        output.attenuation = -5000 - static_cast<int>(gain * -5000.0);
    }
    else
        output.attenuation = -10000;

    RenderBatchView *renderer = g_RenderBatch;
    Digit(scene, renderer, 0x1d, settings.music, 100, 0x2c);
    Digit(scene, renderer, 0x1e, settings.music, 10, 0x2c);
    Digit(scene, renderer, 0x1f, settings.music, 1, 0x2c);
    Digit(scene, renderer, 0x21, settings.music, 100, 0x37);
    Digit(scene, renderer, 0x22, settings.music, 10, 0x37);
    Digit(scene, renderer, 0x23, settings.music, 1, 0x37);
    Digit(scene, renderer, 0x25, settings.effects, 100, 0x2c);
    Digit(scene, renderer, 0x26, settings.effects, 10, 0x2c);
    Digit(scene, renderer, 0x27, settings.effects, 1, 0x2c);
    Digit(scene, renderer, 0x29, settings.effects, 100, 0x37);
    Digit(scene, renderer, 0x2a, settings.effects, 10, 0x37);
    Digit(scene, renderer, 0x2b, settings.effects, 1, 0x37);
    LeadingDigits(scene, renderer, settings.music, 0x1d, 0x21);
    LeadingDigits(scene, renderer, settings.effects, 0x25, 0x29);
}
