#include "SecondaryProgramExtension.hpp"

void __stdcall SetSecondaryHostFlag03C(unsigned int bit)
{
    g_SecondaryMaster->flags = (g_SecondaryMaster->flags & ~1u) | (bit & 1u);
}
