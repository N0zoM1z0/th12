#include "SecondaryQuantizedReferencePosition.hpp"
// Independent variable inputs prevent specialization to one stored position.
// This diagnostic anchor image is never executed.
extern "C" void __stdcall QuantizedReferencePositionProbe(
    const SecondaryQuantizedReferencePosition *first,
    const SecondaryQuantizedReferencePosition *second)
{
    SetQuantizedSecondaryReferencePosition(first);
    SetQuantizedSecondaryReferencePosition(second);
}
