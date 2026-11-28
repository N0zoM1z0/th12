#include "AsciiSceneLifetime.hpp"
#include "AnimationVmEvents.hpp"

// Clears the ASCII scene's transition VM; called by the session pause path
// (004227C0) and the title scene (0043F760).
void __cdecl ReleaseAsciiTransition()
{
    AsciiSceneView *ascii = g_AsciiScene;
    SignalSecondaryAnimationEvent(AnimationVmId(ascii->transitionVmId), 1);
    ascii->transitionVmId = 0;
}
