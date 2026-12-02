#include "ReplaySessionPreparation.hpp"
#include <new>

// Actual channel/cursor/position providers with independent logical inputs.
// This diagnostic address-anchor image is never executed.
extern "C" unsigned int __stdcall ReplaySessionPreparationProbe(int operation,
    ReplaySessionView *session,int index,ReplayFrameCursorView *cursor,
    const SecondaryQuantizedReferencePosition *position,ReplayInputChunkView *chunk,
    unsigned short input,unsigned short word2,unsigned short word4,unsigned char sample)
{
    switch(operation)
    {
    case 0:PrepareRuntimeSessionReplay();break;
    case 1:return reinterpret_cast<unsigned int>(session->AllocateInputChunk(index));
    case 2:session->ClearInputChannel(index);break;
    case 3:new(cursor)ReplayFrameCursorView;break;
    case 4:cursor->~ReplayFrameCursorView();break;
    case 5:SetQuantizedSecondaryReferencePosition(position);break;
    case 6:return chunk->Append(input,word2,word4);
    default:return chunk->AppendSample(sample);
    }
    return 0;
}
