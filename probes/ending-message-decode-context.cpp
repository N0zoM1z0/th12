#include "EndingSceneCreation.hpp"
extern "C" char *__stdcall EndingMessageDecodeProbe(const unsigned char *text)
{
    return DecodeEndingMessage(text);
}
