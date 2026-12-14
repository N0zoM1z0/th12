# Independent replay timestamp conversion

The 10-byte owner at 0043C900 forwards a pointer to the native 64-bit CRT
local-time conversion at 0046D8E4 and returns its result unchanged. Both
adjacent INT3 boundaries, the call operand and complete return extent were
reviewed. Executable E8/E9 windows contain no entry or interior references.
The one raw absolute DWORD coincidence, 4A4191, overlaps the aligned float
402.0 at 4A4190 and the next float 394.0 at 4A4194; it is not an aligned
pointer cell. Original standalone callers, nominal declaration and provenance
remain indeterminate; the CRT conversion is not reimplemented.

The natural C++ wrapper uses the actual `_localtime64` declaration and the
ordinary LTCG caller. The separate real-CRT source fixture covers representative
64-bit timestamps including values above the 32-bit range, input preservation,
calendar-field equivalence and negative-time rejection.

The selected cold pinned VC9 primary PE/MAP/PDB contribution is 10/10;
the complete native relative call field is bound and strict comparison
reports zero differences. All seven valid timestamps and one negative
case pass in the real CRT fixture. The comparison executable is not run.

    scripts/repo-python scripts/build-match-unit.py --unit get-replay-local-time
    scripts/repo-python scripts/compare-linked-function.py --unit get-replay-local-time
    scripts/repo-python scripts/test-replay-local-time.py
