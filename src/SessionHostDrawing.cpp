#include "SessionHostDrawing.hpp"
#include "AsciiSceneLifetime.hpp"
#include "RuntimeSessionStart.hpp"
#include "SceneTransitionDrawing.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SessionHostEvents.hpp"
#include "SessionHostState.hpp"
#include "StageSceneDrawing.hpp"

namespace
{
struct OverlayHostFields
{
    unsigned char unknown000[0x6cac];
    unsigned int bonusId;
    unsigned char unknown6cb0[0x38];
    float displayedRatio;
    unsigned char unknown6cec[0xc];
    struct LifeMarker { float position; unsigned int color; } markers[4];
    unsigned char unknown6d18[0x30];
    int bonus;
};
struct OverlayDistortionTime
{
    unsigned char unknown000[0x94];
    int frames;
};
typedef char OverlayDrawingLayout[(offsetof(OverlayHostFields, bonusId) == 0x6cac &&
    offsetof(OverlayHostFields, displayedRatio) == 0x6ce8 &&
    offsetof(OverlayHostFields, markers) == 0x6cf8 &&
    offsetof(OverlayHostFields, bonus) == 0x6d48 &&
    offsetof(RuntimeSessionStartSettingsView, powerLimit) == 0x90 &&
    offsetof(RuntimeSessionStartSettingsView, step) == 0x94 &&
    offsetof(RuntimeSessionStartSettingsView, value9c) == 0x9c) ? 1 : -1];

__forceinline unsigned char &Alpha(AsciiSceneView *ascii)
{
    return reinterpret_cast<unsigned char *>(&ascii->selectedIndex)[3];
}
__forceinline unsigned int &Font(AsciiSceneView *ascii)
{
    return *reinterpret_cast<unsigned int *>(ascii->unknown18f94 + 4);
}
__forceinline unsigned int &TextVariant(AsciiSceneView *ascii)
{
    return *reinterpret_cast<unsigned int *>(ascii->unknown18f94 + 8);
}
__forceinline unsigned char VmAlpha(const SceneAnimationVmView *vm)
{
    return reinterpret_cast<const unsigned char *>(&vm->color)[3];
}
__forceinline void Scale(AsciiSceneView *ascii, float scale)
{
    ascii->scaleX = scale;
    ascii->scaleY = scale;
}
__forceinline RuntimeSessionStartSettingsView &Settings()
{
    return *reinterpret_cast<RuntimeSessionStartSettingsView *>(&g_SessionSettings);
}
__forceinline int DisplayedScore(int score, int suffix)
{
    return static_cast<int>(static_cast<unsigned int>(score) * 10 + suffix);
}
__forceinline SceneAnimationVmView *FindOverlayVm(RenderBatchView *renderer, unsigned int &id)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(renderer, AnimationVmId(id)));
    if (!vm) id = 0;
    return vm;
}
__forceinline CameraVector OverlayPoint(float x, float y)
{
    CameraVector point = {x, y, 0.0f};
    return point;
}
__forceinline int ArchivedStageScore()
{
    const ScoreRecordingWorkspaceView *workspace = static_cast<const ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace);
    const unsigned int stage = g_SecondaryActorDifficulty * 6 + g_StageVariant - 1;
    const StoredCharacterRecordView &bank = workspace->records[g_SessionHostPrimarySelection * 2 + g_SessionHostSecondarySelection];
    const StoredStageCellView *cell = reinterpret_cast<const StoredStageCellView *>(
        reinterpret_cast<const unsigned char *>(&bank) + offsetof(StoredCharacterRecordView, stages) + stage * sizeof(StoredStageCellView));
    return static_cast<int>(cell->value);
}
}

__declspec(noinline) int __stdcall DrawSessionHostHud(SessionHostStorageView *host)
{
    // Each native draw call takes the renderer live at that point in the bank.
    RenderBatchView *const volatile &renderer = g_RenderBatch;
    for (int i = 0; i < 8; ++i)
        DrawSceneAnimationVm(renderer, &host->primaryVms[i]);
    for (int i = 0; i < 8; ++i)
        DrawSceneAnimationVm(renderer, &host->secondaryVms[i]);
    SecondaryMasterView *master = g_SecondaryMaster;
    if (master && master->slot01c)
    {
        const SecondaryActorConstructionView *actor = reinterpret_cast<const SecondaryActorConstructionView *>(master->slot01c);
        if (!(actor->state.flags & 0x20) && !(actor->state.flags & 1))
            DrawSceneAnimationVm(renderer, &host->finalVm);
    }
    return 1;
}

