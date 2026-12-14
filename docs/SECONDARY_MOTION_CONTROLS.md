# Independent secondary motion controls

Five previously unlisted independent native owners operate on the
existing 34h SecondaryMotionView physical layout. The field identities
are independently established by AdvanceSecondaryMotion and
ComposeSecondaryMotion. Each complete straight-line extent ends in
RET between adjacent INT3 bytes. Mapped executable E8/E9 and whole-image
raw absolute scans found no external entry or interior reference
candidates. Original standalone callers and nominal declarations remain
indeterminate. No existing inline site is replaced by an unsupported call.

| Entry | Physical operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 00408630 | Set radial velocity at +24h | 10/10 | Exact |
| 00408640 | Set radius at +20h | 10/10 | Exact |
| 00408650 | Enable radial mode (flags bit 0) | 5/5 | Exact |
| 004088B0 | Set speed at +18h | 10/10 | Exact |
| 00408970 | Add float to radius at +20h | 13/13 | Exact |

The actual typed pointer and float inputs recover the native EAX
receiver and stack float argument in the dynamic LTCG context. Ordinary
assignments retain the x87 load/store boundary; radius addition retains
the single final rounding. Enabling radial mode preserves every other
flag bit. All five complete primary PE/MAP/PDB contributions replay
with zero linked fields and zero differences.

The real VC9 CRT fixture covers all three float setters with signed
zero, finite values, infinities and a quiet NaN, all 32 individual mode
bit patterns and repeated enable, and five radius increments including
two single-rounding boundary cases. Every other motion byte is compared.
This is source behavior evidence, not original-game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit set-secondary-motion-radial-velocity
scripts/repo-python scripts/compare-linked-function.py --unit set-secondary-motion-radial-velocity
scripts/repo-python scripts/compare-linked-function.py --unit set-secondary-motion-radius
scripts/repo-python scripts/compare-linked-function.py --unit enable-secondary-motion-radial-mode
scripts/repo-python scripts/compare-linked-function.py --unit set-secondary-motion-speed
scripts/repo-python scripts/compare-linked-function.py --unit add-secondary-motion-radius
scripts/repo-python scripts/test-secondary-motion-controls.py
```

### Velocity vector, polar flags and combined motion step

The independent 00408670 entry copies the three raw words to the
existing +0Ch velocity/center vector. Aggregate assignment preserves
all float payloads and self-copy behavior. The adjacent 00408690
entry calls AdvanceSecondaryMotion and then ComposeSecondaryMotion
with the same record. The separate 00408930 entry clears only flag
bits 0 and 1. Its immediately preceding reviewed 00408910 owner
ends at 0040892F with RET8, so the preceding zero byte belongs to
that return immediate rather than the new entry. Whole-image raw
absolute and mapped executable E8/E9 scans find no external entry
or interior reference candidates for any of these three owners.
Original standalone callers and declarations remain unknown.

| Entry | Operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 00408670 | Copy velocity/center vector | 18/18 | Exact |
| 00408690 | Advance and compose | 19/21 | Nonexact |
| 00408930 | Clear both polar-mode bits | 5/5 | Exact |

The controls share a dynamic typed pointer/float/vector context. All
seven complete primary contributions replay with zero differences.
The step has its own natural C++ owner and actual maintained motion
providers, with the existing independent motion probe included in
the graph. Both decoded linked roles bind to their native providers
in the correct order; the provider receivers are ESI and EBX. The
step still lacks the native ECX save/restore, giving 19 rather than
21 bytes. The strict comparator rejects it. No stack padding or
artificial register manipulation is introduced. The real VC9 CRT
fixtures check raw signed-zero, signaling-NaN and infinity words,
self and same-record vector aliases, all 32 flag positions,
idempotence and full-record preservation, and compare the actual
combined motion step against the sequential maintained providers
for all four low flag combinations. Both full fixtures pass.

The separate 00408980 entry has the same raw vector-copy sequence
as 00408670; its nominal distinction is not established and it is
not credited by this checkpoint.

### Rounded angle increment with the real normalization provider

The independent 00408950 owner reads the motion angle at +1Ch, adds
the incoming float, rounds the sum to one float word and calls the
actual NormalizeAngle owner at 004646E0. It then publishes the returned
angle. The complete nine-instruction 30-byte extent ends in RET4
between INT3 bytes. Mapped executable E8/E9 and whole-image absolute
scans find no external entry/interior reference candidates; original
standalone caller and nominal declaration remain unverified.

The dynamic real motion caller uses the native ESI receiver and stacked
delta. Ordinary float sum expressions load the delta before the old
angle; capturing the old angle as a wide intermediate and rounding
the sum before normalization restores the native x87 operand order.
The cold primary PE/MAP/PDB comparison matches **30/30 bytes**, one
linked field at +20 and zero differences, with the actual maintained
normal-COFF normalization provider. No assembly or inert padding
is introduced. The real VC9 CRT fixture checks nine ordinary, wrap,
large-value and signed-zero cases and two signed quiet-NaN cases,
with full motion object preservation outside the angle.
