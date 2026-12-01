#include "TitleSceneLifetime.hpp"

int __fastcall TitleSceneUpdateCallback(void *);
int __fastcall TitleSceneDrawCallback(void *);
// Variable contexts retain the actual chain-thunk inputs. This diagnostic
// address-anchor image must never be executed as a game.
extern "C" int __stdcall TitleSceneDispatchProbe(TitleSceneView *first,
    TitleSceneView *second, int kind)
{
    if (kind) return TitleSceneUpdateCallback(first);
    return TitleSceneDrawCallback(first) + TitleSceneDrawCallback(second);
}
