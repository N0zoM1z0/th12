#include "PbgMemoryFile.hpp"

unsigned char PbgMemoryFileView::Seek(int offset, unsigned int origin)
{
    switch (origin)
    {
    case 0:
        if (offset >= 0 && static_cast<unsigned int>(offset) < length)
        {
            cursor = buffer + offset;
            return 1;
        }
        return 0;
    case 1:
        if (buffer + length - cursor > offset)
        {
            cursor += offset;
            return 1;
        }
        return 0;
    case 2:
        if (offset > 0) return 0;
        {
            // Native NEG wraps even for INT_MIN; compare its unsigned bits.
            unsigned int magnitude = offset < 0 ?
                0u - static_cast<unsigned int>(offset) : static_cast<unsigned int>(offset);
            if (magnitude >= length) return 0;
        }
        cursor = buffer + length + offset;
        return 1;
    default:
        return 0;
    }
}
