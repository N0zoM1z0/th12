#include "AnimationStripTexture.hpp"

int __stdcall FillAnimationStripAlongU(AnimationDrawVmView *vm, RenderVertex *vertices, int count)
{
    if (count < 3) return -1;
    float start = vm->offsetU + vm->corners[2].v;
    float side = vm->corners[0].u + vm->offsetV;
    float span = vm->corners[2].v - vm->corners[0].v;
    float step = span / ((count + 1) / 2 - 1);
    float coordinate = start;
    for (int i = 0; i < count; i += 2)
    {
        vertices[i].u = coordinate;
        vertices[i].v = side;
        vertices[i].color = vm->color.value;
        vertices[i].rhw = 1.0f;
        coordinate -= step;
    }
    side = vm->corners[1].u + vm->offsetV;
    coordinate = start;
    for (int i = 1; i < count; i += 2)
    {
        vertices[i].u = coordinate;
        vertices[i].v = side;
        vertices[i].color = vm->color.value;
        vertices[i].rhw = 1.0f;
        coordinate -= step;
    }
    return 0;
}

int __stdcall FillAnimationStripAlongV(AnimationDrawVmView *vm, RenderVertex *vertices, int count)
{
    if (count < 3) return -1;
    float start = vm->offsetV + vm->corners[2].v;
    float side = vm->corners[0].u + vm->offsetU;
    float span = vm->corners[2].v - vm->corners[0].v;
    float step = span / ((count + 1) / 2 - 1);
    float coordinate = start;
    for (int i = 0; i < count; i += 2)
    {
        vertices[i].v = coordinate;
        vertices[i].u = side;
        vertices[i].color = vm->color.value;
        vertices[i].rhw = 1.0f;
        coordinate -= step;
    }
    side = vm->corners[1].u + vm->offsetU;
    coordinate = start;
    for (int i = 1; i < count; i += 2)
    {
        vertices[i].v = coordinate;
        vertices[i].u = side;
        vertices[i].color = vm->color.value;
        vertices[i].rhw = 1.0f;
        coordinate -= step;
    }
    return 0;
}
