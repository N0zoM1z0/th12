#include "TitleSceneLifetime.hpp"

int __stdcall UpdateTitleScene(TitleSceneView *);
int __stdcall DrawTitleState8(TitleSceneView *);
void __stdcall DrawTitleState10(TitleSceneView *);
int __stdcall DrawTitleState11(TitleSceneView *);
void __stdcall DrawTitleState14(TitleSceneView *);
void __stdcall DrawTitleState15(TitleSceneView *);

namespace
{
struct TitleSceneDispatchFields
{
    unsigned char unknown000[0x1c];
    int state;
};
typedef char TitleDispatchStateOffset[(
    offsetof(TitleSceneDispatchFields, state) == 0x1c) ? 1 : -1];
}

int __stdcall DrawTitleScene(TitleSceneView *scene)
{
    switch (reinterpret_cast<TitleSceneDispatchFields *>(scene)->state)
    {
    case 8: DrawTitleState8(scene); break;
    case 10: DrawTitleState10(scene); break;
    case 11: DrawTitleState11(scene); break;
    case 14: DrawTitleState14(scene); break;
    case 15: DrawTitleState15(scene); break;
    }
    return 1;
}

int __fastcall TitleSceneUpdateCallback(void *context)
{
    return UpdateTitleScene(static_cast<TitleSceneView *>(context));
}

int __fastcall TitleSceneDrawCallback(void *context)
{
    return DrawTitleScene(static_cast<TitleSceneView *>(context));
}
