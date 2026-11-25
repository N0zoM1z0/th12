#include "SecondaryScriptCore.hpp"
#include <string.h>

namespace
{
__forceinline int Add(int left, int right)
{
    return static_cast<int>(static_cast<unsigned int>(left) + right);
}
}

int __stdcall PushSecondaryValue(SecondaryStack *self, char type, const void *value)
{
    if (Add(self->top, 4) >= 4096)
        return -1;
    if (type)
    {
        self->data[self->top] = type;
        self->top = Add(self->top, 4);
    }
    memcpy(self->data + self->top, value, sizeof(unsigned int));
    self->top = Add(self->top, 4);
    return 0;
}

int __stdcall PopSecondaryValue(SecondaryStack *self, char requested, void *output)
{
    if (self->top - 4 < 0)
        return -1;
    self->top -= 4;
    SecondaryValue *value = static_cast<SecondaryValue *>(output);
    value->bits = *reinterpret_cast<unsigned int *>(self->data + self->top);
    if (requested)
    {
        self->top -= 4;
        char type = static_cast<char>(self->data[self->top]);
        if (type != 'f')
        {
            if (type == 'i' && requested == 'f')
                value->real = static_cast<float>(value->integer);
        }
        else if (requested == 'i')
            value->integer = static_cast<int>(value->real);
    }
    return 0;
}
