#include "RuntimeResetPresentation.hpp"
#include <assert.h>
#include <stdio.h>
#include <string.h>

namespace
{
struct GuardedPresentation
{
    DWORD before;
    D3DPRESENT_PARAMETERS parameters;
    DWORD after;
};

void CheckFullscreen(unsigned char options, unsigned char colorDepth)
{
    GuardedPresentation actual, expected;
    memset(&actual, 0xa5, sizeof(actual));
    memcpy(&expected, &actual, sizeof(actual));
    expected.parameters.FullScreen_RefreshRateInHz = 60;
    expected.parameters.PresentationInterval = (options & 0x10) ?
        D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
    expected.parameters.Windowed = FALSE;
    expected.parameters.BackBufferFormat = colorDepth ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
    PrepareFullscreenResetPresentation(actual.parameters, options, colorDepth);
    assert(!memcmp(&actual, &expected, sizeof(actual)));
}

void CheckWindowed(unsigned char options, UINT refreshRate, D3DFORMAT format)
{
    GuardedPresentation actual, expected;
    D3DDISPLAYMODE mode, saved;
    memset(&actual, 0x5a, sizeof(actual));
    memset(&mode, 0xa5, sizeof(mode));
    mode.RefreshRate = refreshRate;
    mode.Format = format;
    memcpy(&saved, &mode, sizeof(mode));
    memcpy(&expected, &actual, sizeof(actual));
    expected.parameters.BackBufferFormat = format;
    expected.parameters.FullScreen_RefreshRateInHz = 0;
    expected.parameters.PresentationInterval = (options & 0x10) || refreshRate != 60 ?
        D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
    expected.parameters.Windowed = TRUE;
    PrepareWindowedResetPresentation(actual.parameters, mode, options);
    assert(!memcmp(&actual, &expected, sizeof(actual)));
    assert(!memcmp(&mode, &saved, sizeof(mode)));
}
}

int main()
{
    const unsigned char options[] = {0, 2, 4, 8, 0x10, 0x12, 0x80, 0xff};
    const unsigned char depths[] = {0, 1, 2, 255};
    const UINT rates[] = {0, 59, 60, 61, 120, 0xffffffffu};
    const D3DFORMAT formats[] = {D3DFMT_R5G6B5, D3DFMT_X8R8G8B8};
    unsigned int cases = 0;
    for (unsigned int i = 0; i < sizeof(options)/sizeof(*options); ++i)
    {
        for (unsigned int j = 0; j < sizeof(depths)/sizeof(*depths); ++j)
        {
            CheckFullscreen(options[i], depths[j]);
            ++cases;
        }
        for (unsigned int j = 0; j < sizeof(rates)/sizeof(*rates); ++j)
            for (unsigned int k = 0; k < sizeof(formats)/sizeof(*formats); ++k)
            {
                CheckWindowed(options[i], rates[j], formats[k]);
                ++cases;
            }
    }
    printf("Runtime reset presentation passed (%u cases)\n", cases);
    return 0;
}
