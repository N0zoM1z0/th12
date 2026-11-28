// Three further physical copies of the paired x87 polar primitive. Each has
// its own native owner and caller family; identical bytes do not merge them.
#include "RecordPolarPairs.hpp"

#define POLAR_PAIR_BODY                                                      \
    __asm mov eax, this                                                      \
    __asm fld angle                                                          \
    __asm fsincos                                                            \
    __asm fmul magnitude                                                     \
    __asm fstp dword ptr [eax]                                               \
    __asm fmul magnitude                                                     \
    __asm fstp dword ptr [eax + 4]

// Called by the record update helper at 00408F00.
void PolarPair004092F0::SetPolar(float angle, float magnitude)
{
    POLAR_PAIR_BODY
}

// Called for a stack direction pair by the record bounds test at 0040C480.
void PolarPair0040D4D0::SetPolar(float angle, float magnitude)
{
    POLAR_PAIR_BODY
}

// Called by the 00438E80 family.
void PolarPair004393D0::SetPolar(float angle, float magnitude)
{
    POLAR_PAIR_BODY
}
