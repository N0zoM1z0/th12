#include "AnimationVmScriptLookup.hpp"

// Independent script, mutable ID and renderer inputs; diagnostic image only.
extern "C" unsigned int __stdcall AnimationVmScriptLookupProbe(unsigned int *id,
    int script,RenderBatchView *renderer,int operation)
{
    if(operation==0) return FindSecondaryAnimationByScript(id,script).value;
    return reinterpret_cast<unsigned int>(FindAnimationVmById(renderer,AnimationVmId(*id)));
}
