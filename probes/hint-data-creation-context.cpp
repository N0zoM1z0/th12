#include "HintDataCreation.hpp"

extern "C" HintDataView *__stdcall HintDataCreationProbe(HintOwnerView *owner,
    const CameraVector *position, const char *text)
{
    return CreateRecordedHint(owner, position, text);
}