__declspec(noinline) int __stdcall DrawSessionHostOverlay(SessionHostStorageView *host)
{
    OverlayHostFields &overlay = *reinterpret_cast<OverlayHostFields *>(host);
    SessionHostEventFieldsView &effect = *reinterpret_cast<SessionHostEventFieldsView *>(host);
    const SessionHostLoadedFieldsView &loaded = *reinterpret_cast<const SessionHostLoadedFieldsView *>(host);
    RenderBatchView *const volatile &liveRenderer = g_RenderBatch;
    RenderBatchView *renderer = liveRenderer;
    AsciiSceneView *ascii;
    CameraVector pos;
    if (!FindOverlayVm(renderer, overlay.bonusId))
        ascii = g_AsciiScene;
    else
    {
        CameraVector pos = {224.0f, 200.0f, 0.0f};
        SceneAnimationVmView *vm = FindOverlayVm(renderer, overlay.bonusId);
        const unsigned char alpha = VmAlpha(vm);
        ascii = g_AsciiScene;
        ascii->mode = 0;
        ascii->alignment = 0;
        Alpha(ascii) = alpha;
        TextVariant(ascii) = 1;
        Font(ascii) = 3;
        QueueAsciiGroupedNumber(&pos, overlay.bonus);
        ascii = g_AsciiScene;
        Font(ascii) = 0;
        TextVariant(ascii) = 0;
        Alpha(ascii) = 255;
        ascii->mode = 1;
        ascii->alignment = 1;
    }

    if (effect.effectActive)
    {
        pos.x = 222.0f;
        pos.y = 192.0f;
        pos.z = 0.0f;
        SceneAnimationVmView *vm = FindOverlayVm(liveRenderer, effect.effectId);
        const OverlayDistortionTime *distortion = reinterpret_cast<const OverlayDistortionTime *>(g_StageDistortionGate);
        if (!distortion)
        {
            effect.effectActive = 0;
            ReleaseSecondaryAnimation(AnimationVmId(effect.effectId));
            effect.effectId = 0;
        }
        else if (!vm)
            effect.effectActive = 0;
        else
        {
            Alpha(ascii) = VmAlpha(vm);
            TextVariant(ascii) = 1;
            Font(ascii) = 3;
            int seconds = distortion->frames / 60;
            if (seconds >= 1000) seconds = 999;
            ascii->QueueTextFormat(&pos, "%3d.", seconds);

            ascii = g_AsciiScene;
            Scale(ascii, 0.6f);
            const OverlayDistortionTime *current = reinterpret_cast<const OverlayDistortionTime *>(g_StageDistortionGate);
            pos.x = 266.0f;
            pos.y = 198.0f;
            ascii->QueueTextFormat(&pos, "%.2ds", (current->frames - current->frames / 60 * 60) * 100 / 60);

            ascii = g_AsciiScene;
            pos.x = 222.0f;
            pos.y = 208.0f;
            ascii->selectedIndex = static_cast<int>(0xff808080u);
            Scale(ascii, 1.0f);
            Alpha(ascii) = VmAlpha(vm);
            int whole, hundredths;
            ReadSessionDistortionBestTime(&whole, &hundredths);
            ascii->QueueTextFormat(&pos, "%3d.", whole);
            ascii = g_AsciiScene;
            Scale(ascii, 0.6f);
            pos.x = 266.0f;
            pos.y = 214.0f;
            ascii->QueueTextFormat(&pos, "%.2ds", hundredths);
            ascii = g_AsciiScene;
            Scale(ascii, 1.0f);
            Alpha(ascii) = 255;
            Font(ascii) = 0;
            TextVariant(ascii) = 0;
            ascii->selectedIndex = -1;
        }
    }

    if (overlay.displayedRatio > 0.0f)
    {
        SceneTransitionRectangle rectangle = {41.0f, 23.0f,
            static_cast<float>(overlay.displayedRatio * 330.0 + 41.0), 25.0f};
        DrawSceneTransitionRectangle(&rectangle, 0xff000000u);
        rectangle.left -= 1.0f;
        rectangle.right -= 1.0f;
        rectangle.top -= 1.0f;
        rectangle.bottom -= 1.0f;
        DrawSceneTransitionRectangle(&rectangle, 0xffffffffu);
        for (int i = 0; i < 4; ++i)
        {
            const OverlayHostFields::LifeMarker &marker = overlay.markers[i];
            if (marker.position != 0.0f)
            {
                const float ratio = marker.position < overlay.displayedRatio ? marker.position : overlay.displayedRatio;
                rectangle.left = 40.0f;
                rectangle.right = static_cast<float>(ratio * 330.0 + 40.0);
                rectangle.top = 22.0f;
                rectangle.bottom = 24.0f;
                DrawSceneTransitionRectangle(&rectangle, marker.color);
            }
        }
    }
    for (int i = 0; i < 4; ++i)
        DrawSceneAnimationVm(liveRenderer, &host->auxiliaryVms[i]);

    ascii = g_AsciiScene;
    Font(ascii) = 3;
    pos.x = 620.0f;
    pos.y = 48.0f;
    pos.z = 0.0f;
    Alpha(ascii) = VmAlpha(&host->primaryVms[0]);
    int highScore, highSuffix;
    if (g_StageResourceFlags & 0x10)
    {
        highScore = ArchivedStageScore();
        if (highScore < loaded.score) highScore = loaded.score;
        highSuffix = 0;
    }
    else
    {
        highScore = Settings().highScore;
        highSuffix = Settings().highScoreContinueCount;
    }
    ascii->mode = 2;
    ascii->alignment = 1;
    QueueAsciiGroupedNumber(&pos, DisplayedScore(highScore, highSuffix));
    pos = OverlayPoint(500.0f, 72.0f);
    pos.x = 620.0f;
    QueueAsciiGroupedNumber(&pos, DisplayedScore(loaded.score, Settings().continueCount));

    ascii = g_AsciiScene;
    ascii->mode = 1;
    ascii->alignment = 1;
    pos = OverlayPoint(540.0f, 152.0f);
    ascii->QueueTextFormat(&pos, "%d.", Settings().power / Settings().step);
    ascii = g_AsciiScene;
    Scale(ascii, 0.6f);
    pos.x = 560.0f;
    pos.y = static_cast<float>(pos.y + 7.0);
    int step = Settings().step;
    ascii->QueueTextFormat(&pos, "%.2d", (Settings().power % step) * 100 / step);
    ascii = g_AsciiScene;
    Scale(ascii, 1.0f);
    pos.y = static_cast<float>(pos.y - 7.0);
    pos.x = 574.0f;
    ascii->QueueTextFormat(&pos, "/%d.", Settings().powerLimit / Settings().step);
    ascii = g_AsciiScene;
    pos.x = 606.0f;
    pos.y = static_cast<float>(pos.y + 7.0);
    Scale(ascii, 0.6f);
    ascii->QueueTextFormat(&pos, "00");
    ascii = g_AsciiScene;
    Scale(ascii, 1.0f);
    ascii->mode = 2;
    ascii->alignment = 1;
    pos = OverlayPoint(620.0f, 176.0f);
    const int graze = Settings().value38 / 100;
    QueueAsciiGroupedNumber(&pos, graze - graze % 10);
    pos = OverlayPoint(620.0f, 200.0f);
    QueueAsciiGroupedNumber(&pos, Settings().value9c);
    ascii = g_AsciiScene;
    ascii->selectedIndex = -1;
    ascii->mode = 1;
    ascii->alignment = 1;
    Alpha(ascii) = 255;
    Font(ascii) = 0;
    TextVariant(ascii) = 0;

    SecondaryMasterView *master = g_SecondaryMaster;
    if (master && loaded.stateIndex0 >= 0 && master->slot01c && !(master->flags & 1) && !host->animations)
    {
        for (int i = 0; i < 2; ++i)
            DrawSceneAnimationVm(liveRenderer, &host->pairedVms[i]);
        ascii = g_AsciiScene;
        pos.x = 394.0f;
        pos.y = 16.0f;
        pos.z = 0.0f;
        TextVariant(ascii) = 1;
        ascii->selectedIndex = host->pairedVms[0].color;
        Font(ascii) = 3;
        ascii->QueueTextFormat(&pos, ".");
        ascii = g_AsciiScene;
        pos.x = 402.0f;
        pos.y = 22.0f;
        Scale(ascii, 0.6f);
        ascii->QueueTextFormat(&pos, "%.2d", loaded.unknown6d3c);
        ascii = g_AsciiScene;
        Scale(ascii, 1.0f);
        ascii->selectedIndex = -1;
        TextVariant(ascii) = 0;
        Font(ascii) = 0;
    }
    return 1;
}

int __fastcall SessionHostDrawCallback(void *context)
{
    return DrawSessionHostHud(static_cast<SessionHostStorageView *>(context));
}

int __fastcall SessionHostOverlayCallback(void *context)
{
    return DrawSessionHostOverlay(static_cast<SessionHostStorageView *>(context));
}
