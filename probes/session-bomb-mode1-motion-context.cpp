#include "SessionBombMode1Records.hpp"
#include "AnimationVmBindings.hpp"
// Preserve the real variable renderer input of the shared ID lookup.
extern "C" int __stdcall SessionBombMode1MotionProbe(SessionBombMode1Record *record,
    RenderBatchView *renderer, AnimationVmId id, int mode)
{
    if(mode) return reinterpret_cast<int>(FindAnimationVmById(renderer,id));
    return UpdateSessionBombMode1Record(record);
}
