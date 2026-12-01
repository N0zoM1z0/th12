#include "AsciiTextDrawing.hpp"
#include "AsciiGlyphSprite.hpp"
#include "AnimationDrawingViews.hpp"
#include <assert.h>
#include <limits>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
RenderVertex g_AnimationQuad[4];

namespace
{
AsciiSceneView *owner;
AsciiQueuedText request;
AnimationDocumentView files[2];
AnimationSpriteView sprites[2][512];
RenderBatchView *renderers[3];
struct Event
{
    int file, sprite;
    unsigned int color, flags, flags2;
    CameraVector position;
    float width, height, scaleX, scaleY;
} events[64];
int builds, submits;
bool mutate;
SceneAnimationVmView &Vm() { return owner->primaryVm; }
void Reset(unsigned int font, const char *text)
{
    memset(owner, 0, sizeof(*owner)); memset(&request, 0, sizeof(request));
    owner->transitionFile = files; owner->digits = 9;
    Vm().sprite = &sprites[0][7]; Vm().flags.value = 0x96abcde7; Vm().flags2 = 0x12345678;
    Vm().width = -1; Vm().height = -2;
    request.position.x = 100; request.position.y = 200; request.position.z = 3;
    request.scaleX = request.scaleY = 1; request.color = 0xffaabbcc;
    request.mode = request.alignment = 1; request.font = font;
    strcpy(request.text, text); builds = submits = 0; mutate = false;
    g_RenderBatch = renderers[0];
}
void DrawRequest()
{
    DrawAsciiTextRequest(owner, &request);
    assert(builds == submits);
    assert(Vm().flags.value == ((0x96abcde7u & 0xffafffffu) | 0x00280009u));
}
void ExpectIndices(unsigned int font, const char *text, const int *indices, int count)
{
    Reset(font, text); DrawRequest(); assert(builds == count);
    for (int i = 0; i < count; ++i)
    {
        assert(events[i].file == 0 && events[i].sprite == indices[i]);
        assert(events[i].width == sprites[0][indices[i]].width);
        assert(events[i].height == sprites[0][indices[i]].height);
        assert(events[i].color == request.color);
    }
    assert((Vm().flags2 & 2) == (font == 4 || font == 5 ? 2u : 0u));
}
void SpriteBinding()
{
    Reset(0, "");
    SceneAnimationVmView &vm = Vm();
    vm.file = files + 1; vm.scriptStart = reinterpret_cast<unsigned char *>(files);
    vm.width = 123; vm.height = 456; vm.flags.value = 0xa5a5a5a5;
    BindAsciiGlyphSprite(&vm, &sprites[1][31]);
    AnimationDrawVmView &view = *reinterpret_cast<AnimationDrawVmView *>(&vm);
    const AnimationSpriteView &s = sprites[1][31];
    assert(vm.sprite == &s && vm.file == files + 1 && vm.scriptStart == reinterpret_cast<unsigned char *>(files));
    assert(vm.width == 123 && vm.height == 456 && vm.flags.value == 0xa5a5a5a5);
    assert(view.corners[0].u == s.u0 && view.corners[2].u == s.u0);
    assert(view.corners[1].u == s.u1 && view.corners[3].u == s.u1);
    assert(view.corners[0].v == s.v0 && view.corners[1].v == s.v0);
    assert(view.corners[2].v == s.v1 && view.corners[3].v == s.v1);
}
void Fonts()
{
    const int ascii[] = {33, 90, 223}, smallGlyphs[] = {131, 188, 321};
    const int numbers[] = {227, 237, 238, 239, 240, 241, 262, 242, 236};
    const int large[] = {243, 253, 254, 255, 256, 257, 252};
    ExpectIndices(0, "Az\xff", ascii, 3); ExpectIndices(1, "Az\xff", smallGlyphs, 3);
    ExpectIndices(2, "0/:-*%$.9", numbers, 9); ExpectIndices(5, "0/:-*%$.9", numbers, 9);
    ExpectIndices(3, "0/.s*,9", large, 7); ExpectIndices(4, "0/.s*,9", large, 7);
    Reset(8, "A."); request.scaleX = 2; DrawRequest();
    assert(builds == 2 && events[0].sprite == 7 && events[1].sprite == 7);
    assert(events[0].position.x == 100 && events[1].position.x == 118 && Vm().position.x == 136);
    assert(Vm().flags2 & 2);
    Reset(1, ""); request.scaleX = 2; DrawRequest();
    assert(!builds && !(Vm().flags2 & 2) && Vm().scaleX == 2);
    Reset(0, ""); request.scaleX = std::numeric_limits<float>::quiet_NaN(); DrawRequest();
    assert(!builds && (Vm().flags2 & 2));
}
void AlignmentAndSpacing()
{
    Reset(2, "1.2"); request.mode = 0; DrawRequest();
    assert(events[0].position.x == 91 && Vm().position.x == 109);
    Reset(5, "1.2"); request.mode = 0; DrawRequest();
    assert(events[0].position.x == 89.5f && Vm().position.x == 107.5f);
    for (unsigned int font = 2; font <= 5; font += 3)
    {
        Reset(font, "1.2"); request.mode = 2; DrawRequest();
        assert(events[0].position.x == 82 && Vm().position.x == 100);
    }
    Reset(3, "1,2"); request.mode = request.alignment = 0; request.scaleY = 2; DrawRequest();
    assert(events[0].position.x == 86 && Vm().position.x == 114);
    assert(events[0].position.y == 200 && events[1].position.y == 203 && events[2].position.y == 200);
    Reset(3, "1,2"); request.mode = 2; DrawRequest();
    assert(events[0].position.x == 72 && Vm().position.x == 100);
    Reset(2, "1\n2"); request.mode = request.alignment = 0; request.scaleY = 2; DrawRequest();
    assert(builds == 2 && events[0].position.x == 89.5f && events[0].position.y == 195);
    assert(events[1].position.x == 100 && events[1].position.y == 215);
    Reset(0, " A\nB"); request.scaleX = 2; request.scaleY = 1.5f; DrawRequest();
    assert(builds == 2 && events[0].position.x == 118 && events[1].position.x == 100);
    assert(events[1].position.y == 221 && Vm().position.x == 118);
    Reset(2, "1. 2"); DrawRequest();
    assert(builds == 3 && events[2].position.x == 115 && Vm().position.x == 122);
    Reset(1, ""); request.alignment = 2; DrawRequest();
    assert(!builds && Vm().position.y == 191);
}
void ShadowAndLiveInputs()
{
    Reset(0, "A"); request.value124 = 1; DrawRequest();
    assert(builds == 2 && events[0].color == 0x7f000000 && events[1].color == 0xffaabbcc);
    assert(events[0].position.x == 102 && events[0].position.y == 202);
    assert(events[1].position.x == 100 && events[1].position.y == 200);
    Reset(0, "A"); request.value124 = 1; request.color = 0x00112233; DrawRequest();
    assert(builds == 2 && !events[0].color && events[1].color == 0x00112233);
    Reset(0, "AB"); request.value124 = 1; mutate = true; DrawRequest();
    assert(builds == 4 && events[0].sprite == 33 && events[1].sprite == 33);
    assert(events[1].position.x == 38 && events[1].position.y == 48 && events[1].color == 0x83abcdef);
    assert(events[2].file == 1 && events[2].sprite == 35 && events[2].color == 0x41000000);
    assert(events[2].position.x == 49 && events[2].position.y == 50);
    assert(events[3].position.x == 47 && events[3].position.y == 48 && Vm().position.x == 56);
    assert(Vm().scaleX == 1 && Vm().position.y == 48 && g_RenderBatch == renderers[2]);
}
void CharacterReloadAfterYStore()
{
    Reset(3, "");
    // Borrowed overlapping physical views exercise the native read boundary.
    // This Y value starts with bytes '/',0. Centering changes them to '^',0;
    // font3 restores Y before selecting the glyph and must reread the byte.
    float originalY = 32.0f + 47.0f / 262144.0f;
    assert(reinterpret_cast<unsigned char *>(&originalY)[0] == '/');
    AsciiQueuedText *overlap = reinterpret_cast<AsciiQueuedText *>(&Vm().position.y);
    memset(overlap, 0, sizeof(*overlap));
    strcpy(overlap->text, "A");
    overlap->position.x = 100; overlap->position.y = originalY; overlap->position.z = 3;
    overlap->scaleX = overlap->scaleY = 1;
    overlap->font = 3; overlap->mode = 1; overlap->alignment = 0;
    overlap->color = 0xffaabbcc;
    DrawAsciiTextRequest(owner, overlap);
    assert(builds == 1 && submits == 1 && events[0].sprite == 253);
    assert(events[0].position.y == originalY);
}
}

