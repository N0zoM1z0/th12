# Animation geometry mode and parented rotation

The real independent-corner geometry dispatcher and rotated builder now have
reviewed natural C++ adapted from TH11's rotation source and TH12's complete
native control flow. These owners extend the drawing graph documented in
[ANIMATION_DRAWING.md](ANIMATION_DRAWING.md). Authorship, nominal classes and
original translation-unit partition remain indeterminate.

| TH12 entry | Complete extent | Owner | Status |
| --- | ---: | --- | --- |
| `0045AF10` | 672 | `BuildRotatedAnimationVmQuad` | Frontier |
| `0045CDF0` | 108 | `BuildAnimationQuadForMode` | Frontier |

## Mode selection and complete table

The selector extracts `(flags >> 23) & 31` from VM +47C. Mode zero selects
rounded axis-aligned geometry, one selects rotation, and two/three select
unrounded axis-aligned geometry. Other values leave the supplied corner array
unchanged. The output is four consecutive 12-byte XYZ vectors, distinct from
the global scratch RenderVertex records' 28-byte stride.

The initial 89-byte inventory omitted three alignment bytes at
`0045CE49..0045CE4B` and four absolute table entries at `0045CE4C..0045CE5B`.
Independent traversal from entry and all case destinations covers 89 executable
bytes with three RET sites. The full owner is 108 bytes. All four former
incoming interior references originate in its own table. A byte-wise query of
the tail finds only the owner's indirect dispatch at `0045CE04` referencing the
table, and the next inventory entry begins at `0045CE60`.

The complete manifest binds all three physical builder destinations, the table
base and all four local case pointers. It preserves duplicate table entries for
modes two and three. The boundary repair does not mutate the analyzer database
or establish source/exact credit by itself.

## Rotation and parent state

Angle remains VM +2C. The TH12 layout adds parent +3C, moves scale to +40/+44,
dimensions to +58/+5C and position/offset/extraOffset to +424/+430/+43C.
The rotated source uses a separate partial view and does not change previously
accepted shared headers or infer a complete native allocation size.

Rotation first float-rounds the local angle and, when a parent exists, adds and
float-rounds the parent's angle. The native body computes a shared sine/cosine
pair with FSINCOS and stores each result as float. Local center X/Y and scaled
width/height are float-rounded. A parent adds its summed XY translation and
multiplies the dimensions by its scales before the anchor selectors run.

X/Y anchors use flags bits 19..20 and 21..22. Zero centers the local corners,
one starts at zero and two ends at zero; selector three leaves the corresponding
local values unset. No new initialized fallback is substituted. The four local
corners are rotated around the computed center, preserving the native ordered
stores and late reads of the VM's Z fields. Every corner finally receives the
child's summed Z; this owner does not add the parent's Z or recurse through
ancestors.

## Producer evidence and comparison scope

The graph retains both real output layouts: the independent-corner selector
and the scratch-quad draw wrappers. It avoids an artificial direct caller with
four unrelated corner pointers. The reviewed VM/array inputs remain dynamic,
and all signatures use ordinary C++ types and source calling conventions.

The first narrow graph produced a 716-byte rotated candidate and a 124-byte
selector, against native 672/108. This included ordinary CRT trigonometry calls
and different private argument placement. Pinned compiler probes compare the
default precise and fast floating-point modes, explicit double arguments and
both sine/cosine evaluation orders. Those bounded probes do not produce FSINCOS;
fast mode alone is not evidence of the native joint lowering. No custom assembly,
explicit padding/alignment or unused ABI argument was introduced.

The retained source calls the double sin/cos overloads explicitly after rounding
the angle to float. Each result is rounded once to float. This avoids an extra
float-wrapper/result round in the initial borrowed overload selection, without
changing the parent-angle rounding or adding a new instruction implementation.
The canonical graph uses the established precise profile. A fast diagnostic
graph shrinks the rotation to 572 bytes and the selector to 120, but removes
native float-rounding points and still emits separate FCOS/FSIN. Those results
are rejected; a shorter contribution does not establish the target behavior.

The final cold precise graph owns 700 rotated bytes versus native 672, and 124
selector bytes versus native 108. Rotation still calls separate CRT trigonometry
owners; native has a single FSINCOS and no external call fields. The selector
retains a stack VM argument and saved EBP where native passes VM in EAX and the
array in ECX. Both whole-owner comparisons reject these size/convention gaps.
They remain source-present frontiers with zero exact credit.

The three affected earlier geometry recipes were cold rebuilt in this actual
caller context. Their candidates remain 29/1094/1013 bytes for the floor,
rounded and unrounded owners, versus native 40/1141/1041. Adding the real callers
alone does not close their frame and argument-allocation differences. Previously
accepted drawing units have unchanged source and producer inputs.

Canonical acceptance remains separate from boundary/source review. It requires
a current cold receipt, full primary-source public PDB contribution, PE/MAP/PDB
identity and every decoded linked field over the complete owner. The rotated
native owner contains one linked half-value constant and no external call fields.
Compiler probes and graph findings do not establish original build flags or
rendered-runtime equivalence. Private reviews, CFG/table checks and comparison
reports are under `.analysis/animation-mode/`. The producer images are not a
runnable game.
