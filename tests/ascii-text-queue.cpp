#include "AsciiTextQueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void __stdcall AdvanceAsciiTextQueue(AsciiSceneView *self);

// Physical input storage only; no scene constructor or native frame is run.
struct Fixture
{
    unsigned char *storage;
    AsciiSceneView *scene;
    AsciiTextQueueFields *queue;
    Fixture()
    {
        storage = static_cast<unsigned char *>(malloc(sizeof(AsciiSceneView) + 32));
        assert(storage);
        memset(storage, 0xa5, sizeof(AsciiSceneView) + 32);
        scene = reinterpret_cast<AsciiSceneView *>(storage + 16);
        queue = reinterpret_cast<AsciiTextQueueFields *>(scene);
        queue->count = 0;
        scene->selectedIndex = 0x12345678;
        scene->scaleX = 1.5f; scene->scaleY = -2.5f;
        scene->unknown18f8c = 0x98765432;
        unsigned int values[] = {11, 12, 13, 14};
        memcpy(scene->unknown18f94, values, sizeof(values));
        scene->mode = 15; scene->alignment = 16;
    }
    ~Fixture()
    {
        for (int i = 0; i != 16; ++i)
            assert(storage[i] == 0xa5 && storage[16 + sizeof(AsciiSceneView) + i] == 0xa5);
        free(storage);
    }
};

static void TestQueueAdvance(AsciiSceneView *scene, AsciiTextQueueFields *queue)
{
    // Keep the complete record, not just the rendered fields. Include a
    // negative zero, NaN payload, the wrapping minimum counter and stale tail.
    AsciiQueuedText before[6];
    const unsigned int lifetimes[] = {2, 0, 1, 0xffffffffu, 0x80000000u, 0};
    for (int i = 0; i < 6; ++i)
    {
        memset(&queue->requests[i], 0x20 + i, sizeof(AsciiQueuedText));
        queue->requests[i].value12c = lifetimes[i];
        const unsigned int bits[] = {0x80000000u, 0x7fa12345u, 0x3f800000u};
        memcpy(&queue->requests[i].position, bits, sizeof(bits));
        memcpy(&before[i], &queue->requests[i], sizeof(before[i]));
        --before[i].value12c;
    }
    queue->count = 6;
    unsigned int selected = scene->selectedIndex;
    AdvanceAsciiTextQueue(scene);
    assert(queue->count == 3 && scene->selectedIndex == selected);
    assert(!memcmp(&queue->requests[0], &before[0], sizeof(AsciiQueuedText)));
    assert(!memcmp(&queue->requests[1], &before[2], sizeof(AsciiQueuedText)));
    assert(!memcmp(&queue->requests[2], &before[4], sizeof(AsciiQueuedText)));
    for (int i = 3; i < 6; ++i)
        assert(!memcmp(&queue->requests[i], &before[i], sizeof(AsciiQueuedText)));
    // No reads or writes of records are required for an empty/negative count.
    AsciiQueuedText saved = queue->requests[0];
    queue->count = -1;
    AdvanceAsciiTextQueue(scene);
    assert(queue->count == 0 && !memcmp(&queue->requests[0], &saved, sizeof(saved)));
    AdvanceAsciiTextQueue(scene);
    assert(queue->count == 0 && !memcmp(&queue->requests[0], &saved, sizeof(saved)));
}

int main()
{
    _set_abort_behavior(0, _CALL_REPORTFAULT);
    _set_printf_count_output(1);
    Fixture fixture;
    AsciiSceneView *scene = fixture.scene;
    AsciiTextQueueFields *queue = fixture.queue;
    unsigned int bits[3] = {0x80000000, 0x7fc12345, 0x3f800000};
    CameraVector position; memcpy(&position, bits, sizeof(position));
    scene->QueueText(&position, "\x82\xa0 \t");
    const AsciiQueuedText &first = queue->requests[0];
    assert(queue->count == 1 && !strcmp(first.text, "\x82\xa0 \t"));
    assert(!memcmp(&first.position, &position, sizeof(position)));
    assert(first.color == 0x12345678 && first.flags == 0x98765432);
    assert(first.scaleX == 1.5f && first.scaleY == -2.5f);
    assert(first.font == 12 && first.value124 == 11 && first.value128 == 13 && first.value12c == 14);
    assert(first.mode == 15 && first.alignment == 16 && first.untouched118 == 0xa5a5a5a5);
    assert(static_cast<unsigned char>(first.text[5]) == 0xa5);

    scene->QueueTextFormat(&position, "%d %s %.2f", -27, "bytes", 1.25);
    assert(queue->count == 2 && !strcmp(queue->requests[1].text, "-27 bytes 1.25"));
    scene->QueueTextFormat(&position, "");
    assert(queue->count == 3 && !queue->requests[2].text[0]);

    // Formatting side effects happen before the queue selects its current slot.
    queue->count = 0;
    scene->QueueTextFormat(&position, "abc%n", &queue->count);
    assert(queue->count == 4 && !strcmp(queue->requests[3].text, "abc"));
    scene->QueueTextFormat(&position, "x%n", &scene->selectedIndex);
    assert(queue->requests[4].color == 1);

    char last[256]; memset(last, 'q', 255); last[255] = 0;
    queue->count = 319;
    scene->QueueText(&position, last);
    assert(queue->count == 320 && !memcmp(queue->requests[319].text, last, sizeof(last)));
    assert(queue->requests[319].untouched118 == 0xa5a5a5a5);
    unsigned char *snapshot = static_cast<unsigned char *>(malloc(sizeof(AsciiSceneView)));
    assert(snapshot); memcpy(snapshot, scene, sizeof(AsciiSceneView));
    scene->QueueText(&position, "rejected");
    assert(!memcmp(snapshot, scene, sizeof(AsciiSceneView)));

    // A full queue still runs the real formatter before QueueText rejects it.
    scene->QueueTextFormat(&position, "full%n", &scene->selectedIndex);
    reinterpret_cast<AsciiSceneView *>(snapshot)->selectedIndex = 4;
    assert(queue->count == 320 && !memcmp(snapshot, scene, sizeof(AsciiSceneView)));
    free(snapshot);
    TestQueueAdvance(scene, queue);
    puts("ASCII queue and real-CRT format ordering passed");
    return 0;
}
