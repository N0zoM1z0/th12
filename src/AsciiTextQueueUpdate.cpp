#include "AsciiTextQueue.hpp"
#include <string.h>

// The queue's +12C word is a signed remaining-frame counter. Unsigned
// subtraction expresses the native wrapping decrement before its signed test.
void __stdcall AdvanceAsciiTextQueue(AsciiSceneView *self)
{
    AsciiTextQueueFields &queue = *reinterpret_cast<AsciiTextQueueFields *>(self);
    int kept = 0;
    for (int index = 0; index < queue.count; ++index)
    {
        AsciiQueuedText &request = queue.requests[index];
        if (static_cast<int>(--request.value12c) >= 0)
        {
            if (kept != index)
                memcpy(&queue.requests[kept], &request, sizeof(request));
            ++kept;
        }
    }
    queue.count = kept;
}
