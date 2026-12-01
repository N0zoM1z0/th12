// The target publishes Seek through two vtables. Preserve its callable member
// address rather than specializing it to a single direct diagnostic caller.
#include "PbgMemoryFile.hpp"
typedef unsigned char (PbgMemoryFileView::*MemorySeekMember)(int, unsigned int);
extern "C" MemorySeekMember __stdcall PbgMemorySeekAddress()
{
    return &PbgMemoryFileView::Seek;
}
