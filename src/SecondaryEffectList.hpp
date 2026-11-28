#pragma once
#include <stddef.h>

struct StageScriptMesh;

// Observed retained 20h effect record. The list head shares only the first
// three fields; this declaration does not establish the containing allocation.
struct SecondaryEffectNodeView
{
    unsigned int unknown000;
    SecondaryEffectNodeView *next,*previous;
    unsigned int unknown00c,unknown010;
    StageScriptMesh *mesh;
    void *update,*draw;
};
typedef char SecondaryEffectNodeLayout[(
    offsetof(SecondaryEffectNodeView,next)==4 &&
    offsetof(SecondaryEffectNodeView,previous)==8 &&
    offsetof(SecondaryEffectNodeView,mesh)==0x14 &&
    sizeof(SecondaryEffectNodeView)==0x20)?1:-1];

void __stdcall AppendSecondaryEffectNode(SecondaryEffectNodeView *head,SecondaryEffectNodeView *node);
