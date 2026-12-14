# Recorded hint creation

The previously unlisted complete 229-byte owner at 00424BD0--00424CB4
uses the existing 88h hint record and the list-bearing owner prefix.
The entry receives the position in EDI and owner/text on the stack;
EAX returns the new hint and RET8 consumes the stack arguments. Both
neighboring bytes are INT3. Original nominal name and standalone
caller remain unverified; no speculative dispatch call is added.

Allocate a real HintDataView (the constructor supplies the zeroed
payload, self-link, unit scale, white color, time 300 and remain -1).
Append its link to the live secondary list selected by g_StageVariant;
the primary lists are untouched. Set remain to 30, copy the three raw
coordinate words, copy at most 64 text bytes into the zero-initialized
65-byte field and set alignment zero. Read the current marker style
from the existing session settings at +78h into the base field. Read
it again for the count selection: transition value 1 when nonzero,
transition value 0 otherwise. No new stage-range or allocation-failure
guard is asserted.

The initial cold /Ob1 graph produced 175/229 with an out-of-line
constructor. The selected /Ob2 graph inlines the actual constructor
and preserves the native raw coordinate publication and both style
loads. The fresh cold primary PDB extent is **229/229**, all eight
native linked roles decoded and bound. The first four native field
offsets and the final transition-value-0 field agree. The two middle
global reads have differing positions; the constructor's writes also
differ in order. An explicit default-count local gave 230/229 and was
discarded. Strict exhaustive linked-field comparison rejects; no Exact
credit is assigned.

The independent VC9 real CRT fixture uses the real constructor and
list destruction. It tests 24 allocated hints across all eight stage
lists, append order and back-links, independent primary-list state,
empty/short/truncated text, raw signed-zero and NaN coordinate payloads,
default fields, zero/nonzero/negative base and count selection. This
is bounded source behavior, not original-game runtime equivalence.

```sh
scripts/repo-python scripts/build-match-unit.py --unit create-recorded-hint
scripts/repo-python scripts/compare-linked-function.py --unit create-recorded-hint
scripts/repo-python scripts/test-hint-data-creation.py
```
