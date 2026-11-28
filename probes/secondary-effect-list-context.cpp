#include "SecondaryEffectList.hpp"

extern "C" void __stdcall SecondaryEffectListProbe(
    SecondaryEffectNodeView *head,SecondaryEffectNodeView *node)
{
    AppendSecondaryEffectNode(head,node);
}
