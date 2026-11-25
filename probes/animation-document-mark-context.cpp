#include "AnimationDocument.hpp"

extern "C" void __stdcall AnimationDocumentMarkProbe(
    RenderBatchView *renderer, AnimationFileView *file)
{
    MarkMenuFileAnimations(renderer, file);
}
