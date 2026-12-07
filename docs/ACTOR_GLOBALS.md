# Secondary actor script globals

The real actor vtable's integer and float pointer accessors now have natural
member source in `SecondaryActorGlobalPointers.cpp`. They use the existing
declarations in `SecondaryActorConstructionView`: this in ECX, one integer
reference on the stack and RET4. They introduce no substitute virtual interface.

| Entry | Complete native bytes | Fields | Status |
| --- | ---: | ---: | --- |
| 419EF0 | 270 | 21 DIR32 | Cold normal-COFF exact |
| 41A560 | 278 | 19 DIR32 | Cold normal-COFF exact |

The checked `SecondaryActorVariables` projection identifies four integer cells
and eight float cells in construction's existing 48-byte state+23C storage.
Creation copies these twelve words without conversion. The integer accessor
exposes all four own cells, three master cells and four selected-actor cells;
the float accessor exposes all eight own cells and the selected actor's first
four float cells. The selected actor is the existing master+1C pointer.

| Reference range | Integer pointer | Float pointer |
| --- | --- | --- |
| -9985..-9982 | Own integers 0..3 | Null |
| -9981..-9978 | Null | Own floats 0..3 |
| -9949..-9947 | Master words +10/+14/+18 | Null |
| -9943..-9940 | Selected actor integers 0..3 | Null |
| -9939..-9936 | Null | Selected actor floats 0..3 |
| -9935..-9932 | Null | Own floats 4..7 |
| Other references | Null | Null |

These pointer ranges differ from the value-reader ranges. No value-reader body
or large instruction dispatcher is claimed by this checkpoint. Selected-actor
pointer formation preserves the original unchecked arithmetic; a new null-owner
guard would change behavior. The master and variable views project existing
storage rather than defining new global instances or original nominal classes.

## Complete ownership and fixed local destinations

The integer owner comprises 173 code bytes, three alignment bytes, a 48-byte
twelve-entry table and a 46-byte index map. The float owner comprises 176 code
bytes, a 52-byte thirteen-entry table and a 50-byte map. Both complete COMDATs
match these existing reviewed extents. No table/map or alignment is omitted.

Cold pinned VC9 normal-COFF replay has a current target/source/tool receipt and
zero differences across every byte of both extents. All 40 relocations are
replayed: seven canonical-master fields and fourteen local fields for the integer
owner; four canonical-master fields and fifteen local fields for the float
owner. Each local's actual COFF **symbol index**, defining section and value were
independently checked against the owning COMDAT and the fixed native destination.
Compiler `$LN` spellings repeat across functions; name-only lookup would select
the wrong definition. The manifest marks these scoped locals explicitly while
retaining every required offset, symbol and target. No field was freely rebound
to a different source offset to obtain a match.

The complete 617,173-byte raw text control-encoding scan finds one possible
interior branch encoding, starting at 423D1B. It is the second byte of the actual
FSUBP instruction at 423D1A, not a control instruction. Contiguous decoding from
that source owner's real entry confirms it. There is no decoded exterior
interior entry, and exhaustive raw whole-file pointer scanning finds none.
Original high-confidence boundary reviews and indeterminate origins are retained;
matching code does not establish authorship or original TU organization.

```bash
scripts/repo-python scripts/build-match-unit.py --unit secondary-actor-global-int-pointer --unit secondary-actor-global-float-pointer
scripts/repo-python scripts/compare-coff-function.py --unit secondary-actor-global-int-pointer
scripts/repo-python scripts/compare-coff-function.py --unit secondary-actor-global-float-pointer
```

Completed selected object/receipt families are removed after the local checkpoint.
The following package supplies the three geometry leaves and both complete value
readers. The actual 4154C0 adapter and 4154D0 instruction dispatcher remain required
before the controller/state/creator/ending runtime gate.

## Geometry and complete value readers

`SecondaryActorGeometry.cpp` supplies XY distance at 41C4C0/52, world-motion
velocity angle at 41C530/32 and reference angle at 4377A0/106.
The independent XY-pair angle leaf at 41C510/31 is maintained in
`SecondaryActorPairAngle.cpp`. The selected cold VC9/LTCG build with an
independent indexed-pair caller reproduces all31 bytes and the sole
`__CIatan2` REL32 field. Double X, Y and angle locals preserve the native
aligned stack frame, followed by the float-rounded ST0 result. A direct
cast expression instead produced a shorter 19-byte owner. The original
caller and nominal pair class remain open; origin remains indeterminate.
The separate real-CRT source fixture `scripts/test-actor-pair-angle.py` checks
all four quadrants, signed-zero results and input preservation, and NaN.
It passes with VC9 i386; this is not a native-game runtime equivalence test.
`SecondaryActorGlobals.cpp` supplies both actual value-reader overrides,
419A20/1232 and 41A000/1364. Each reader owns a full 71-entry, 284-byte table for
references -10000 through -9930, together with its default branch. Integer native
code is 946 bytes plus two alignment bytes; float native code is 1079 bytes
plus one alignment byte. The complete table remains part of each owner.