// Explicit geometry/submission boundaries. The maintained request and sprite
// setter execute; these examples do not claim the lower renderer is exact.
void __stdcall BuildAnimationVmQuad(AnimationVmView *plain, CameraVector *first,
    CameraVector *second, CameraVector *third, CameraVector *fourth)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(plain);
    assert(vm == &Vm() && builds == submits && builds < 64);
    assert(first == reinterpret_cast<CameraVector *>(&g_AnimationQuad[0].x));
    assert(second == reinterpret_cast<CameraVector *>(&g_AnimationQuad[1].x));
    assert(third == reinterpret_cast<CameraVector *>(&g_AnimationQuad[2].x));
    assert(fourth == reinterpret_cast<CameraVector *>(&g_AnimationQuad[3].x));
    Event &event = events[builds++];
    event.file = event.sprite = -1;
    for (int f = 0; f < 2; ++f) for (int i = 0; i < 512; ++i)
        if (vm->sprite == &sprites[f][i]) { event.file = f; event.sprite = i; }
    assert(event.file >= 0);
    event.color = vm->color; event.flags = vm->flags.value; event.flags2 = vm->flags2;
    event.position = vm->position; event.width = vm->width; event.height = vm->height;
    event.scaleX = vm->scaleX; event.scaleY = vm->scaleY;
    if (mutate && builds == 1)
    {
        g_RenderBatch = renderers[1]; request.color = 0x83abcdef;
        owner->transitionFile = files + 1; owner->digits = 17;
        request.scaleX = 2; request.position.x = 300; request.position.y = 400;
        request.text[1] = 'C';
    }
}
int AnimationVmDrawRendererView::DrawAnimationVm(AnimationVmView *plain, unsigned char flags)
{
    assert(plain == reinterpret_cast<AnimationVmView *>(&Vm()) && flags == 1 && builds == submits + 1);
    assert(this == reinterpret_cast<AnimationVmDrawRendererView *>(g_RenderBatch));
    if (mutate)
    {
        assert(g_RenderBatch == renderers[submits < 2 ? 1 : 2]);
        if (!submits) { Vm().position.x = 40; Vm().position.y = 50; }
        if (submits == 1) g_RenderBatch = renderers[2];
    }
    ++submits;
    return -1;
}
int main()
{
    owner = static_cast<AsciiSceneView *>(calloc(1, sizeof(*owner)));
    assert(owner);
    for (int f = 0; f < 2; ++f)
    {
        files[f].sprites = sprites[f];
        for (int i = 0; i < 512; ++i)
        {
            AnimationSpriteView &sprite = sprites[f][i];
            sprite.u0 = i * .001f; sprite.v0 = i * .002f;
            sprite.u1 = .5f + sprite.u0; sprite.v1 = .5f + sprite.v0;
            sprite.width = 10.0f + f * 1000 + i; sprite.height = 20.0f + f * 1000 + i;
        }
    }
    for (int i = 0; i < 3; ++i)
    {
        renderers[i] = static_cast<RenderBatchView *>(calloc(1, sizeof(RenderBatchView)));
        assert(renderers[i]);
    }
    SpriteBinding(); Fonts(); AlignmentAndSpacing(); ShadowAndLiveInputs();
    CharacterReloadAfterYStore();
    for (int i = 0; i < 3; ++i) free(renderers[i]);
    free(owner);
    return 0;
}
