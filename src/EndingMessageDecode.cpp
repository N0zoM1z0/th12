#include "EndingSceneCreation.hpp"

extern char g_EndingDecodedText[];

char *__stdcall DecodeEndingMessage(const unsigned char *encoded)
{
    unsigned char key = 0x77;
    unsigned char step = 7;
    char *output = g_EndingDecodedText;
    unsigned char value;
    do
    {
        value = *encoded ^ key;
        key += step;
        *output++ = static_cast<char>(value);
        ++encoded;
        step += 0x10;
    } while (value);
    return g_EndingDecodedText;
}