XY distance subtracts position minus reference without rounding each difference
to float. The squared sum rounds to float before the real CRT square root;
the final result rounds again. In particular, a finite 1e20 coordinate produces
an infinite distance through squared-sum overflow. It is not a stable hypot.
Velocity angle uses the motion record's Y/X velocity and actual CRT atan2,
preserving signed-zero quadrants. Reference angle first rounds both deltas to
float. Coincident XY, including signed zero, returns +pi/2 rather than atan2(0,0).
NaN does not take this ordered zero branch. Z is unused by all three operations.

`SecondaryActorReferenceAngle` now has a fresh pinned VC9 normal-source linked-PE
receipt: the complete 106-byte owner, all three relocation fields and every byte
replay with zero differences. The native ECX input and float ST0 return are
preserved. The function's provenance remains indeterminate, and other incoming
ownership contexts remain open.

The readers intentionally differ:

| Reference | Integer reader | Float reader |
| --- | --- | --- |
| -10000 | RNG word interpreted as signed int | Unsigned RNG word converted through x87 |
| -9999 | Truncated RNG unit | RNG unit |
| -9998 | Zero, with no RNG call | Signed RNG unit times the original double pi constant |
| -9989/-9956/-9955 | Zero | Reference angle from world/local/offset position |
| -9988 | Frame current | Frame fraction |
| -9963/-9962 | Unchecked selected actor X/Y, truncated | Selected X/Y with null fallbacks 0/128 |
| -9961 | Actual missing-ID lookup, then signed script ID | Zero without a lookup or ID mutation |

Both readers retain the own/selected variable ranges, reference and motion
aliases, counter, flag bit 23, four difficulty comparisons, master fields and
settings. Integer conversions use the actual CRT truncation path. The weighted
setting wraps its 32-bit addition/product before signed conversion. The master's
previous-ID word converts as signed for float reading despite its storage's
unsigned declaration. Unsupported references return zero, not a guessed alias.

The nominal float ABI does not force every x87 return to single precision.
The RNG-word arm performs FILD and unsigned correction without a float store;
for seed 8000h it returns the exact integer 2967334899 in ST0. A float storage
boundary rounds that to 2967334912. Signed integer-to-float arms similarly retain
the unrounded integer until a consumer stores it. Do not force an extra rounding
operation merely because a portable float expression suggests one.

## Bounded real-CRT execution

```bash
scripts/repo-python scripts/test-actor-globals.py
```

The fixture links the actual geometry, four accessor bodies, shared RNG/ANM RNG
helpers, VM lookup and missing-ID operations with the pinned VC9 real CRT. It
uses explicitly prepared physical actor/master/reference/VM/settings storage and
qualified calls. No actor constructor, virtual substitute, diagnostic address
anchor, script fixture callback or manually registered actor is used.

Checks pass both actual RNG lock modes, exact seed/call-count preservation,
integer/default versus float/RNG behavior and both extended-return and stored
float values. Raw fixed-offset variable writes are observed through the actual
pointer/value accessors across own, selected and master cells. Geometry checks
cover ignored Z, squared-sum overflow, NaN, signed-zero velocity quadrants,
coincident reference vectors and delta-rounding at 2^24. Clock roles, CRT NaN
conversion, selected fallbacks, signed previous ID, wrapped settings, difficulty,
flag bits and the real negative script ID also pass. Float -9961 is exercised
with a null renderer to verify that this default branch never performs lookup.

These are owned-source semantics, not original-game runtime equivalence. The
actual instruction dispatcher, constructor-to-script execution and recursive
controller cycle remain separate obligations.

## Native comparison and next caller context

| Owner | Full native bytes | Cold complete candidate | Result |
| --- | ---: | ---: | --- |
| XY distance | 52 | 52 | Exact, sole actual CRT square-root field |
| Velocity angle | 32 | 32 | Exact, sole actual CRT atan2 field |
| Reference angle | 106 | 106 | Exact, all three fields and all bytes replayed |
| Integer value reader | 1232 | 1216 | Frontier, all 138 fields assigned; native has 139 |
| Float value reader | 1364 | 1564 | Frontier, all 122 fields assigned; native multiplicities agree |

