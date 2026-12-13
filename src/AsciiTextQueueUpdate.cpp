#include "AsciiTextQueue.hpp"
#include <string.h>

// The queue's +12C word is a signed remaining-frame counter. Unsigned
// subtraction expresses the native wrapping decrement before its signed test.
void __stdcall AdvanceAsciiTextQueue(AsciiSceneView *self)
{
    AsciiTextQueueFields &queue = *reinterpret_cast<AsciiTextQueueFields *>(self);
    int kept = 0;
    int index = 0;
    AsciiQueuedText *begin = queue.requests;
    if (index < queue.count)
    {
        AsciiQueuedText *destination = begin;
        // The native loop walks the lifetime lane and complete records independently.
        unsigned char *lifetime = reinterpret_cast<unsigned char *>(begin) + offsetof(AsciiQueuedText, value12c);
        AsciiQueuedText *request = begin;
        do
        {
            if (static_cast<int>(--*reinterpret_cast<unsigned int *>(lifetime)) >= 0)
            {
                if (kept != index)
                    memcpy(destination, request, sizeof(*request));
                ++kept;
                ++destination;
            }
            ++index;
            ++request;
            lifetime += sizeof(*request);
        }
        while (index < queue.count);
    }
    queue.count = kept;
}
