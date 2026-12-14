# Independent selection index and timer predicates

Four previously unlisted complete independent native entries have
maintained natural C++ and cold exact comparisons. Their immediate INT3
neighbors and mapped executable-section E8/E9 and whole-image absolute
reference scans were reviewed; no external entry or interior reference
candidate was found. Original standalone callers and nominal declarations
remain unverified; existing inline sites are not rewritten.

| Entry | Operation | Bytes | Result |
| --- | --- | ---: | --- |
| 00406F00 | Secondary selection plus twice primary selection | 10 | Exact |
| 00407720 | Current timer frame greater than supplied frame | 15 | Exact |
| 00407B20 | Current timer frame less than supplied frame | 15 | Exact |
| 00408940 | Current timer frame equal to supplied frame | 15 | Exact |

The selection projection uses the existing settings +50h/+54h fields,
independently identified in RuntimeSessionUpdate and the live settings
globals. Explicit unsigned arithmetic preserves i386 word wrapping. The
selected linked producer retains the native EAX input. The predicates
use the existing StageTimer layout (+4 signed current frame) in a
separate member view without changing that shared layout. Normal COFF
produces a 15-byte body using ECX for the frame value, differing in two
register-encoding bytes; the dynamic member-calling LTCG producer
recovers ECX receiver, EDX current frame and full native instruction
sequence. All four complete primary PDB contributions replay without
linked fields and with zero differences.

The bounded real VC9 CRT test covers all 36 pairs from signed minimum,
-1, zero, 1, 2 and signed maximum, checking arithmetic wraparound,
signed predicates, normalized results and whole-object preservation.
This is source protocol evidence, not original-game runtime equivalence.

### Current versus previous frame

The independent 004089A0 owner compares the current (+4) and previous
(+0) frame words and returns normalized inequality. Its six instructions
occupy 13 bytes between INT3 boundaries; whole-image absolute and mapped
E8/E9 scans find no external entry/interior candidates. Original callers
and nominal declaration remain unknown. The existing dynamic timer probe
now retains this ordinary pointer-taking function as another operation.
The complete cold primary owner matches all 13 bytes with zero fields
and zero differences. All three existing timer predicates replay exactly
from the same cold image. The real CRT fixture verifies all 36 signed
frame pairs and complete timer preservation.
