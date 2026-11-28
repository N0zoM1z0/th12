#include "SessionDistortion.hpp"
#include "AnimationVmExecutionState.hpp"
#include "AnimationVmBindings.hpp"
#include "SecondaryActorGlobals.hpp"
#include "SessionHostState.hpp"
#include "SessionLowerCleanup.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include "TextSurfaceRendering.hpp"
#include "SpriteText.hpp"
#include "ProjectedAnimation.hpp"
#include "FoggedAnimation.hpp"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime = {0};
TextSurfaceView g_TextSurface = {0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
SecondaryMasterView *g_SecondaryMaster;
SecondaryHostFilesView *g_SecondaryActorFiles;
StageDistortionGateView *g_StageDistortionGate;
ReplaySessionView *g_ReplaySession;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
SessionSettingsPrefixView g_SessionSettings;
void *g_SessionOwner43c4;
int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;
unsigned int g_StageVariant;
float g_AnimationTimeScale = 1.0f;
RandomStateView g_PrimaryRandomState = {0x1234, 0, 0}, g_TextRandomState = {0x5678, 0, 0};
CameraVector g_AnimationExternalVector = {0, 0, 0};
RenderVertex g_AnimationQuad[4];
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
// Synthetic resources, not canonical data owners.
const TextPixelFormat g_TextPixelFormats[] = {
    {D3DFMT_A4R4G4B4, 16, 0xf000, 0x0f00, 0x00f0, 0x000f},
    {D3DFMT_A8R8G8B8, 32, 0xff000000, 0xff0000, 0xff00, 0xff},
    {-1, 0, 0, 0, 0, 0}
};
const char g_FontFaceGothic[] = "Arial", g_FontFaceMincho[] = "Times New Roman";
HFONT g_LargeGothicFont, g_LargeMinchoFont, g_SmallGothicFont, g_SmallMinchoFont;

namespace
{
FARPROC Sdk(const char *name)
{
    static HMODULE module = LoadLibraryA("d3dx9_40.dll"); assert(module);
    FARPROC result = GetProcAddress(module, name); assert(result); return result;
}
SessionDistortionFields *observed, *replacement;
SecondaryActorConstructionView *actorInput;
int uploads, replayMode, observedIndex, mutateAtUpload;
const char *observedName;
unsigned char *expectedPixels;
}

// Only SDK boundaries are wrapped. Every call forwards to the real DLL.
#define FORWARD_ROTATION(axis) \
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotation##axis(D3DMATRIX *out, float angle) \
{ typedef D3DMATRIX *(WINAPI *Function)(D3DMATRIX *, float); \
  return reinterpret_cast<Function>(Sdk("D3DXMatrixRotation" #axis))(out, angle); }
FORWARD_ROTATION(X)
FORWARD_ROTATION(Y)
FORWARD_ROTATION(Z)
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *out, const D3DMATRIX *a, const D3DMATRIX *b)
{ typedef D3DMATRIX *(WINAPI *Function)(D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *);
  return reinterpret_cast<Function>(Sdk("D3DXMatrixMultiply"))(out, a, b); }
extern "C" CameraVector *WINAPI D3DXVec3Project(CameraVector *out, const CameraVector *v,
    const D3DVIEWPORT9 *viewport, const D3DMATRIX *projection, const D3DMATRIX *view, const D3DMATRIX *world)
{ typedef CameraVector *(WINAPI *Function)(CameraVector *, const CameraVector *, const D3DVIEWPORT9 *,
    const D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *);
  return reinterpret_cast<Function>(Sdk("D3DXVec3Project"))(out, v, viewport, projection, view, world); }
extern "C" FogTransformVector *WINAPI D3DXVec3Transform(FogTransformVector *out,
    const CameraVector *v, const D3DMATRIX *matrix)
{ typedef FogTransformVector *(WINAPI *Function)(FogTransformVector *, const CameraVector *, const D3DMATRIX *);
  return reinterpret_cast<Function>(Sdk("D3DXVec3Transform"))(out, v, matrix); }
extern "C" HRESULT WINAPI D3DXLoadSurfaceFromMemory(IDirect3DSurface9 *destination,
    const PALETTEENTRY *destinationPalette, const RECT *destinationRect,
    const void *source, D3DFORMAT format, UINT pitch, const PALETTEENTRY *sourcePalette,
    const RECT *sourceRect, DWORD filter, D3DCOLOR key)
{
    typedef HRESULT (WINAPI *Function)(IDirect3DSurface9 *, const PALETTEENTRY *, const RECT *,
        const void *, D3DFORMAT, UINT, const PALETTEENTRY *, const RECT *, DWORD, D3DCOLOR);
    Function function = reinterpret_cast<Function>(Sdk("D3DXLoadSurfaceFromMemory"));
    if (!observed)
        return function(destination, destinationPalette, destinationRect, source, format, pitch,
            sourcePalette, sourceRect, filter, key);
    assert(observed && observed->index == observedIndex && !strcmp(observed->name, observedName));
    assert((observed->flags & 0x5b) == 3 && observed->state090 == 1);
    assert(observed->time.previous == -1 && !observed->time.current && !observed->time.fraction);
    assert(observed->animationIds[0] && observed->animationIds[1] && observed->animationIds[2]);
    assert(observed->positionId == 0x76543210 && observed->primaryId == 0x12345678);
    SceneAnimationVmView *text = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(observed->animationIds[1])));
    assert(text && text->scriptId == 74 && !(text->flags.value & 1) && text->sprite);
    assert(g_SoundManagerQueue.effects.ids[0] == -1);
    assert(!memcmp(g_TextSurface.pixels, expectedPixels, g_TextSurface.imageBytes));
    if (replayMode != 1)
    {
        unsigned char *records = reinterpret_cast<unsigned char *>(g_ReplayRecordingWorkspace);
        SessionDistortionRecord *selected = reinterpret_cast<SessionDistortionRecord *>(records +
            3 * 0x45f4 + observedIndex * 0x90 + 0x66c);
        assert(!strcmp(selected->name, observedName));
    }
    if (mutateAtUpload)
    {
        // The SDK callback changes live inputs after the three text VMs exist.
        // Start must retain its captured gate and read the later stage/actor live.
        g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(replacement);
        g_StageVariant = 7;
        actorInput->state.world.position.x = 33.5f;
    }
    HRESULT result = function(
        destination, destinationPalette, destinationRect, source, format, pitch,
        sourcePalette, sourceRect, filter, key);
    assert(SUCCEEDED(result)); ++uploads; return result;
}

namespace
{
struct Command
{
    AnimationVmInstruction instruction;
    AnimationVmOperand operands[3];
};
struct Program
{
    Command commands[4];
    int count;
    Program() : count(0) { memset(commands, 0, sizeof(commands)); }
    void Add(short opcode, int operand = 0)
    {
        assert(count < 4); Command &command = commands[count++];
        command.instruction.opcode = opcode;
        command.instruction.byteSize = sizeof(Command);
        command.operands[0].integer = operand;
    }
    unsigned char *Bytes() { return reinterpret_cast<unsigned char *>(commands); }
};
SceneAnimationVmView *Lookup(unsigned int id)
{ return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, AnimationVmId(id))); }
void Examples(IDirect3DTexture9 *texture)
{
    Program ordinary, textProgram, related;
    ordinary.Add(2); textProgram.Add(3, 0); textProgram.Add(1); // Bind a real sprite, then hide until formatted.
    related.Add(88, 125); related.Add(88, 126); related.Add(2);
    unsigned char *scripts[138];
    for (int i = 0; i < 138; ++i) scripts[i] = ordinary.Bytes();
    scripts[74] = textProgram.Bytes(); scripts[127] = related.Bytes();
    AnimationChunkHeaderView data; memset(&data, 0, sizeof(data));
    AnimationDocumentTextureView textureView; memset(&textureView, 0, sizeof(textureView)); textureView.texture = texture;
    AnimationSpriteView sprite; memset(&sprite, 0, sizeof(sprite)); sprite.texture = &textureView;
    sprite.left = 10; sprite.top = 5; sprite.right = 106; sprite.bottom = 25;
    sprite.width = 96; sprite.height = 20; sprite.textureWidth = 1024; sprite.textureHeight = 64;
    sprite.scaleX = sprite.scaleY = 1;
    // The supplied name A%%B must reach vsprintf as a format and draw A%B.
    RenderSpriteText(17, "A%B", 0, texture, &sprite, 72, 0xffffff, 0, 0, 0);
    expectedPixels = static_cast<unsigned char *>(malloc(g_TextSurface.imageBytes)); assert(expectedPixels);
    memcpy(expectedPixels, g_TextSurface.pixels, g_TextSurface.imageBytes);
    SceneAnimationFileView files[4]; memset(files, 0, sizeof(files));
    for (int i = 0; i < 4; ++i)
    { files[i].scripts = scripts; files[i].data = &data; files[i].sprites = &sprite; files[i].index = i; }
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54)); assert(g_RenderBatch);
    SceneVmRegistryView *registry = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    SceneVmPoolView *pool = reinterpret_cast<SceneVmPoolView *>(g_RenderBatch);
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView))); assert(g_AsciiScene);
    g_AsciiScene->transitionFile = &files[0];
    *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x588) = &files[1];
    SecondaryMasterView master;
    reinterpret_cast<void **>(&master.actorFile)[2] = &files[2];
    reinterpret_cast<void **>(&master.actorFile)[3] = &files[3];
    // Passive actor input; this does not claim native actor construction.
    actorInput = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(SecondaryActorConstructionView)));
    assert(actorInput); master.slot01c = reinterpret_cast<SecondaryActorDeleteView *>(actorInput);
    g_SecondaryActorFiles = static_cast<SecondaryHostFilesView *>(calloc(1, sizeof(SecondaryHostFilesView)));
    assert(g_SecondaryActorFiles); g_SecondaryActorFiles->file = reinterpret_cast<AnimationFileView *>(&files[0]);
    g_ReplaySession = static_cast<ReplaySessionView *>(calloc(1, sizeof(ReplaySessionView))); assert(g_ReplaySession);
    unsigned char *records = static_cast<unsigned char *>(calloc(1, 0x1c000)); assert(records);
    g_ReplayRecordingWorkspace = reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(records);
    SessionVmOwner43c4View *host = static_cast<SessionVmOwner43c4View *>(calloc(1, sizeof(SessionVmOwner43c4View)));
    assert(host); g_SessionOwner43c4 = host;
    SessionDistortionFields gate, other;
    float alternateScale = 0.5f;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    const int stages[] = {1,2,3,4,5,5,6,7,7,0,8};
    const int selections[] = {0,0,0,0,23,24,0,-1,24,0,0};
    const int rootScripts[] = {14,17,11,20,11,11,13,14,12,-1,-1};
    const int secondScripts[] = {21,25,18,27,14,18,20,18,20,-1,-1};
    for (int locked = 0; locked < 2; ++locked)
    for (int scenario = 0; scenario < 11; ++scenario)
    {
        memset(g_RenderBatch, 0, 0x88ed54);
        for (int i = 0; i < 4; ++i) files[i].unknown130 = 0;
        memset(&gate, 0xa4, sizeof(gate)); memset(&other, 0x5a, sizeof(other));
        unsigned char expectedOther[sizeof(other)]; memcpy(expectedOther, &other, sizeof(other));
        g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(&gate);
        gate.primaryId = 0x12345678; gate.positionId = 0x76543210;
        gate.flags = 0x80000078; gate.time.flags = locked ? 0x81 : 0x80; gate.time.scale = &alternateScale;
        actorInput->state.world.position.x = 1.5f; actorInput->state.world.position.y = -2.25f; actorInput->state.world.position.z = -0.0f;
        g_StageVariant = stages[scenario];
        *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_SessionSettings) + 0x78) = selections[scenario];
        int difficulty = scenario == 4 ? INT_MAX : scenario == 5 ? 60 : scenario == 7 ? -20 : 2;
        SecondaryGlobalSettings().difficulty = difficulty;
        replayMode = scenario % 3;
        *reinterpret_cast<int *>(g_ReplaySession->unknown010) = replayMode;
        g_SessionHostPrimarySelection = g_SessionHostSecondarySelection = 1;
        observedIndex = 2; observedName = "A%%B";
        memset(records, 0xa5, 0x1c000);
        SessionDistortionRecord *selected = reinterpret_cast<SessionDistortionRecord *>(records + 3 * 0x45f4 + 2 * 0x90 + 0x66c);
        SessionDistortionRecord *combined = reinterpret_cast<SessionDistortionRecord *>(records + 2 * 0x90 + 0x1aa24);
        int attempts = scenario % 3 == 0 ? -2 : scenario % 3 == 1 ? 99999 : 99998;
        selected->attempts = attempts; combined->attempts = 99999;
        unsigned char replayCopy[0x1c000]; memcpy(replayCopy, records, sizeof(replayCopy));
        host->selectionGate = scenario & 1;
        memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
        for (int i = 0; i < 12; ++i) g_SoundManagerQueue.effects.ids[i] = -1;
        g_SoundEffectEnqueueDescriptors[34].enqueueValue = 71;
        g_MainRuntime.flags = locked ? 0x8000 : 0;
        observed = &gate; replacement = &other; mutateAtUpload = locked && scenario == 9;
        int before = uploads;
        StartSessionDistortion(2, observedName, scenario - 7);
        observed = NULL;
        assert(uploads == before + 1 && !memcmp(&other, expectedOther, sizeof(other)));
        assert(gate.time.flags == 0x81 && gate.time.scale == (locked ? &alternateScale : &g_AnimationTimeScale));
        assert(gate.flags == (0x80000003u | (host->selectionGate ? 0x20 : 0)) && gate.duration == scenario - 7);
        assert(gate.origin.x == (mutateAtUpload ? 33.5f : 1.5f) && gate.origin.y == -2.25f &&
            !memcmp(&gate.origin.z, &actorInput->state.world.position.z, 4));
        SceneAnimationVmView *position = Lookup(gate.positionId); assert(position && position->scriptId == 127);
        assert(position->offset.x == gate.origin.x + 224 && position->offset.y == 13.75f &&
            !memcmp(&position->offset.z, &gate.origin.z, 4));
        int childCount = 0;
        for (SceneVmNodeView *node = &position->drawNode; node; node = node->next)
        {
            if (node->vm->scriptId == 125 || node->vm->scriptId == 126)
            { assert(reinterpret_cast<AnimationVmExecutionView *>(node->vm)->integers[2] == scenario - 7); ++childCount; }
        }
        assert(childCount == 2);
        assert(Lookup(gate.animationIds[0])->scriptId == 1 && Lookup(gate.animationIds[2])->scriptId == 2);
        assert(Lookup(gate.animationIds[1])->flags.value & 1);
        int score = static_cast<int>((static_cast<unsigned int>(difficulty) + g_StageVariant) * 2000000u);
        assert(gate.rawScore == score && gate.limitedScore == (score > 99999999 ? 99999999 : score));
        if (replayMode == 1) assert(!memcmp(records, replayCopy, sizeof(replayCopy)));
        else
        {
            assert(!strcmp(selected->name, observedName) && !strcmp(combined->name, observedName));
            assert(selected->attempts == (attempts < 99999 ? attempts + 1 : attempts) && combined->attempts == 99999);
            strcpy(reinterpret_cast<SessionDistortionRecord *>(replayCopy + 3 * 0x45f4 + 2 * 0x90 + 0x66c)->name, observedName);
            reinterpret_cast<SessionDistortionRecord *>(replayCopy + 3 * 0x45f4 + 2 * 0x90 + 0x66c)->attempts = selected->attempts;
            strcpy(reinterpret_cast<SessionDistortionRecord *>(replayCopy + 2 * 0x90 + 0x1aa24)->name, observedName);
            assert(!memcmp(records, replayCopy, sizeof(replayCopy)));
        }
        assert(g_SoundManagerQueue.effects.ids[0] == 34 && g_SoundManagerQueue.effects.counts[0] == 1);
        int root = mutateAtUpload ? 14 : rootScripts[scenario];
        int second = mutateAtUpload ? 18 : secondScripts[scenario];
        int slot = mutateAtUpload || scenario == 4 || scenario == 7 ? 3 : 2;
        int count = 0; SceneAnimationVmView *last = NULL;
        for (SceneVmNodeView *node = registry->first; node; node = node->next)
        { assert(node->vm->layer == 23); ++count; last = node->vm; }
        assert(count == (root < 0 ? 7 : 9) && registry->executedScripts == static_cast<unsigned int>(count));
        if (root < 0) assert(gate.primaryId == 0x12345678 && last->scriptId == 137);
        else
        {
            assert(Lookup(gate.primaryId)->scriptId == root && Lookup(gate.primaryId)->file == &files[slot]);
            assert(last->scriptId == second && last->file == &files[slot]);
        }
        assert(!g_MainRuntime.criticalDepth[9] && pool->cursor == count);
        assert(g_StageDistortionGate == reinterpret_cast<StageDistortionGateView *>(mutateAtUpload ? &other : &gate));
        printf("start scenario %d lock %d passed\n", scenario, locked); fflush(stdout);
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]); g_MainRuntime.flags = 0;
    free(expectedPixels); expectedPixels = NULL;
    free(host); free(g_ReplaySession); free(records); free(g_SecondaryActorFiles); free(actorInput); free(g_AsciiScene); free(g_RenderBatch);
    g_RenderBatch = NULL; g_AsciiScene = NULL; g_StageDistortionGate = NULL;
}
}

