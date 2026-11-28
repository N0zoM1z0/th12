# Rotated reference contact classification

The selected637-byte437A80 owner supplies the actual41B4D0 state contact hook.
`SecondaryRotatedContact.cpp` uses the existing reference/host/state-transition
owners and legitimate VC9 sine/cosine providers. Native position is inEAX with
three stack floats (angle,width,length), integer result andRET12. No C++ type
or annotation fabricates these private register assignments.

## Numerical and state contract

Capture the actual reference owner at4B4514. Read its positionXY minus the input
position, round both differences tofloat, and rotate by negative angle. Sine and
cosine results are also rounded tofloat. Reference extents are the separate
physical fields9E4/9E8; they are not the circle's radius/config+A2C.

The forward rectangle has longitudinal interval0..length and transverse interval
-width/2..width/2. First expand it with the reference extents multiplied by16,
rounding the four resulting bounds tofloat. Ordered rejection outside that
margin returns0. Then repeat with the unscaled extents; ordered rejection there
returns2 (near). Every rejection is a strict ordered comparison, so equality
continues and NaNs pass to the later gates. Do not replace this with an ordered
inside predicate or normalize signs of width/length/extents.

Only the inner path tests host+6D30, reference states2/4/3 and flags+C414 mask2.
These block it with0. Positive signed grace current+C404 also returns0. When
none blocks and grace is nonpositive, invoke the actual561-byte
`EnterSecondaryContactState` owner with the captured reference owner, then return1.
This differs from the circular244-byte classifier, which returns1 for an
eligible inner region even when positive grace prevents the transition. Near
classification is never suppressed by those inner state gates.

## Complete reconstruction and current experiment

The first natural normal-COFF compile is609/native637 bytes with all seven
relocations. The first complete selected VC9/GL context is604/native637, with
full primary PE/MAP/PDB ownership,202 decoded instructions and all seven
uniquely bound fields: reference owner, actual__CIsin4938C0/__CIcos4939F0, double
16/0.5 constants, host and real transition. Across all637 positions,569 differ
or are missing, including33 missing bytes. It naturally recovers nativeEAX
position andRET12, but has14h versus native34h aligned locals and different
floating spills/branches. This draft is nonexact.

Native sine/cosine each have repeated float-result store/reload steps. The
pinned VC9 math header's natural float overload routes through its float helper
and double intrinsic, preserving distinct return-to-float boundaries. The retained
second source uses natural `sin(float)`/`cos(float)` overloads and a separate
negative-angle local. A fresh complete cold comparison is623/native637 with
206 decoded instructions, all seven fields uniquely bound and491 full differing/
missing positions, including14 missing bytes. The repeated trigonometric result
roundings now agree with the native sequence, while14h/34h frame allocation,
spills and branch scheduling still differ. Strict ownership rejects it; no exact
ledger row is added. Keep original type/local lifetimes and the actual41B4D0
caller as the next discriminating context, instead of forcing spills or padding.
The native recipe remains all637 bytes and all seven canonical fields.

## Boundary, origin and verification

Existing reviewed boundaries/indeterminate origin remain. A fresh whole-text raw
E8/E9 scan and unaligned whole-file pointer scan find no exterior interior
candidate. Actual contact-table selector1 at4AF124 points to the independently
reviewed41B4D0/280 caller. That callback now has complete source and combined
actual damage/contact/graze examples; its full codegen frontier is retained in
[callback contracts](ACTOR_INSTRUCTION_HOOKS.md).
CRT math entry identities reuse the already maintained damage/Stage bindings;
library provenance alone does not grant game-owner exact credit.

The expanded actual-provider classifier driver passes in both lock modes. It keeps all original circular cases
and adds forward/side inner/outer equality, narrow/negative/zero extents, rotated
frames, NaNs, gate-only-inner behavior, positive/zero/negative grace and actual
ANM/transition execution in both lock modes. No owned service, callback or virtual
provider is replaced. Prepared physical inputs remain separate from native
startup, the actual hook, whole actor cycles and original/reconstructed runtime.

```bash
scripts/repo-python scripts/build-match-unit.py --unit classify-rotated-secondary-contact
scripts/repo-python scripts/compare-linked-function.py --unit classify-rotated-secondary-contact
scripts/repo-python scripts/test-secondary-contact-classification.py
```
