#include "AsciiTextDrawing.hpp"
#include "AsciiGroupedNumber.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

AsciiSceneView *g_AsciiScene;
extern const char g_AsciiNumberFormat[] = "%d";
extern const char g_AsciiThousandsFormat[] = "%d,%.3d";
extern const char g_AsciiMillionsFormat[] = "%d,%.3d,%.3d";

namespace
{
struct Snapshot
{
    char text[256];
    CameraVector position;
    unsigned int color, scaleX, scaleY, flags, font, shadow, pass, value12c;
    int mode, alignment;
} snapshots[8];
AsciiSceneView *scene;
int draws;
bool nest;
unsigned int Bits(const float &value)
{
    unsigned int bits; memcpy(&bits, &value, sizeof(bits)); return bits;
}
void Defaults()
{
    memset(scene, 0xa5, sizeof(*scene));
    scene->selectedIndex = 0x12345678;
    scene->scaleX = 1.5f; scene->scaleY = -2.5f;
    scene->unknown18f8c = 0x98765432;
    unsigned int values[] = {11, 12, 13, 14};
    memcpy(scene->unknown18f94, values, sizeof(values));
    scene->mode = 15; scene->alignment = 16;
    reinterpret_cast<AsciiTextQueueFields *>(scene)->count = 320;
    draws = 0; nest = false;
}
void CheckOptions(const Snapshot &s)
{
    assert(s.color == 0x12345678 && s.scaleX == 0x3fc00000 && s.scaleY == 0xc0200000);
    assert(s.flags == 0x98765432 && s.font == 12 && s.shadow == 11 && s.pass == 13 && s.value12c == 14);
    assert(s.mode == 15 && s.alignment == 16);
}
}

// Explicit request boundary: inspect only initialized fields while the stack
// request is alive. The actual formatter and CRT execute; the renderer is a
// fixture here. No value is inferred for the untouched request+118 word.
void __stdcall DrawAsciiTextRequest(AsciiSceneView *owner, AsciiQueuedText *request)
{
    assert(owner == scene && draws < 8);
    AsciiTextQueueFields *queue = reinterpret_cast<AsciiTextQueueFields *>(scene);
    size_t address = reinterpret_cast<size_t>(request);
    assert(address < reinterpret_cast<size_t>(queue->requests) ||
        address >= reinterpret_cast<size_t>(queue->requests + 320));
    Snapshot &s = snapshots[draws++];
    strcpy(s.text, request->text); memcpy(&s.position, &request->position, sizeof(s.position));
    s.color = request->color; s.scaleX = Bits(request->scaleX); s.scaleY = Bits(request->scaleY);
    s.flags = request->flags; s.font = request->font; s.shadow = request->value124;
    s.pass = request->value128; s.value12c = request->value12c;
    s.mode = request->mode; s.alignment = request->alignment;
    if (nest)
    {
        nest = false;
        scene->selectedIndex = 29;
        reinterpret_cast<unsigned int *>(scene->unknown18f94)[1] = 5;
        CameraVector inner = {7, 8, 9};
        scene->DrawTextFormat(&inner, "inner %d", 42);
        assert(draws == 2 && !strcmp(request->text, "outer"));
        assert(request->color == 0x12345678 && request->font == 12);
        assert(request->position.x == 1 && request->position.y == 2 && request->position.z == 3);
    }
}

