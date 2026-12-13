#include "RuntimeCameraReset.hpp"
#include "StageSceneDrawing.hpp"
#include <assert.h>
#include <string.h>

MainRuntimeView g_MainRuntime;

namespace
{
void Word(unsigned char *bytes, unsigned int offset, unsigned int value)
{
    memcpy(bytes + offset, &value, sizeof(value));
}
void Float(unsigned char *bytes, unsigned int offset, float value)
{
    memcpy(bytes + offset, &value, sizeof(value));
}
void ExpectedCamera(unsigned char *bytes, int index)
{
    for (unsigned int i = 0; i < 0x24; i += 4)
        Float(bytes, i, i == 0x08 && index == 2 ? 1000.0f :
            i == 0x1c ? 1.0f : 0.0f);
    for (unsigned int i = 0x3c; i < 0x48; i += 4)
        Float(bytes, i, 0.0f);
    Float(bytes, 0x48, 0.5235987901687622f);
    Word(bytes, 0xcc, 0);
    Word(bytes, 0xd0, 0);
    Word(bytes, 0xd4, 640);
    Word(bytes, 0xd8, 480);
    Float(bytes, 0xdc, 0.0f);
    Float(bytes, 0xe0, 1.0f);
    Word(bytes, 0xe4, index == 1 ? 1 : 0);
}
void Check(unsigned char fill, unsigned int flags)
{
    memset(&g_MainRuntime, fill, sizeof(g_MainRuntime));
    g_MainRuntime.flags = flags;
    MainRuntimeView expected = g_MainRuntime;
    for (int i = 0; i < 3; ++i)
        ExpectedCamera(reinterpret_cast<unsigned char *>(&expected) + 0x204 + i * 0x118, i);
    ResetRuntimeCameras();
    assert(!memcmp(&g_MainRuntime, &expected, sizeof(expected)));
    ResetRuntimeCameras();
    assert(!memcmp(&g_MainRuntime, &expected, sizeof(expected)));
}
}

int main()
{
    Check(0xa5, 0x4000);
    Check(0x6b, 0);
    return 0;
}
