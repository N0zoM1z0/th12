#pragma once

struct SecondaryQuantizedReferencePosition
{
    int x, y;
};
void __stdcall SetQuantizedSecondaryReferencePosition(const SecondaryQuantizedReferencePosition *position);
