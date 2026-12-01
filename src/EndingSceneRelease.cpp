#include "EndingSceneLifetime.hpp"

void __cdecl ReleaseEndingScene()
{
    EndingSceneView *scene = g_EndingScene;
    if (scene) delete scene;
}
