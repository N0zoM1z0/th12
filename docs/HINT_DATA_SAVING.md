# Hint text persistence

The complete native owner424CC0/2470 is recovered in HintDataSaving.cpp.
It allocates a 1000h formatting buffer, attempts to make the hint directory,
and opens hint/hint_auto.txt through the actual shared-file write service.
The header retains all CP932 bytes, current local time and the literal
`Version = 0.0` line, not a colon. It writes the header through the actual
WriteSharedFile owner.

Traverse the eight secondary sentinel banks, capturing each next link before
processing. Skip records with remain0. On the first saved record of a stage,
write its header; emit Tips, positive Remain, Text, truncated integer Pos,
Count, Base, Align, Time, Alpha, RGB, one-decimal Scale and End, in order.
For negative remain the unchanged Tips line is written twice, an observed
native behavior rather than an invented omission. Keyword reversal is a
linear scan of the actual 61/3 tables with null fallback. Stop after 255
written records per stage, and emit StageEnd only for nonempty output.

The record loop expands the actual shared-file contract: length without NUL,
write only for a valid handle, close and release the file lock on a short
write. Return values are ignored, and the original handle value is retained
even after closing; no invented early failure or handle reset is introduced.
Final close/unlock, free and return0 occur even after open failure.

Selected pinned VC9 cold build produced a complete2454/native2470-byte
primary PE/MAP/PDB owner. All200 native external fields are present and all
200 candidate fields bind to their actual source symbols, including literal
byte-matched CP932 strings, table member addends, CRT and Win32 calls.
Shifted-field diagnostic has1889 differing positions; strict extent rejects
the complete candidate. No exact credit, artificial padding or assembly.
Nominal original declaration, codegen layout and whole-game equivalence
remain open.


The focused full-lifecycle fixture exercises the real writer on deletion in
mode2, using isolated synthetic auto/user input files and a real locked
shared handle. Checks cover the timestamp/version header, positive and
negative Remain, truncated signed position, all output fields, the omitted
user-only and zero-remain records, 255-record cap, nonempty StageEnd
markers, no NUL written, and balanced critical depths. The original closed
handle value is explicitly checked before the fixture resets it. See
HINT_DISPLAY.md and scripts/test-hint-display-lifecycle.py.
