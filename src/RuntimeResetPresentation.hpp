#pragma once
#include <windows.h>
#include <d3d9.h>

// The caller saves the previous presentation and captures the low option
// byte after GetWindowRect before switching to fullscreen.
__forceinline void PrepareFullscreenResetPresentation(D3DPRESENT_PARAMETERS &parameters,
    unsigned char liveOptions, unsigned char colorDepth)
{
    const unsigned int interval = (liveOptions & 0x10) ?
        D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
    const D3DFORMAT format = colorDepth ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
    parameters.FullScreen_RefreshRateInHz = 60;
    parameters.PresentationInterval = interval;
    parameters.Windowed = FALSE;
    parameters.BackBufferFormat = format;
}

// The windowed transition uses the option snapshot captured immediately
// after TestCooperativeLevel, before either reset branch is entered.
__forceinline void PrepareWindowedResetPresentation(D3DPRESENT_PARAMETERS &parameters,
    const D3DDISPLAYMODE &mode, unsigned char options)
{
    parameters.BackBufferFormat = mode.Format;
    parameters.FullScreen_RefreshRateInHz = 0;
    if (options & 0x10)
        parameters.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
    else
        parameters.PresentationInterval = mode.RefreshRate == 60 ?
            D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE;
    parameters.Windowed = TRUE;
}
