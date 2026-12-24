#include "MusicWaveRequest.hpp"

int __stdcall PlaySessionMusic(int track, int index);

// Other scenes queue music with their own arguments, so the page units must
// not let the linker fold this page's constants into these services.
extern "C" __declspec(dllexport) int __stdcall TitleMusicProgramContext(int operation,
    int track, int index, const char *filename)
{
    if (operation)
        return QueueMusicWaveRequest(track, filename);
    return PlaySessionMusic(track, index);
}