Each row uses current cold producer receipts, full primary PE/MAP/PDB ownership
and complete decoding. Distance, velocity angle and reference angle have zero
differences across their full extents with actual CRT bindings after
boundary/origin review. The reference-angle owner is compiled as normal COFF so
its explicit ECX fastcall contract remains external to LTCG. The
distance's sole raw exterior opcode candidate at 41C552 is the 78h displacement
inside the actual CMP instruction at 41C550. It is not a decoded branch. Neither
exact leaf has an exterior interior pointer; the velocity leaf has no raw branch
candidate. Existing indeterminate origins remain unchanged.

The genuine integer and float callers supply the distance's actual position/
reference inputs without register annotations. Float delta locals initially
produced two premature stores and a 66-byte candidate. Double intermediates
retain the original unrounded subtraction and naturally produce the exact
52-byte owner. Velocity angle naturally needs its original aligned frame and
float result store. No copied bytes, padding or artificial ABI is used.

The retained contexts also include the existing actual ANM argument-reader body,
which selects either primary or text RNG state. Without it, LTCG specializes
the shared RNG-unit callees to the actor's single state, removing two/three state
loads from the integer/float readers. Adding the real consumer restores those
native field multiplicities. That producer does not claim new ANM exact credit.

The integer reader still folds own and selected world-X conversion into one
tail, where native has two physical conversion sites. Its complete table/local
offsets and owner size remain strict rejections. The float reader retains an
additional aligned EBP frame and repeated return sequences; all external field
multiplicities agree, but full size and local destinations do not. Reference
angle is now an exact normal-source linked owner with the native ECX input
expressed as a free `__fastcall` function. Full diagnostic replay includes every
differing byte for the remaining nonexact owners and never grants masked or
equal-size-only credit.

Reference angle has fifteen native direct call sites, of which three are these
float-reader arms. Its free `__fastcall` declaration preserves the native ECX
input without turning `CameraVector` into an artificial class. The 106-byte
reference-angle owner now compares exact through a normal-source primary COFF
object; all three relocation fields replay with zero byte differences. Other
incoming owners remain separate ownership questions, including the 40B5E0/136
consumer whose direct factory dependency is 40A250. The actual4154C0 adapter is
exact; the outstanding17,740-byte4154D0 state instruction dispatcher follows
its [concrete dependency queue](ACTOR_INSTRUCTIONS.md).

```bash
scripts/repo-python scripts/build-match-unit.py --unit secondary-actor-distance-xy --unit secondary-actor-velocity-angle --unit secondary-actor-reference-angle --unit secondary-actor-read-global-int --unit secondary-actor-read-global-float
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-distance-xy
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-velocity-angle
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-reference-angle
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-read-global-int
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-read-global-float
```

The distance, velocity-angle and reference-angle comparisons pass exactly;
the integer and float global-reader owners still reject complete owner size.
Completed selected producer/test/review families are removed after checkpointing.

## Actual instruction adapter

`SecondaryActorInstructionAdapter.cpp` now supplies the existing actor virtual
slot zero at 4154C0. A natural member forwarder returns
`state.ExecuteInstruction()`. The state member declaration denotes the actual
4154D0 instruction entry; its full body remains a separate dependency.

Cold normal-COFF comparison covers the complete 11-byte COMDAT, current receipt
and sole REL32 at +7 bound to 4154D0, with zero differences. It naturally emits
the checked actor-to-state ECX adjustment by 1040h followed by the real tail JMP.
No register annotation, naked wrapper, replacement dispatcher or manufactured
return value is introduced. Actual generic script execution checks the virtual
result, so the reconstructed member interface retains its integer status.

Full raw scanning of all 617,173 text bytes finds no exterior interior opcode
candidate. Whole-file pointer scanning finds only the actual vtable slot at
49FC50, pointing to the adapter entry. Existing reviewed boundary and
indeterminate origin remain unchanged. This exact adapter supplies no partial
exact credit to the 17,740-byte dispatcher or closure of constructor/script/runtime.

```bash
scripts/repo-python scripts/build-match-unit.py --unit secondary-actor-instruction-adapter
scripts/repo-python scripts/compare-coff-function.py --unit secondary-actor-instruction-adapter
```

The selected object/receipt family is removed after checkpointing. The complete
dispatch map and direct-service register have since been reviewed; argument and
setup helpers are supplied. Continue with the current
[instruction dependency order](ACTOR_INSTRUCTIONS.md) before writing the full
owner. Historical private decompiler hypotheses had unnormalized switch/ABI
warnings and are now removed; native map bounds and instructions govern.

## Actor tracking exclusion flags (00407B60)

