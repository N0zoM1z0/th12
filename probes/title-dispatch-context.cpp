#include "TitleSceneLifetime.hpp"

int __stdcall UpdateTitleScene(TitleSceneView *);

// The title dispatcher is the native caller of the page handlers. Linking it
// with the service bodies it calls lets the linker choose each handler's
// register convention from the same caller as the original program.
extern "C" __declspec(dllexport) int __stdcall TitleDispatchContext(TitleSceneView *scene)
{
    return UpdateTitleScene(scene);
}