int main()
{
    _set_abort_behavior(0, _CALL_REPORTFAULT);
    _set_printf_count_output(1);
    unsigned char *storage = static_cast<unsigned char *>(malloc(sizeof(AsciiSceneView) + 32));
    unsigned char *saved = static_cast<unsigned char *>(malloc(sizeof(AsciiSceneView)));
    assert(storage && saved); memset(storage, 0xa5, sizeof(AsciiSceneView) + 32);
    scene = reinterpret_cast<AsciiSceneView *>(storage + 16);
    Defaults(); memcpy(saved, scene, sizeof(*scene));
    unsigned int raw[] = {0x80000000, 0x7fc12345, 0x3f800000};
    CameraVector position; memcpy(&position, raw, sizeof(position));
    scene->DrawTextFormat(&position, "%d %s %.2f", -27, "\x82\xa0", 1.25);
    assert(draws == 1 && !strcmp(snapshots[0].text, "-27 \x82\xa0 1.25"));
    assert(!memcmp(&snapshots[0].position, raw, sizeof(raw))); CheckOptions(snapshots[0]);
    assert(!memcmp(saved, scene, sizeof(*scene)));

    scene->DrawTextFormat(&position, "");
    assert(draws == 2 && !snapshots[1].text[0]); CheckOptions(snapshots[1]);
    char last[256]; memset(last, 'q', 255); last[255] = 0;
    scene->DrawTextFormat(&position, "%s", last);
    assert(draws == 3 && !memcmp(snapshots[2].text, last, sizeof(last)));
    assert(!memcmp(saved, scene, sizeof(*scene)));
    reinterpret_cast<AsciiTextQueueFields *>(scene)->count = -1;
    scene->DrawTextFormat(&position, "negative queue count");
    assert(draws == 4 && reinterpret_cast<AsciiTextQueueFields *>(scene)->count == -1);

    // The real formatter can alter live options and position before stamping.
    Defaults();
    scene->DrawTextFormat(&position, "abc%n", &scene->selectedIndex);
    assert(draws == 1 && snapshots[0].color == 3);
    scene->DrawTextFormat(&position, "four%n", reinterpret_cast<int *>(&scene->unknown18f8c));
    assert(draws == 2 && snapshots[1].flags == 4);
    scene->DrawTextFormat(&position, "12345%n", reinterpret_cast<int *>(scene->unknown18f94) + 1);
    assert(draws == 3 && snapshots[2].font == 5);
    scene->DrawTextFormat(&position, "xy%n", reinterpret_cast<int *>(&position.y));
    assert(draws == 4 && Bits(snapshots[3].position.y) == 2);
    scene->DrawTextFormat(&position, "abc%n", reinterpret_cast<int *>(&scene->scaleX));
    assert(draws == 5 && snapshots[4].scaleX == 3);

    Defaults(); nest = true;
    position.x = 1; position.y = 2; position.z = 3;
    scene->DrawTextFormat(&position, "outer");
    assert(draws == 2 && !strcmp(snapshots[1].text, "inner 42"));
    assert(snapshots[1].font == 5 && snapshots[1].color == 29);
    assert(snapshots[1].position.x == 7 && snapshots[1].position.y == 8 && snapshots[1].position.z == 9);
    CheckOptions(snapshots[0]);

    // The grouped owner uses signed thresholds, then the actual immediate
    // formatter. The native >=1e9 path has no initialized text: do not run it.
    const int numbers[] = {-2147483647 - 1, -1000, -1, 0, 999, 1000,
        1001, 999999, 1000000, 1001001, 123456789, 999999999};
    const char *expected[] = {"-2147483648", "-1000", "-1", "0", "999", "1,000",
        "1,001", "999,999", "1,000,000", "1,001,001", "123,456,789", "999,999,999"};
    g_AsciiScene = scene;
    for (unsigned int n = 0; n != sizeof(numbers) / sizeof(numbers[0]); ++n)
    {
        Defaults(); memcpy(saved, scene, sizeof(*scene));
        DrawGroupedAsciiNumber(numbers[n], &position);
        assert(draws == 1 && !strcmp(snapshots[0].text, expected[n]));
        assert(!memcmp(&snapshots[0].position, &position, sizeof(position)));
        CheckOptions(snapshots[0]);
        assert(!memcmp(saved, scene, sizeof(*scene)));
    }
    for (int i = 0; i != 16; ++i)
        assert(storage[i] == 0xa5 && storage[16 + sizeof(AsciiSceneView) + i] == 0xa5);
    free(saved); free(storage);
    puts("ASCII immediate formatter and grouped-number source examples passed");
    return 0;
}
