# Independent session settings operations

Ten independently emitted native entries use the existing
RuntimeSessionStartSettingsView projection. They do not allocate or
publish a new global settings object, and the original nominal names
and standalone callers remain unverified.

| Entry | Operation | Native extent | Cold comparison |
| --- | --- | ---: | --- |
| 00423150 | Write adjustment +8Ch | 7 | One register byte differs |
| 00423170 | Signed lower-bound power clamp using step +94h | 15 | Exact |
| 00423180 | Write lives +58h | 4 | One register byte differs |
| 00423190 | Write life fragments +5Ch | 4 | One register byte differs |
| 004231A0 | Truncate float times double 100.0 into +38h | 25 | Exact |
| 004231C0 | Write bomb fragments +64h | 4 | One register byte differs |
| 004231D0 | Write score +4 | 4 | One register byte differs |
| 004231E0 | Write value +9Ch | 7 | One register byte differs |
| 004231F0 | Write continue count +84h | 7 | One register byte differs |
| 00423210 | Clear the transition words +7Ch/+80h | 12 | Exact |

The complete extents are terminated by RET (RET8 for the floating-point
setter), bounded on both sides by INT3, with no raw whole-file absolute
or executable E8/E9 entry/interior reference candidates. Origin remains
indeterminate. The ordinary C++ operations preserve their existing
storage layout and do not invent bounds on the direct setters.

A pinned VC9 cold build compares the complete ten PE/MAP/PDB owners.
The signed clamp and two-word reset have zero linked fields and zero
differences; the scaled setter matches both linked fields, the double
100 constant and real CRT __ftol2_sse call, with zero differences.
The seven integer setters have their complete native extents but reverse
the native EAX receiver/ECX value assignment (candidate ECX/EAX), yielding
one differing byte at offset 1 apiece. Reordering the ordinary probe
inputs does not change those results. No forced register parameters,
inline assembly or padding are introduced; only the three exact owners
enter the match ledger.

The real CRT fixture passes 110 cases: 49 direct signed setter values,
49 signed power/step combinations, ten scaled values including fractional
truncation and a precision boundary, and two transition reset cases.
Every test checks the full settings storage and both adjacent guards.

    scripts/repo-python scripts/build-match-unit.py --unit set-session-settings-lives
    scripts/repo-python scripts/compare-linked-function.py --unit clamp-session-settings-power-minimum
    scripts/repo-python scripts/compare-linked-function.py --unit set-session-settings-scaled-value38
    scripts/repo-python scripts/compare-linked-function.py --unit clear-session-settings-transition
    scripts/repo-python scripts/test-session-settings-controls.py