The independently reviewed26-byte owner loads actor+26F8h, the existing
state+16B8h flags word (state base1040h), tests bits21h and06000000h in
two steps, and returns integer1 if either group is nonzero, otherwise0.
The incoming direct call at407CCEh belongs to the still-unclassified
407B80h owner: the caller obtains its actor pointer from object+A8h,
checks it for null, then skips its following position path when this
predicate is true. The maintained actor state update independently uses
the same two groups to exclude a tracking candidate. The source name
describes the observed role, not recovered original nomenclature.

The first two-independent-return C++ trial produced28 bytes, lowering
the second test to AND/NEG/SBB/NEG. A shared logical-OR condition emits
the native two tests and single true return. The selected cold VC9
PE/MAP/PDB build of secondary-actor-tracking-flags owns all26 bytes,
has no linked fields, and the strict comparator reports zero differences.
Its indexed-pointer probe supplies the genuine logical input; it does
not claim to reconstruct the entire native407B80 caller.

## Actor XY pair length (00408880)

The independently reviewed47-byte native owner loads the two floats at
pair+0/+4, calculates x*x+y*y in x87 precision, rounds the squared sum
to a float stack cell, invokes the CRT __CIsqrt, and rounds its result to
a float. The direct incoming call at407C8Eh belongs to the still-open
407B80h owner and receives object+9Ch in EAX: this caller has just
calculated the angle of the same two components at407C6Ah. The exact
tracking exclusion leaf407B60h is also called by that owner.

The maintained source represents the two components as double locals,
the squared sum as a float, and the root as a double converted to float.
The bounded indexed-pair probe supplies the physical input independently
of the unclassified caller. The selected cold VC9 PE/MAP/PDB build of
secondary-actor-pair-length owns all47 bytes; its sole REL32 field at
offset31 binds the native CRT root at4937C0h. The strict comparator
reports zero differences over the complete extent.

The extended actor-pair real-CRT fixture passes the 3/4/5 triangle,
signed-zero inputs and unchanged input fields, NaN propagation, and
squared-sum underflow/overflow before the root. The latter distinguishes
the observed float-rounded intermediate from a double-only length
implementation. Run the bounded fixture with
`scripts/repo-python scripts/test-actor-pair-angle.py`.

## Actor position angle (00408820)

The reviewed52-byte native owner independently rounds the Y and X
differences to float stack cells before the CRT atan2 and rounds the
result to float. The direct incoming call at407CF0h belongs to the open
407B80h owner. ECX holds its object+4h position and EAX holds the tracked
actor+1074h world position; the next call computes the wrapped angle
difference from the current motion angle. This supports an origin-to-target
position angle using XY only. The nominal original signature remains open.

The first target-first C++ variant produced the entire52-byte owner with
the correct CRT field, but reversed the two private input registers
(four differing instruction bytes). Replacing the array-indexed probe
with the actual actor world-position member access alone did not fix
those differences. The logical origin-first signature, using the actual
actor member at the call site, preserves the native parameter roles.
The selected cold VC9 PE/MAP/PDB build has the complete52-byte extent
and the sole REL32 field at offset36 bound to __CIatan2 at4937AAh;
the strict comparator reports zero differences.

## Nearest eligible secondary actor (0041A9F0)

The independently reviewed123-byte owner walks the actual master actor
chain at master+68h. Each node supplies the actor and next pointer;
actor+26F8h holds the flags. Actors with either 21h or 06000000h bits
set are skipped. The supplied radius is squared and rounded to float
in its incoming stack slot; the squared XY difference is evaluated
with x87 precision then rounded to a float. Only a strictly smaller
distance replaces the current result and limit; equality, unordered
comparisons and excluded actors do not replace it. The empty/no-match
result is null. No master-null test belongs to this owner.

The direct caller at407CAEh in407B80h checks the master pointer before
calling, supplies its object+4h position in EDI and a float radius on
the stack, and stores the result to object+A8h. The bounded probe
retains those input/output field roles. It does not claim the complete
caller or original nominal signature.

The first natural C++ variant with a separate distance limit and
double component locals owned128 bytes and had an aligned stack frame.
Reusing the radius parameter for the squared limit and expressing the
distance directly recovers the native frame and comparison. The cold
VC9 PE/MAP/PDB build owns all123 bytes and its sole DIR32 field at
offset6 binds g_SecondaryMaster at4B43DCh. The strict comparator
reports zero differences.

The bounded real-CRT fixture exercises empty lists, all four individual
exclusion bits, unrelated flags, strict radius boundaries, negative
radius, equal-distance list order, ignored Z coordinates, unordered
coordinates/limits, and squared-radius underflow. It uses synthetic
storage for the reviewed actor/master fields, not the reconstructed
game or substitute virtual methods. Run
`scripts/repo-python scripts/test-actor-nearest.py`.
