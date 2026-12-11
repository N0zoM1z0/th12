# Hint/Tips text parsing

The verified 1.00b owner424240 parses the physical HintDataInf allocation
(88h) and its two arrays of stage list heads. The four independent helpers
are recovered in HintTextParsing.cpp. Nominal original types, production
translation units and origin attribution remain unknown.

| Helper | Native bytes | Cold bytes | Outcome |
| --- | ---: | ---: | --- |
| LookupHintKeyword4241B0 | 83 | 83 | Exact, zero linked fields and zero differences |
| TrimHintText424B50 | 116 | 103 | Strict extent rejection |
| SplitHintLine424B00 | 75 | 75 | Strict field-offset rejection |
| ReadHintLine424A20 | 210 | 222 | Strict extent rejection |

The table search returns the first case-sensitive matching value, otherwise
zero (also for nonpositive count). Native EBX name, EDI table and stack
count are all recovered through ordinary C++ and a genuine independent
caller context. Actual parser424240 uses counts3 and61. The boundary ledger
already accounts for the complete owner and its internal alignment.

Trim removes only spaces, tabs, LF and CR. Leading whitespace is removed
by repeated forward shifts including the terminator; trailing whitespace
is replaced with zero. The source uses defined overlapping memmove rather
than pretending the native inline copy is a separate CRT call in the ledger.
Split copies the line, separates at the first colon, trims both halves,
and returns the value pointer (or key pointer if no colon). It leaves the
previous value untouched for colonless lines.

Read clears 1000h bytes and searches LF before CR, caps delimiter-bounded
copy at FFFh, advances the cursor by the full consumed span, skips consecutive
CR/LF, removes hash comments and trims, repeating for blank lines. In the
no-delimiter path it copies the entire remaining count, sets it to zero,
and does not advance the cursor, trim, or remove comments. These are native
contracts, not a claim of safe behavior for unterminated/oversized inputs.

The complete cold selected helper graph includes actual text/CRT owners;
only the table lookup is accepted exact. No original runtime equivalence
or synthetic table/assembly/padding credit is claimed.


## Complete 2002-byte Hint/Tips loader and record lifetime

The native 424240 has stack owner, filename and primary-only flag (RET12).
It calls the actual disk-resource loader and returns -1 only if that call
fails. Three 1000h scratch allocations and the original resource allocation
are released in order. The outer loop splits the same line twice; version
0.0 is accepted, a mismatch invokes the actual eight-stage cleanup and
exits with zero. Stage1..7 selection resets the count, StageEnd disables
it, and the 256th Tips record disables the current stage.

The 88h record owns XYZ, an embedded three-word list link atCh, elapsed
18h, 65 text bytes at1Ch, count/align/base/time/remain at60h..70h, scale
7Ch, text width80h and BGRA color84h. Its ordinary constructor clears all
bytes, sets the self link, scale1, colorFFFFFFFFh, remain-1 and time300.
The inner loop parses Pos, Text, Count, Time, Base, Align, Remain, Scale,
Color, Alpha and End. Missing closing Text quote exits the inner loop
and still publishes the record. Color permits partial red-only updates;
scale clamps to [-4,4] and width uses unsigned byte length * scale * 15 *
0.5. The three alignment and 61 base names/values were read from their
actual data tables; boss_card_11 is absent. Data placement is not yet
proved exact.

The stage list heads are at owner+18h and+78h, eight entries each, stride
Ch. Publication calls the real shared append owner on the observed common
three-word link prefix. Flag zero constructs and copies a second record,
then restores its self pointer and clears next/previous before append.
Cleanup4236F0 deletes each captured data pointer
using saved next links in both arrays without resetting the heads. No
missing native allocation checks, range checks or string bounds were added.

Selected cold comparisons:

| Owner | Native bytes | Cold bytes | Result |
| --- | ---: | ---: | --- |
| ConstructHintData423340 | 60 | 60 | 1 linked field, 32 differences |
| ClearHintLists4236F0 | 81 | 81 | Exact, both delete links, zero differences |
| LoadHintText424240 | 2002 | 1997 | Strict extent rejection |

Initial parser candidate was2013 bytes with a double unsigned conversion.
The native single-precision length multiplication and selected second
trim pointer yield1997 bytes and all71 candidate external fields are
role-bound versus72 native fields (one merged trim call). The complete
shifted-field diagnostic still differs at1943 positions; there is no
exactness claim. Native extent includes five owned alignment bytes, not
just the decoded1997 code bytes; the candidate's coincident size does
not license cropping. Real resource, text, lifetime and append provider
bodies are included in the comparison graph. The selected diagnostic
executable is not a runnable game.


## Focused source execution

`scripts/test-hint-data-loading.py` builds the maintained parser, four text
helpers, lifetime and keyword definitions, shared list append, actual
LoadResourceFile and LeaveRuntimeCriticalSection with the pinned real CRT.
It uses Win32 temporary disk files and a real critical section. The archive
read is an unreachable test-only observation boundary (asserts on entry),
and trace output is observed at a test-only no-op logging boundary.

Passing examples cover the actual 61-entry lookup (including omitted
boss_card_11), whitespace-only input, split preserving previous value,
comment and blank skipping, last-line untrimmed behavior, disk failure
and lock balance, stage validity, all parsed fields, signed scale clamps,
partial RGB, missing closing quote, two independent list banks with
correct self/previous links, 255-entry cap, new stage reset, primary-only
mode and version-mismatch cleanup preserving the dangling head values.
No original-game execution or whole-product equivalence is asserted.