int main()
{
    _set_abort_behavior(0, _CALL_REPORTFAULT);
    HMODULE module = LoadLibraryA("d3d9.dll"); assert(module);
    typedef IDirect3D9 *(WINAPI *CreateD3D)(UINT);
    CreateD3D create = reinterpret_cast<CreateD3D>(GetProcAddress(module, "Direct3DCreate9")); assert(create);
    IDirect3D9 *d3d = create(D3D_SDK_VERSION); assert(d3d);
    HWND window = CreateWindowExA(0, "STATIC", "TH12 start source test", WS_OVERLAPPEDWINDOW,
        0, 0, 64, 64, NULL, NULL, GetModuleHandleA(NULL), NULL); assert(window);
    D3DPRESENT_PARAMETERS presentation; memset(&presentation, 0, sizeof(presentation));
    presentation.Windowed = TRUE; presentation.SwapEffect = D3DSWAPEFFECT_DISCARD;
    presentation.hDeviceWindow = window; presentation.BackBufferWidth = presentation.BackBufferHeight = 64;
    IDirect3DDevice9 *device = NULL;
    HRESULT result = d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, window,
        D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_FPU_PRESERVE, &presentation, &device);
    assert(SUCCEEDED(result) && device);
    IDirect3DTexture9 *texture = NULL;
    result = device->CreateTexture(1024, 64, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &texture, NULL);
    assert(SUCCEEDED(result) && texture);
    InitializeTextResources(); assert(g_TextSurface.pixels && g_LargeGothicFont);
    Examples(texture);
    DeleteObject(g_LargeGothicFont); DeleteObject(g_LargeMinchoFont);
    DeleteObject(g_SmallGothicFont); DeleteObject(g_SmallMinchoFont);
    assert(ReleaseTextSurface());
    texture->Release(); device->Release(); d3d->Release(); DestroyWindow(window);
    return 0;
}
