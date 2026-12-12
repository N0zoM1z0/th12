#include "SessionHostDrawing.hpp"
#include "SessionDistortionTimingCode.hpp"
#include "StageSceneObjects.hpp"

namespace
{
__forceinline int WholeSeconds(int encoded)
{
    return ((encoded / 100) % 1000 + 934) % 1000;
}

__forceinline int FractionDigits(int encoded)
{
    return (encoded % 100 + 67) % 100;
}
}

void __stdcall ReadSessionDistortionBestTime(int *seconds, int *hundredths)
{
    const volatile SessionDistortionTimingCodeView *code =
        reinterpret_cast<const volatile SessionDistortionTimingCodeView *>(g_StageDistortionGate);
    const int encoded = code->encoded;
    if (encoded / 100000 - 22 != WholeSeconds(encoded) + FractionDigits(encoded))
    {
        *seconds = 999;
        *hundredths = 99;
    }
    else
    {
        const int current = code->encoded;
        *seconds = WholeSeconds(current);
        *hundredths = FractionDigits(current);
    }
}
