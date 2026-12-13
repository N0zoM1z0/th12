# Secondary retained effects and ending controller

This package follows the concrete ending callback into 44AF00 before closing
actor state/creation. Addresses and role names describe the original Japanese
1.00b target; they do not establish original nominal classes or authorship.

## Actual dependency order

44A890/8 calls 44AF00 and returns zero. The complete controller acceptance span
is **1700** bytes through 44B5A3, including its five-entry switch table at 44B590
and two alignment bytes. The analyzer's 1678-byte body ends at 44B58D and omits
those owned bytes; do not shorten acceptance to that hypothesis. Table entries
remain fixed local destinations. Its only observed direct incoming call is the
known callback, even though the analyzer's caller summary omits that gap entry.

The controller captures canonical `g_SessionOwner4534` (4B4534), creates
`UFO_EtBreak2` through 412990 with an 80-byte cleared creation block, queues
positioned sound 6, allocates/binds/publishes script 208/layer 23 through the
actual file at canonical 4B43C8+4DEBDC, then calls **40FBE0 ten times with type 1**
and translated XYZ. It subsequently creates item types 16/17/18 according to
the two counters and handles modes -1/0/1/2/3. Real state/creator recursion,
descriptor callbacks and item/score writes must remain part of that group.

40FBE0/324 is a general retained-effect creator, not another actor constructor.
It captures existing `g_SessionOwner43d4` (4B43D4), indexes 24-byte descriptors
at 4AF160 without a bounds guard and clears the output ID before branching.
Its actual stack contract is **output ID, type, callback input; RET12**, despite
the decompiler's two-argument hypothesis. A nonnegative script creates layer 23
with null factory position/zero flags, looks up the VM, clears the output ID on
missing lookup, invokes the descriptor's genuine fastcall VM/input initializer,
then installs four fields at VM+488/+48C/+490/+494. It still dereferences that
VM after a missing lookup; no invented safe return is allowed.

Script -1 allocates and zeroes a 32-byte node, appends it to the owner+18 list,
constructs the real 16-by-16 `StageScriptMesh` and installs two descriptor fields
at node+18/+1C. Other negative scripts leave the cleared output ID. Preserve
the original allocation/exception cleanup and null-allocation behavior; the
existing real mesh constructor is available, but the creator is not yet sourced.

The seven observed descriptor rows contain these concrete initializer addresses:

| Type | Script | Initializer | Immediate requirement |
| --- | ---: | --- | --- |
| 0 | 77 | 40FD40 | Full callback boundary/source review pending |
| 1 | 0 | 4102B0/310 | Required by all ten ending-controller effects |
| 2 | 0 | 410720/187 | General creator domain remains open |
| 3 | 210 | 469750/1511 | General creator domain remains open |
| 4 | 0 | 46A250/170 | General creator domain remains open |
| 5 | 0 | 4105E0/308 | General creator domain remains open |
| 6 | -1 | 40FD40 | This branch instead appends a mesh node |

Rows also install actual update/draw/release pointers. Several point into current
inventory gaps, including type 1's 4103F0/410590/4105C0/4105D0. Their presence is
a concrete product obligation; neither null hooks nor test callbacks close it.
The seven observed rows do not authorize a new range guard or a claim that all
runtime descriptor writes/configuration inputs are known.

## List append source checkpoint

4109F0/50 is the real tail append used by the creator's mesh branch and 424240.
Target-attested read-only review accounts for all 17 linear instructions, three
direct incoming calls, no callees/interior entries and following INT3 padding.
It walks the next link to the last node, performs the ordinary insert-after
sequence and retains the incoming node's next link when the tail has no next.
It neither clears that link nor rejects self-insertion. The native head input
is EAX and node is EDX; original nominal type/TU organization remain unknown.

`SecondaryEffectList.cpp` supplies that full behavior with a checked 32-byte
record view. The first cold VC9 `/GL` context produces a complete 38-byte primary
PE/MAP/PDB contribution, with a current receipt and exhaustive zero linked fields.
The strict native 50-byte size check rejects it. Native next-field address cursor,
loop alignment and node EDX versus candidate ECX remain open; no fake calling
convention, inert padding or exact credit is introduced. Real-CRT traversal,
incoming-next retention, byte-for-byte surrounding storage and self-insertion
examples pass.

```bash
scripts/repo-python scripts/build-match-unit.py --unit append-secondary-effect-node
scripts/repo-python scripts/compare-linked-function.py --unit append-secondary-effect-node
scripts/repo-python scripts/test-secondary-effect-list.py
```

The selected explicit next-link cursor is now 39/native50 bytes in the same
cold probe graph. It recovers the native EAX head/EDX node private convention
and the complete post-loop insertion sequence (23 identical trailing bytes,
including the second successor read). The loop still caches the successor in
ECX instead of its field address. Testing the loop condition through the node
instead of the link reverted to 38 bytes and ECX node input; a volatile-link
control emitted 52 bytes with an extra ESI save/restore. Neither is selected.
The ordinary pointer cursor has no volatile qualifier or artificial padding.
The real-CRT list fixture passes again; the strict owner-size guard continues
to reject exactness.

The comparison is an expected complete-size rejection. Completed list families
are removed after checkpointing; the pending controller/callback review remains
private until its useful findings and source are retained. Next supply the real
type 1 initializer and its installed callbacks before the joined creator and
state/creator/ending execution gate.


## Concrete controller arithmetic retained for implementation

The item calls take angle then speed. Initial type16/17/18 uses float angle
-1.5707963705062866 and speed zero. All mode-dependent4/5/13/14/15 calls use
the same negative-half-pi angle and float speed2.200000047683716. A fresh x87
stack trace corrects the earlier both-inputs2.2 hypothesis: FLD2.2 followed by
two FSTP instructions stores speed first, then the retained negative-half-pi
angle. The integer conversion consumes its operand, retaining the lower angle
on both SSE2 and x87 fallback paths. Mode-1 selection calls consume it too.

A created retained item receives owner counters at+9CC/+9D0 and mode at+9C8.
Mode1 writes factor1 when signed settings+8<settings+90, otherwise2. Mode2 uses
factor8 for ordered input factor>=1, factor6 for ordered0.5<=factor<1, otherwise
`2 + factor*4*2` rounded to float. Mode3 uses factor2. Mode-1 uses4 for ordered
factor>=1,3 for ordered0.5<=factor<1, otherwise `2 + factor*2`; unordered values
select the arithmetic paths. It reloads the counters/mode and only snapshots
notification state when its second counter is nonzero. Preserve NaN branches.

Notification snapshot uses translated actor XYZ, factor, duration120 and amount.
For signed settings+38 let `q=value/100`, `r=q%10`, `base=q-r`, all signed division
truncating toward zero. Mode1 amount is the CRT conversion of the wrapped first-
counter times base, multiplied by the item's float factor, then adds the wrapped
second-counter times base. Modes2/3/-1 convert the wrapped second-counter times
base multiplied by the factor. The actual 4931E0 conversion is reached from x87;
keep the store/multiply/conversion order, wrapping integer products, and setting/
position reloads after calls. Do not silently add clamps or share an earlier
snapshot across callbacks which can mutate the owner.


## Actual type 1 initializer source

`SecondaryTrailEffect.cpp` supplies the full 4102B0/310 initializer. It calls
actual malloc for216 bytes, publishes the VM generated-data pointer before
clearing the allocation, copies only initial XY to the first of16 points, takes
one actual uint RNG32 sample, stores the signed-unit float and multiplies by
double(float pi). The original float uint correction, float store and absence
of angle normalization are retained. It initializes the real stage timer to1,
fills16 base ARGB colors0xFF0040FF, changes red to255-32*i for the first8, then
alpha to255-16*fade for the last8 with an independent fade counter. Other point
and record bytes remain zero. It finally copies all XYZ into VM offset, sets
layer13 and returns zero. There is no allocation-failure guard or extra release
of the incoming VM data pointer in the native owner.

The checked216-byte view reuses existing `AnimationQuadColor`, with points at0,
colors80, angleC0 and timerC4. The first ordinary expression produced313 bytes;
retaining the native float uint conversion and independent alpha counter gives
one complete cold **310-byte** primary PE/MAP/PDB contribution. All **9** decoded
fields uniquely bind to canonical malloc/memset, actual RNG/global, four constants
and timer scale. Full replay differs at **22 bytes**, all in color-loop cursor/
branch/store layout (first difference+206). Native cursor points at red while
the current candidate points at alpha; branches and byte-store displacement
lengths differ inside the same total extent. Every byte outside that region and
all nine linked fields replay exactly. This is still nonexact: matching size and
partial regions confer no accepted exact unit.

Real-CRT tests pass both RNG locking modes, low/high-bit RNG samples and exact
angle bits, full216-byte content/timer/color ramp, complete unchanged VM bytes
outside data/offset/layer, preserved input/VM alias, NaN payloads, negative zero
and infinite Z. The independent actual RNG/timer inputs and genuine initializer
pointer publication in the cold probe preserve their general callback contracts.
The actual timer/easing implementation is linked in the fixture; no owned stub
replaces it. These checks do not cover update/draw/frame scheduling or original
runtime. Next review/source installed4103F0/410590/4105C0/4105D0 and its polar leaf.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-secondary-trail-effect
scripts/repo-python scripts/compare-linked-function.py --unit initialize-secondary-trail-effect
scripts/repo-python scripts/test-secondary-trail-effect.py
```

Completed initializer comparison/test families are removed after checkpointing.


## Installed callback boundaries and trail update

The original descriptor types1/5 contain the only observed raw pointers to
4103F0 (at4AF180/4AF1E0),410590 (184/1E4),4105C0 (188/1E8) and4105D0 (18C/1EC).
Canonical-byte recursive review reaches all117 instructions/407 bytes of update,
all13/42 of draw and both instructions/3 bytes of each last callback. Each ends
at its actual RET before INT3 padding; there are no unknown/interior bytes. A
complete text fixed-control scan and raw pointer scan of all PE sections find
no external interior destinations. These four inventory gaps are now explicit
reviewed candidates, with conservative indeterminate origins. That records these
known gaps; it does not prove exhaustive executable or original-author coverage.

4103F0 returns1 immediately for signed current>=16 before reading scale or
modifying data. Otherwise, a new integer frame fades alpha of points[0,current)
by16 with saturation at zero, obtains an actual RNG32 unit float, stores
radius=float(unit*8.0+8.0), and calls the actual XY polar owner for points[current].
It adds the previous point XY with float stores, then obtains a second actual
signed-unit float, stores float-pi multiplication, divides that stored float by
double10 and adds the resulting float through actual `AddAngles`. It does not
sample/interpolate skipped frames. The inlined timer protocol always records
previous=current; strictly0.99f<scale<1.01f increments current with i386 wrapping
and fraction by double1 independently, otherwise stores float(scale+fraction)
before CRT integer conversion. Equal-frame calls still advance time but do not
fade, sample RNG or create a point. Zero time scale generates once on an initially
new frame, then remains frozen. Negative/out-of-domain indices are not repaired.

`SecondaryTrailUpdate.cpp` supplies the full owner. Cold primary ownership is
**401/native407** with complete decoding of **18** fields:17 unique canonical
bindings, and unnamed float-pi at+232 explicitly unbound. All actual RNG/angle/
polar/conversion services remain linked; native register/frame/point cursor/FP
scheduling and the unnamed field remain nonexact. Strict complete-size rejection
confers no exact credit. The checked header's method declaration also triggered
an explicit affected initializer cold replay: complete310, all9 fields and the
same22 color-loop differences. No historical header cohort was rebuilt.

4108E0/30 is byte-identical to separately owned 43ACC0 but remains its own
original function. Both are exact as the inline-asm FSINCOS primitive; see [the knowledge base](KNOWLEDGE_BASE.md#duplicate-body-owners-trace-hooks-and-standard-abi-leaves).

The real-CRT fixture joins actual initialization through all15 generated points
to completion at unit and half speed, in both lock modes. It verifies exactly62
RNG16 steps, point lengths, retained origin, full timer/record contents, final
colors and inert repeated completion. Targeted checks also pass exact initial
point/angle/seed, alpha below/equal16 saturation, equal-frame suppression, frozen
clock and independent current/fraction advancement. The final test source list
was relinked without an unnecessary VM-construction object; all owned providers
remain real. Only the changed test TU was rebuilt for the final lifetime cases.
These are bounded owned-graph checks, not original-game frame/runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-trail-effect --unit secondary-trail-point-polar
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-trail-effect
scripts/repo-python scripts/compare-linked-function.py --unit secondary-trail-point-polar
scripts/repo-python scripts/test-secondary-trail-effect.py
```

Completed families and raw update/polar/initializer reviews are removed after
checkpointing. Next source actual draw410590 through existing real world-state/
polyline providers and the two actual3-byte callback owners, then general creator.


## Actual drawing and the two native empty callbacks

`SecondaryTrailDrawing.cpp` supplies410590/42 through actual world-state,
polyline and flush owners. It captures renderer and generated-data pointer
before applying world state, then reads the captured record's current count and
colors after that call. The polyline owner independently captures the then-current
global renderer. This distinction remains observable when SDK calls mutate the
VM slot, old record or global renderer. The source does not clamp point count,
skip zero, or substitute a drawing provider.

Cold complete primary PE/MAP/PDB ownership is42 bytes with all3 decoded linked
fields uniquely bound at native offsets+1/+14/+34. Full replay retains8 different
bytes at+18/+20/+24/+25/+26/+27/+30/+32. These are polyline argument setup: native
ECX points/EDX colors/stack count versus current private EDX points/stack colors/
EAX count. The existing lower provider's declaration/context remains a frontier;
no fake ABI or padding is added to the caller. There is no exact credit for this
owner despite matching size and all field destinations.

A separate real-CRT fixture links actual world-state, polyline and flush, with
only the external D3D device interface prepared by the test. It passes real
pending-quad submission before the line, blend/factor/filter/cache updates,
read-only VM/trail storage, strict capacity equality, native zero-count unsigned
-1 submission and SDK-time mutation of global renderer/generated-data/count/color.
The mutation example verifies capture/reload order through both actual owners;
no owned Flush or world-state stub is used. This does not prove a real D3D/game
runtime or complete reconstructed scheduling.

The actual4105C0 and4105D0 owners each consist solely of `xor eax,eax; ret`.
`SecondaryTrailCallbacks.cpp` reconstructs those separate return-zero release and
event bodies. They are original descriptor type1/5 entries established by pointer
and boundary review, not fixture replacements for missing behavior. The generated
allocation is independently freed by actual VM removal. Their native inputs are
unused; the source keeps the observed release/event roles, without claiming the
original nominal C++ declarations.

Each selected normal-COFF unit has one complete3-byte COMDAT, a current cold
source/tool/target receipt, zero relocations and zero differences across every
byte. Both enter the exact ledger after the existing boundary/origin review.
Their source-semantic nonaccess/read-only/null-input checks pass in the actual
CRT drawing fixture. Exact credit is confined to those two3-byte bodies; it does
not extend to initializer/update/draw, the descriptor table, creator or product.

```bash
scripts/repo-python scripts/build-match-unit.py --unit release-secondary-trail-effect --unit handle-secondary-trail-event --unit draw-secondary-trail-effect
scripts/repo-python scripts/compare-coff-function.py --unit release-secondary-trail-effect
scripts/repo-python scripts/compare-coff-function.py --unit handle-secondary-trail-event
scripts/repo-python scripts/compare-linked-function.py --unit draw-secondary-trail-effect
scripts/repo-python scripts/test-secondary-trail-drawing.py
```

The two COFF comparisons are exact; drawing remains an8-byte mismatch. Completed
families/receipts and raw drawing/callback reviews are removed after checkpointing.
The actual type1 initializer/update/draw/release/event bodies are now supplied.
Next reconstruct the general324-byte creator, its canonical descriptor provider
and remaining initializer/hook domains before closing controller/state recursion.


## General retained-effect creator source

`SecondaryEffectFactory.cpp` supplies40FBE0/324. The reconstruction returns the
existing four-byte `AnimationVmId` by value: VC9 naturally emits the observed
hidden output address/type/input stack layout, returns that address in EAX and
uses RET12. This is an evidence-backed representation, not a claim about the
original nominal C++ declaration. The input is generic `const void *`: type0's
40FD40 initializer copies a52-byte payload, so a universal CameraVector contract
would overstate the known type1/type5 position role.

The source captures existing43D4 owner and the selected24-byte descriptor, reads
script before zeroing the returned ID, and preserves unchecked indexing. Script
>=0 calls actual ANM creation with layer23/null position/zero flags, reloads the
global renderer for lookup, clears the result on missing lookup but still invokes
any initializer and writes all four VM hooks. Descriptor fields are loaded after
the actual initializer call. The source does not invent missing-VM protection.
Script-1 value-initializes a32-byte node with actual operator new, appends to the
existing owner+18 sentinel and constructs the actual16-by-16 stage mesh before
copying update/draw pointers. Other negatives return zero without accessing file
or input. Native allocation/EH sequencing follows the ordinary C++ expressions;
allocation-failure and exception fault injection are not claimed by the fixture.

The writable descriptor storage at canonical4AF160 is declared as an external
unsized array. Its original seven-row data definition and other callbacks remain
separate work. The fixture prepares a writable input prefix: row1 has the actual
original type1 script and all five real callbacks; row0 is controlled branch input
for absent initializer/other negative/mesh cases. These prepared values do not
reconstruct or accept the original initial table. The typed callback views retain
genuine VM/input/event roles; casts bridge already maintained i386 callback views
without adding dummy register parameters or replacing owned behavior.


The final generic-input cold context owns one complete **320/native324** primary
PE/MAP/PDB contribution, with a current receipt and exhaustive **12** uniquely
bound fields, including its own CIL static EH handler. Natural by-value return
emits the observed hidden-result prologue, node value-initialization, allocation/
constructor unwind structure and RET12. ANM private input/result materialization
and append node ECX versus native EDX remain concrete frontiers; native324 is
still the full acceptance target and the strict size guard rejects this context.
No prefix, masked comparison or exact row is added. Initial typed-XYZ diagnostics
were replaced by this final generic-input producer before checkpointing.

The60-TU actual-CRT fixture passes both locking modes. Actual type1 creation
selects script0, runs the real216-byte initializer, installs all five actual hooks,
invokes the stored update pointer through15 generated points/62 RNG16 steps and
then calls actual VM removal/release/data cleanup. ID/file/RNG/VM/position/owner/
descriptor retention checks pass. Controlled descriptor inputs also cover absent
initializer, script-2 without owner/input access, disabled mesh plus tail append/
hook copying, and enabled16-by-16 mesh with all15 actual ANM rows (script81/layer28).
The real binding-block destructor and VM removal clean up those resources.

Every owned ANM/interpreter/pool/lookup/mesh/RNG/angle/drawing/lifecycle provider
in that fixture is maintained source; external SDK math forwards through Wine.
The fixture used the final generic-input COFF symbol and current source objects.
It does not supply the original seven-row descriptor initializer, other callback
domains, resource loading, original runtime or whole-product closure. Next fill
those actual descriptor families, beginning with type5's alternate trail and
shared already-sourced hooks, then type0/type2 before the larger3/4 families.
The concrete controller can subsequently use that supplier with state/creator.

```bash
scripts/repo-python scripts/build-match-unit.py --unit create-secondary-retained-effect
scripts/repo-python scripts/compare-linked-function.py --unit create-secondary-retained-effect
scripts/repo-python scripts/test-secondary-effect-factory.py
```

The comparison is an expected complete-size rejection. Completed creator
comparison/test families and raw creator review are removed after checkpointing.
Pending concrete controller evidence remains private until retained in source.


## Type 5 green trail initializer is complete exact

`SecondaryGreenTrailEffect.cpp` now supplies4105E0/308 with the same actual216-byte
allocation/RNG/timer/XYZ/layer13 protocol as type1. Its base color is0xFF40FF00:
first8 blue bytes are255-32*i; last8 alpha bytes are255-16*fade. It uses the already
sourced actual update/draw/release/event owners from descriptor type5. No new data
layout or owner allocation is invented, and type1's22-byte frontier is unchanged.

Focused canonical-byte recursive review reaches all85 instructions/308 bytes,
ending at RET before12 INT3 bytes. The raw pointer at4AF1DC is the only observed
entry reference; a complete fixed-control scan finds no outside direct call or
interior destination. Existing conservative boundary/origin classifications
remain valid; actual callback role does not establish original authorship.

The cold pinned VC9 /GL context produces one complete308-byte primary PE/MAP/PDB
owner, a current receipt, exhaustive9 uniquely bound fields and **zero differences**
across the entire target extent. These cover actual malloc/memset, RNG/global,
float unsigned correction, unit/one/float-pi constants and timer scale. All fixed
local branches, fastcall inputs and required callee bindings remain intact. This
selected unit enters the exact ledger; no partial or masked comparison is used.

The expanded real-CRT fixture passes both locking modes with exact full216-byte
contents, the explicit16-color green ramp, complete VM-byte retention, low/high-
bit RNG/angle bits, NaN payload/negative-zero/infinite-Z input, VM-offset input
aliasing, and actual shared update through15 new points/62 RNG16 steps to inert
completion at unit and half speed. The earlier type1 examples remain in that
same fixture. This adds no reconstructed initial-table, bootstrap or original-
runtime claim. Next fill type0/type2 families, then3/4 and the original descriptor
initializer before controller/state integration.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-secondary-green-trail-effect
scripts/repo-python scripts/compare-linked-function.py --unit initialize-secondary-green-trail-effect
scripts/repo-python scripts/test-secondary-trail-effect.py
```

The selected comparison is exact. Completed green-trail comparison/test families
and their receipts are removed after checkpointing; cold-build only this selector
before its next replay.


## Type 0 motion initializer preserves publication before copy

`SecondaryMotionEffect.cpp` supplies40FD40/129, the initializer pointer in actual
rows0/6 at4AF164/4AF1F4. The-1 mesh path does not invoke that row6 pointer. Complete
canonical-byte review reaches44 instructions/129 bytes with one actual operator
new call and one RET, followed by15 INT3 bytes. Preceding40FD30/3 and following
40FDD0/1 are separate bodies. Full fixed-control/raw-pointer scans find no external
interior references. This known inventory gap is now an explicitly reviewed
candidate with conservative indeterminate origin; original nominal class/copy
operator declarations remain unknown.

The initializer allocates the existing52-byte motion footprint through actual
operator new, publishes its address to VM+478 **before** copying input, copies
both XYZ aggregates and all six scalar floats plus flags, then copies the new
record's position to VM offset and returns zero. It leaves layer and every other
VM byte intact and does not release the previous data slot. The source uses an
ordinary field-copy assignment with a checked52-byte derived view, preserving the
native aggregate-versus-scalar distinction. Constructing a fully copied temporary
before publishing, or replacing the operation with a three-float position copy,
would lose native behavior. Input may alias the VM offset or generated-data slot;
the latter observes the newly published pointer as the first copied word.

Cold complete primary PE/MAP/PDB ownership is129 bytes with one uniquely bound
operator-new field at+9. Full replay retains14 differences at+56..+69: the same
independent first-position preload, scalar float stores and caller stack cleanup
are scheduled in a different order inside that region. All bytes are compared;
no exact credit follows from the equal size or remaining matching regions.
Natural source is retained without fake register declarations or inserted code.

The real-CRT fixture passes complete52-byte copy, VM/surrounding-byte retention,
finite/quiet-NaN/infinite/signed-zero data, unchanged prior data, VM-offset alias
and generated-slot alias. It verifies early publication rather than weakening
alias cases to fit the source. No owned provider is replaced; allocation failure,
invalid pointers and original runtime are separate domains. Neighbor40FDE0/77
copy,40FE30/51 motion update and40FE80/121 private-register clone remain separate
unaccepted gaps; they are not included in this129-byte mapping.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-secondary-motion-effect
scripts/repo-python scripts/compare-linked-function.py --unit initialize-secondary-motion-effect
scripts/repo-python scripts/test-secondary-motion-effect.py
```

The comparison remains a14-byte mismatch. Completed motion-effect families and
receipts are removed after checkpointing. Next type2's410720/187 initializer,
4107E0/87 update,410840/72 draw and real410890/3 plus4108A0/3 callbacks. That update
calls the actual general creator **twice with type1** on a new integer frame; do
not infer alternating1/5 from the adjacent green-trail descriptor. Then continue
larger3/4 families and the original data provider before controller integration.


## Type 2 pulse initializer is cold complete exact

`SecondaryPulseEffect.cpp` supplies410720/187. The checked44-byte record is XYZ
at0, stage timerC, radius20, center ARGB24 and edge ARGB28. The source publishes
actual malloc storage before clearing it and reading input, stores float(X+32.0+
192.0), float(Y+16.0) and Z, initializes actual stage timer to0 (previous-1), radius
128, center0x40FF0000 and edge0x00FF00FF, then copies translated XYZ to VM offset,
sets layer13 and returns zero. It does not add a null/allocation guard or release
the old generated-data pointer.

Cold pinned VC9 /GL produces one complete187-byte primary PE/MAP/PDB owner with
a current receipt, exhaustive7 uniquely bound linked fields and zero differences
across every target byte. Actual malloc/memset, the three double translation
constants, timer scale and float128 are bound at canonical destinations. The
existing boundary/origin review and focused52-instruction recursive span/neighbor/
reference review agree. This selected unit enters the exact ledger; it does not
accept the later update/draw providers or original nominal class/authorship.

The actual-CRT fixture verifies all44 record bytes, exact timer/color state,
complete VM/surrounding-byte retention outside data/offset/layer, translation,
quiet NaN/infinite/signed-zero input, prior-data retention, input alias at VM
offset and input alias at the generated-data slot. The last case starts with an
old-slot float value distinct from the new pointer, so a stale prepublication
read would fail. Actual timer/easing sources are linked, with no owned substitute.

Focused canonical-byte recursive review also accounts for34 instructions/87
bytes at4107E0,25/72 at410840 and2/3 each at410890/4108A0. Each reaches its own RET
before INT3 padding. The five pointers4AF194..4AF1A4 target the initializer/update/
draw/release/event entries respectively; full fixed-control/raw-pointer scans
find no outside interior targets. The four callback inventory gaps are now
explicit reviewed candidates, with conservative indeterminate origins and no
source/exact credit until their bodies are supplied.

The actual update captures record data and returns1 for signed current>=50 before
reading scale or mutating anything. On current!=previous it calls the real general
creator twice with type1 and the same captured XYZ. Every nonterminal call then
stores float(radius-double1.5), wraps the edge alpha byte by+3, and calls actual
`AdvanceStageTimer` on the record+C timer. Radius/alpha changes occur even on equal
integer frames or frozen time; there is no radius lower clamp. It reloads record
fields after both actual creation calls rather than snapshotting mutable data.

The actual draw captures renderer/data before real world-state application,
then reloads the global renderer and current XYZ/radius/colors to call actual
`DrawScenePrimitive15` with angle0, count32 and the native center/edge order. No
bounds, alpha or radius guard belongs in that wrapper. The3-byte release/event
owners are the actual separate return-zero entries, not missing behavior to be
replaced by fixture callbacks.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-secondary-pulse-effect
scripts/repo-python scripts/compare-linked-function.py --unit initialize-secondary-pulse-effect
scripts/repo-python scripts/test-secondary-pulse-effect.py
```

The selected initializer comparison is exact. Completed initializer/fixture
families and receipts are removed after checkpointing. Next source the real87/
72/3/3 callback set and test through actual creator/trails/world-state/circle/
flush providers before larger descriptor families or controller integration.


## Complete type 2 callback source and exact drawing

`SecondaryPulseUpdate.cpp` now supplies the full87-byte native behavior through
two actual `CreateSecondaryRetainedEffect(1,position)` calls and actual timer
advance. The active branch remains signed current<50; terminal returns1 before
reading scale or changing data. The first guard-form candidate placed terminal
handling first. The retained natural active-branch form follows native block
order, but its cold primary is still **86/native87**, with exhaustive **4** uniquely
bound fields. The compiler caches current for both comparisons; native compares
memory then loads current again. Hidden-result scratch registers also differ.
The strict complete-size check rejects it. No volatile qualifier, fake ABI,
padding or partial comparison is used to suppress that frontier.

The expanded actual-CRT creator fixture installs all five real type2 callbacks,
then exercises the real pulse -> creator -> type1 trail -> VM removal graph in
both locking modes. The timing examples produce these final values:

| Scale | Nonterminal calls | New-frame emissions | Child trails | Radius | Edge alpha |
| --- | ---: | ---: | ---: | ---: | ---: |
| 1 | 50 | 50 | 100 | 53 | 150 |
| 0.5 | 100 | 50 | 100 | -22 | 44 |
| 2 | 25 | 25 | 50 | 90.5 | 75 |
| 0 | 86, still active | 1 | 2 | -1 | 2 |

Each emission creates type1 twice; every child has the translated pulse XYZ,
actual blue-trail initializer data, script0/layer13 and actual update pointer.
File/ID/RNG counts agree (two RNG16 steps per child initialization). Half speed
changes radius/alpha twice per integer frame, double speed does not backfill
skipped frames, and a frozen clock still shrinks/wraps after its first emission.
Terminal checks pass with a null scale pointer and unchanged complete data,
requests and RNG. Actual release/removal cleans the pulse and all children.
The executed update/test objects are newer than the final retained sources;
no stale guard-form executable is substituted for this validation.

`SecondaryPulseDrawing.cpp` supplies410840/72 through actual world-state, circle15
and flush. Cold complete primary PE/MAP/PDB ownership, current receipt and all
**4** canonical fields replay with **zero differences** across the complete72
bytes after boundary/origin review. Both renderer loads, captured data, field
reloads and native circle calling convention remain exact. This selected unit
enters the exact ledger; lower world/circle implementation frontiers remain open.

Its independent actual-CRT drawing fixture links all owned providers, with only
the external D3D device interface prepared by the test. It verifies real queued-
quad flush followed by all34 fan vertices/32 segments, center/edge order, cardinal
points/seam, Z/RHW, caches/counters, zero/negative radius and SDK-time mutation of
global renderer, generated-data slot and captured old data. The packet observes
the changed old record and new renderer, proving capture/reload order. No owned
world-state, primitive or flush stub is used, and no real GPU/runtime equivalence
is claimed by those SDK packet checks.

The real410890/3 release and4108A0/3 event bodies in `SecondaryPulseCallbacks.cpp`
each pass cold normal-COFF full COMDAT, current receipt, zero relocations and zero
differences. These actual type2 descriptor entries are accepted exact after the
prior review. Their read-only/nonaccess/null-input examples pass, and the creator
fixture invokes the installed event and release roles through actual VM cleanup.
They do not replace any missing owned behavior; VM removal owns generated memory.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-pulse-effect --unit draw-secondary-pulse-effect --unit release-secondary-pulse-effect --unit handle-secondary-pulse-event
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-pulse-effect
scripts/repo-python scripts/compare-linked-function.py --unit draw-secondary-pulse-effect
scripts/repo-python scripts/compare-coff-function.py --unit release-secondary-pulse-effect
scripts/repo-python scripts/compare-coff-function.py --unit handle-secondary-pulse-event
scripts/repo-python scripts/test-secondary-effect-factory.py
scripts/repo-python scripts/test-secondary-pulse-drawing.py
```

Only update is an expected strict-size rejection; draw and both empty callback
comparisons are exact. Completed comparison/test families and receipts are removed
after checkpointing. Descriptor types0/1/2/5/6 now have their actual initializer/
hook bodies supplied; their original initial data definition remains open. Next
review/source actual3/4 families, retain the complete original descriptor provider,
then join the concrete controller with state/creator/ending. Bootstrap, original
runtime, native product and unrelated exact frontiers remain separate obligations.


## Type 4 emitter initialization is exact; type 3 precedes emission closure

`SecondaryRibbonEmitter.cpp` supplies46A250/170 with a checked48-byte record:
XYZ0, timerC, offsets20/24 and speeds28/2C. It publishes actual malloc storage
before clearing it, resets offset1 then offset0, sets speeds+18/-18, copies raw
input XYZ, initializes the actual timer to0, copies XYZ into VM offset and clears
VM mask2. It retains layer and every other VM byte, with no old-data release or
new allocation/null policy. Coordinate copying is untransformed and bitwise;
it must not reuse the pulse's translation arithmetic.

Cold pinned VC9 /GL complete170-byte primary PE/MAP/PDB ownership, current receipt
and all5 canonical fields replay with zero differences after the existing and
focused boundary/origin reviews. All51 instructions are recursively reachable,
ending at RET before6 INT3 bytes. The only observed entry pointer is4AF1C4;
full fixed-control/raw-pointer scans find no external interior targets. The unit
enters the exact ledger without claiming original nominal classes or authorship.

Actual-CRT full48-byte data/VM/old-data tests pass finite and raw signaling/quiet
NaN/negative-zero payloads, VM-offset alias and generated-slot alias. The latter
checks both early new-pointer publication and copying the old flag word into
position.Y before VM mask2 is cleared. The expected VM image changes only data,
offset and that mask; layer is preserved. Actual timer/easing sources are linked.
No original-runtime, fault-injection or full emitter execution claim follows.

Target-attested local call review establishes the remaining dependency order:

```mermaid
flowchart LR
  A[Angle and XY leaves] --> B[Type 3 ribbon update]
  C[Area and motion owners] --> B
  D[Type 3 ribbon initialization] --> E[Type 4 emission update]
  B --> E
  F[Type 4 initialization: exact] --> E
  E --> G[Original descriptor provider]
  G --> H[Controller and state/creator integration]
```

Type3 initialization469750/1511 uses actual normalization twice and circular-area
creation in addition to malloc/memset. Its malloc extent is418h, with an initial
12-point history and24 render vertices; raw first-input/clearing order and FP
footprints still need full source review. Type3 update469D40/1236 uses the already
sourced motion/angle owners, CRT atan2 and three missing leaves. Actual42E770/101
and46A520/101 are byte-identical to the separately owned exact465280 angle-difference
body, including their fixed constants/branches. Their source and acceptance must
remain separate owners. Actual46A4A0/30 is the XY polar leaf; existing similar
polar sources do not automatically grant it exact credit. Canonical4937AA already
has the maintained `__CIatan2` binding; reuse that role rather than the decompiler's
incorrect integer-call hypothesis.

Type4 update46A300/368 depends on real type3 through the general creator, so its
full execution gate follows type3. Raw native review confirms: signed current<300
captures current VM offset; a new frame divisible by4 queues positioned sound28,
then creates type3 twice from a six-float payload. It uses offset1 before updating
it by speed1 and inverts speed1 when the updated absolute offset reaches24. After
the first real creation call, it uses/updates offset0 but tests **offset1 again**
before inverting speed0. Do not repair that second test to offset0. Angle payload
is stored float negative-half-pi; the trailing XYZ is the current reference
position. It reloads fields between real calls and always advances the actual
timer on nonterminal calls. These are retained raw findings, not source acceptance
for the pending1511/1236/368-byte owners or their draw/release/event gaps.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-secondary-ribbon-emitter
scripts/repo-python scripts/compare-linked-function.py --unit initialize-secondary-ribbon-emitter
scripts/repo-python scripts/test-secondary-ribbon-emitter.py
```

The selected initializer comparison is exact. Completed initializer/fixture
families and receipts are removed after checkpointing. Pending type3/4 hypotheses
remain private; next supply their angle/XY leaves, then ribbon initialization/
update and actual emitter update/hooks before the original descriptor provider.

## Type 3 angle and XY prerequisites are exact

The separate physical owners42E770/101 and46A520/101 now have natural C++
source as `SecondaryRibbonSegmentAngleDifference` and
`SecondaryRibbonReflectionAngleDifference`. Each applies at most one turn
correction, comparing against double(float pi) and preserving the subtraction
tree and float return. Their shared bytes with465280 did not grant acceptance:
each independent cold producer passes complete primary PE/MAP/PDB ownership,
current receipt, all3 canonical linked fields and zero differences. Fixed local
branches and RET8 remain part of those comparisons.

The actual46A4A0/30 pair owner is also cold complete exact, with no linked fields.
The first ordinary `sin/cos` candidate was34 bytes: ESI destination and separate
`__CIcos`/`__CIsin` calls at+5/+20, fully decoded over its complete owned extent.
It was rejected. The retained source uses the explicit paired x87 primitive
already used by the independent generated-animation pair owners. FSINCOS,
unrounded multiplication and final float stores preserve the observed operation;
the compiler supplies the native ECX spill, stack inputs and RET8. No copied
target bytes, padding or fabricated ABI was introduced. Final cold replay covers
all30 bytes with zero differences, and the final source was executed by the CRT
fixture after this change.

Fresh target-attested read-only review confirms34/11/34 instructions, complete
101/30/101-byte boundaries, terminal returns, following INT3 padding and no
external interior references.42E770 is also called from438E80; the source role
name does not imply exclusive ribbon ownership.46A520 and46A4A0 have direct
callers in469D40. Existing reviewed classifications stay intact, including
indeterminate original authorship and nominal classes.

The actual-CRT math fixture passes both angle owners at equality/adjacent-float
pi boundaries, positive/negative corrections, large one-turn-only results,
signed zero, NaN and infinities. The actual pair passes cardinal/negative radius,
multiply-before-rounding, signed-zero, NaN and surrounding canary checks. These
are bounded source checks, not original-game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit secondary-ribbon-segment-angle-difference --unit secondary-ribbon-reflection-angle-difference --unit secondary-ribbon-polar
scripts/repo-python scripts/compare-linked-function.py --unit secondary-ribbon-segment-angle-difference
scripts/repo-python scripts/compare-linked-function.py --unit secondary-ribbon-reflection-angle-difference
scripts/repo-python scripts/compare-linked-function.py --unit secondary-ribbon-polar
scripts/repo-python scripts/test-secondary-ribbon-math.py
```

All three selected comparisons are exact. Completed generated families and
receipts are removed after checkpointing. Next reconstruct469750/1511 ribbon
initialization, then469D40/1236 update and46A300/368 emission through the actual
providers. The initializer's vertex stride is28 bytes:24 vertices occupy2A0h;
its12-point XYZ history follows. Read-only constants confirm startY464,
phase numerator128 and circular-area radius20/scalar-3. Preserve the actual
input-publication/clearing order, area guard and forward history fill. Original
descriptor data, controller/state/creator cycle, product and runtime remain open.

## Complete type 3 ribbon initialization source

`SecondaryRibbonEffect.cpp` supplies the full469750/1511 initialization behavior
with checked418h storage:24 vertices at0 (1Ch each),12 XYZ history points2A0,
34h motion330, opaque90h at364, timer3F4, reference XYZ408 and area pointer414.
The six-float input is X/Y/angle followed by reference XYZ. Original nominal
types remain open; physical checks do not establish original class organization.

Actual malloc storage is published into the VM before the first input read.
The first XYZ aggregate is captured before memset, its Z is reset to0 and Y to464.
Reference XYZ is copied after clearing. VM offset and motion position receive
the captured head, then input.angle is reread and passed through NormalizeAngle
twice with a float argument between calls. Consequently an input overlapping
VM offset observes its newly written Z=0 as the angle. Snapshotting all six
inputs up front would change native behavior. Raw aggregate copies also retain
signaling-NaN coordinate bits; individual FP assignments are unsuitable here.
Speed becomes32. The forward history fill propagates head through all12 points,
without passing overlapping ranges to memcpy.

When the actual references global is nonnull, the real circular-area allocator
receives motion position, radius20, scalar-3, frame999 and damage10. The returned
area is retained, mask2 cleared, width128 and height24 assigned. The guard is on
the references owner only; no new pool-exhaustion/null policy is introduced.
VM pointCount at3FC becomes12. Sequential vertex pairs retain raw history XYZ,
RHW1 and white RGB. Their alpha ramps are255-floor(i*255/12) and192-floor(i*192/12).
Left U uses VM offsetU+corner0.U; right U uses offsetV+corner1.U, preserving the
actual64/84 field choices. Both V values start at0 and advance by128/speed after
each pair. The actual timer is set to0. Layer, flags, old generated storage and
every other VM byte are retained.

Fresh read-only review accounts for all437 recursively reachable instructions
and1511 bytes, fixed local destinations,9 trailing INT3 bytes and no exterior
control entries into the owner. Exhaustive raw section pointer scanning finds
only descriptor slot4AF1AC pointing to the entry, with no interior pointers.
Existing reviewed boundary and indeterminate origin classifications are retained.

The real-CRT fixture links actual area, normalization, timer and easing owners.
Complete418h data and VM+canary images pass guarded startup and real-area paths,
raw signaling/quiet NaN and signed zero, offset alias, generated-slot alias and
old-data retention. The occupied first area is skipped; the second is initialized,
and the rest of the full owner/128-record image stays unchanged. Fixed expected
alpha tables, U/V values and all history points pass. A300-radian case checks the
two bounded normalization calls against the final float bits BFCBE378; one call
would still leave its angle above pi. No game-runtime equivalence is claimed.

The retained indexed-pair source has a cold complete1562/native1511-byte primary
PE/MAP/PDB contribution and current receipt. Its complete decoding has14 fields,
each assigned uniquely to the corresponding canonical symbol; constant bytes
are checked against the original data. The original14-field manifest is retained.
The strict native-size comparison rejects the unequal complete contribution,
without prefix or masked credit. The timer global at candidate+1516 is outside
the native1511-byte extent and is still included in the diagnostic full-owner
decode; no shortened comparison hides that field.

| Field | Candidate offset | Native offset |
| --- | ---: | ---: |
| malloc / memset | 17 / 60 | 17 / 60 |
| start Y | 66 | 66 |
| NormalizeAngle calls | 155 / 164 | 155 / 164 |
| speed / references global | 184 / 209 | 180 / 209 |
| area scalar / radius | 232 / 258 | 229 / 255 |
| actual area allocator | 267 | 264 |
| width / height | 273 / 304 | 270 / 301 |
| phase numerator / timer scale global | 344 / 1516 | 338 / 1465 |

The first scalar-coordinate candidate was1567 bytes and used FP coordinate
loads/stores; aggregate XYZ source restores raw moves and the native input
snapshot. A context exposing only initializer calls allowed LTCG to specialize
the real area's frame/damage/owner arguments and omit its native pushes.
The retained diagnostic probe also exposes the actual area interface with
independent dynamic inputs, preserving those real arguments. An explicit
sequential vertex/history cursor experiment expanded to1581 bytes and a1Ch
local frame; it was rejected in favor of the indexed source's native14h frame.
The remaining frontier is instruction/UV scheduling, history destination
addressing and the vertex cursor's displacement choices after natural unrolling.
No inert operations, invented ABI or size tuning is used to obtain acceptance.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-secondary-ribbon-effect
scripts/repo-python scripts/compare-linked-function.py --unit initialize-secondary-ribbon-effect
scripts/repo-python scripts/test-secondary-ribbon-effect.py
```

The selected comparison is an expected full-size rejection; the real-CRT source
checks pass. Completed generated families and receipts are removed after
checkpointing. Next source469D40/1236 update using actual motion, ribbon angle/XY,
area and CRT atan2 providers, then real type3/4 empty hooks and46A300/368 emission.
The original descriptor provider and controller/state/creator cycle follow.

## Complete type 3 update and real source lifetimes

`SecondaryRibbonUpdate.cpp` supplies469D40/1236 through actual motion, all three
angle owners, the real XY pair and CRT atan2. Signed current>=30000 clears the
retained area's active bit, nulls it and returns1 before reading scale or shifting
history. Otherwise history is shifted backward, motion advances in its Cartesian
or polar mode, actual composition/quantization runs and the new head is captured.
The horizontal difference from reference is rounded to float before fabs and
reflection at ordered absolute>=40. Reflection changes angle, without clamping
position. A tail Y<=0 returns1 before area/vertices/timer; this path does not
clear an outstanding area. Do not merge these two termination protocols.

The optional area receives history point2 and the float atan2 direction from
head to point1. Its active bit is cleared and pointer nulled only below Y=-64;
equality retains it. V phase starts at float(-current*speed/128), using native
32-bit negation, then adds1 repeatedly while negative. No fmod replacement or
global time-scale multiplication belongs in movement or texture phase.

Point angles use separately float-rounded XY differences and float atan2 results.
Endpoints use the actual angle-difference owner/half-pi rules. Interior points
average normalized directions, then flip by pi when the normalized signed
difference is ordered <=0, including equality. Unordered comparisons do not
flip. Actual XY polar radius12 offsets the left/right pair around X+32+192 and
Y+16. U, RHW and colors are retained. Each pair shares V; phase advances speed/128
after each point. The inlined timer keeps previous/current/fraction separate,
uses the strict float-rounded0.99/1.01 interval and stores float fraction before
the slow conversion, as the native byte review requires.

Final cold pinned VC9 /GL primary PE/MAP/PDB ownership and current receipt cover
the complete1236-byte candidate. All37 linked fields are decoded:36 have unique
canonical symbol assignments and constant-byte checks; double(float pi) at+839
has matching data bytes but no unique MAP public and remains unbound. The native
37-field manifest is retained. Strict replay rejects field disagreement; equal
size grants no exact credit. A full diagnostic with only those36 bindings still
has856 differing byte positions, including the unresolved field. Register
allocation, the motion pair's private ESI versus native ECX input, instruction
scheduling and local branch positions remain open.

The first guard-form diagnostic allowed LTCG to use EAX for the callback and
was1212 bytes. Exposing the actual address-taken callback role in the probe and
using the native active-branch source restores ECX, aligned frame and terminal
block ordering. Explicit float fabs retains the native float40 constant. Indexed
vertex pairs then gave1233 bytes with a14h local frame. The retained independent
left/right cursors restore the native18h local frame and extra EBP preservation,
and yield1236 bytes; allocation/scheduling still differs. No fabricated callback
parameters, padding, forced registers or target bytes are used.

Fresh read-only review covers all357 reachable instructions and1236 native bytes,
fixed local branches, trailing INT3 and the sole raw entry pointer4AF1B0. Whole-
text fixed-control and exhaustive section-pointer scans find no exterior interior
references. Existing reviewed boundary and conservative origins remain intact.

The actual-CRT fixture links13 real owned provider TUs plus its test TU. It passes
all24 straight-path vertices,12 shifted history points, U/RHW/color retention,
VM+canary retention, independent timer fraction/current, a zero-difference turn
that must flip, both40-pixel reflection signs and unordered-reference skipping.
Area tests check exact-64 retention, below-64 retirement and full retained area
bytes. Distinct terminal tests use a null scale pointer to prove short-circuit
order. Polar motion and negative-frame phase examples also pass.

Real initialization/update lifetimes at scales1,0.5,2 and0 all retire their area
on update19 and terminate from the tail on update26; the guarded no-area startup
path also passes. Movement continues at frozen time. Each shifted Y is checked,
alongside V phase, all retained vertex attributes, VM image, area position/angle
and the25 nonterminal timer advances. These calls do not execute the original
game or its scheduler, and do not close original-runtime equivalence. Final
retained source objects are recompiled/relinked and executed after the cursor
change. The affected initializer header replay stays1562/native1511 with all14
fields independently assigned; its existing frontier is unchanged.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-ribbon-effect --unit initialize-secondary-ribbon-effect
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-ribbon-effect
scripts/repo-python scripts/compare-linked-function.py --unit initialize-secondary-ribbon-effect
scripts/repo-python scripts/test-secondary-ribbon-update.py
```

Both comparisons retain their documented rejection. Completed generated test/
comparison/review families and receipts are removed after checkpointing. Next
supply the actual3/4 draw/release/event owners and46A300/368 emission with real
creator/type3 execution before retaining the original descriptor data provider.

## Actual type 3/4 draw, release and event entries are exact

`SecondaryRibbonCallbacks.cpp` now supplies the six separately owned native
descriptor entries in `SecondaryRibbonCallbacks.hpp`:

| Type | Role | Owner / complete extent | Descriptor pointer |
| --- | --- | --- | --- |
| 3 | DrawSecondaryRibbonEffect | 46A220 / 3 | 4AF1B4 |
| 3 | ReleaseSecondaryRibbonEffect | 46A230 / 3 | 4AF1B8 |
| 3 | HandleSecondaryRibbonEvent | 46A240 / 3 | 4AF1BC |
| 4 | DrawSecondaryRibbonEmitter | 46A470 / 3 | 4AF1CC |
| 4 | ReleaseSecondaryRibbonEmitter | 46A480 / 3 | 4AF1D0 |
| 4 | HandleSecondaryRibbonEmitterEvent | 46A490 / 3 | 4AF1D4 |

Each actual body is XOR EAX,EAX; RET followed by13 INT3 bytes. Full raw section
pointer scanning finds only the corresponding entry pointer, and whole-text
fixed-control scanning finds no exterior interior references. These previously
untracked gaps are added with complete reviewed boundaries and conservative
indeterminate origins. Callback roles come from the real descriptor slots;
unused inputs do not establish original nominal signatures, classes or authorship.

One cold pinned VC9 normal-COFF producer supplies six distinct complete3-byte
COMDATs. Each independently passes its target-bound comparison, current source/
tool/header receipt, exhaustive zero relocations and zero byte differences. All
six enter the exact ledger. These are the actual empty hooks, not replacements
for missing owned work: generated-data cleanup remains with actual VM removal,
and the main geometry path is separate from the empty custom draw hook.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-secondary-ribbon-effect --unit release-secondary-ribbon-effect --unit handle-secondary-ribbon-event --unit draw-secondary-ribbon-emitter --unit release-secondary-ribbon-emitter --unit handle-secondary-ribbon-emitter-event
scripts/repo-python scripts/compare-coff-function.py --unit draw-secondary-ribbon-effect
scripts/repo-python scripts/compare-coff-function.py --unit release-secondary-ribbon-effect
scripts/repo-python scripts/compare-coff-function.py --unit handle-secondary-ribbon-event
scripts/repo-python scripts/compare-coff-function.py --unit draw-secondary-ribbon-emitter
scripts/repo-python scripts/compare-coff-function.py --unit release-secondary-ribbon-emitter
scripts/repo-python scripts/compare-coff-function.py --unit handle-secondary-ribbon-emitter-event
```

Completed COFF family and receipt are removed after checkpointing. The preceding
ribbon lifetime fixture proves actual initialization/update behavior; it does not
claim integration of these six newly supplied hooks. Next source46A300/368
emission and extend the real creator/VM-removal graph with type3/4 descriptors
and all actual hooks. Preserve sound28, signed new-frame modulo4 gating, both
real creations and the second bounce's repeated offset1 test. Retaining the
original descriptor initial data follows that graph; prepared fixture rows do
not close the original seven-row provider or product/runtime obligations.

## Complete emitter update and joined type 3/4 creation

`SecondaryRibbonEmitterUpdate.cpp` supplies46A300/368 through actual positioned
sound28, the actual retained-effect creator twice/type3 and actual timer advance.
Signed current<300 copies the current VM offset into the captured48-byte record.
Only a new integer frame divisible by4 emits; negative multiples retain native
signed remainder semantics. Every nonterminal call advances time, including
equal/frozen frames. Terminal handling returns EAX1 before offset, sound, data
or scale access. The decompiler's incidental EDX/high-word result is not a real
64-bit return contract.

Each emission reads position after sound, prepares six floats containing head
X/Y/negative-half-pi and reference XYZ, uses old offset1 in the first head X,
then stores offset1+=speed1 before testing its rounded absolute value against24.
An ordered >=24 inverts speed1 by double-1. The first actual creation precedes
fresh record reads for the second payload. That head uses old offset0, updates
offset0 by speed0, then tests **offset1 again** before inverting speed0. There is
no overshoot clamp or independent second-offset threshold. Aggregate copies keep
the raw reference XYZ/Y bits; all arithmetic and writes remain in the reviewed
order around actual calls.

Cold pinned VC9 /GL full primary PE/MAP/PDB ownership and current receipt cover
the complete365/native368-byte candidate. All10 fields are decoded and uniquely
assigned to canonical source symbols, including constant-byte checks. Strict
complete-size replay rejects the candidate. Native reloads current after the
offset copy before comparing previous; the candidate reuses cached EAX, omitting
one3-byte load. FP scheduling, payload copy registers and real hidden-result
scratch registers also differ. No volatile field, padding, fake parameter or
partial comparison suppresses those frontiers. The native10-field manifest is
retained. Fresh read-only review accounts for all113 reachable instructions,
fixed local branches, entry pointer4AF1C8 and no exterior interior references;
the next byte belongs to the separately reviewed actual draw hook.

The expanded actual-CRT creator fixture links78 TUs, retaining its actual ANM
interpreter/binding, pool/publication/lookup, mesh, trail/pulse, sound, motion,
area, timer and VM removal providers. The five prepared descriptor rows now
include all actual type3/4 hooks and script selectors210/0. They remain prepared
inputs, separate from the original seven-row static supplier. Only external SDK
math is forwarded to Wine d3dx9_40; no owned creation/update/removal provider is
replaced. The fixture schedules each retained child once after each emitter
call, including children created during that call; this is a source example,
not a claim about original-game frame scheduling.

Both locking modes pass the complete joined creation/update/removal examples:

| Time scale | Nonterminal emitter calls | Emissions | Actual child creations |
| --- | ---: | ---: | ---: |
| 1 | 300 | 75 | 150 |
| 0.5 | 600 | 75 | 150 |
| 2 | 150 | 75 | 150 |
| 3 | 100 | 25 | 50 |
| 0 | 86, still active | 1 | 2 |

The skipped-frame example does not backfill missed modulo4 frames. A guarded
no-area startup lifetime also passes. Every new ribbon is checked before its
first update: actual script210/layer23, pointCount12, initial motion/clock,
reference XYZ/head X and all installed hooks. Stored draw/event entries retain
the complete data image, actual update retires the area, and actual VM removal
invokes release then clears the allocation/pool-use slot. All children finish
and all areas are inactive after draining, with no RNG consumption. File/ID
counts, all sound28 pans500, enqueue metadata, exact eight-event +/-36 offset
cycle and timer termination are checked. Sound is queued once per pair.

Asymmetric witnesses distinguish the repeated offset1 check: offset0 advancing
100->107 with offset1=0 retains speed0=7, while offset0 advancing0->7 with
offset1=24 flips speed0 to-7. Negative divisible/nondivisible and equal-frame
examples pass; nonemitting calls still capture fresh VM offset and advance the
timer. A terminal call with null scale and changed VM offset leaves the complete
emitter record and all creation/sound counts unchanged. Existing trail/pulse/
mesh/no-initializer cases also pass in the expanded fixture.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-ribbon-emitter
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-ribbon-emitter
scripts/repo-python scripts/test-secondary-effect-factory.py
```

The selected comparison is an expected complete-size rejection. Completed
comparison/review families and receipts are removed after checkpointing. The
complete active fixture family is retained for immediate supplier integration.
The next original descriptor supplier is now fully specified by native data:
scripts77/0/0/210/0/0/-1, all unknown002 words zero,27 nonnull callback fields.
Types0/6 have only motion initialization, with four null hook slots each. Their
adjacent copy/update/clone gaps are separate owners, not missing table providers.
Retain the real seven-row initial definition and exercise its actual consumers
before concrete controller/state/creator closure; product/runtime stay open.

## Original seven-row descriptor supplier and canonical consumers

`SecondaryEffectDescriptors.cpp` now defines the actual writable initial array
at canonical4AF160, with its checked complete168-byte declaration in
`SecondaryEffectDescriptors.hpp`. The original unsized factory extern remains
compatible. No runtime type-range guard or new initialization routine is added.

| Type | Script | Initializer | Update / draw / release / event |
| --- | ---: | --- | --- |
| 0 | 77 | Motion | All null |
| 1 | 0 | Blue trail | Actual shared trail hooks |
| 2 | 0 | Pulse | Actual pulse hooks |
| 3 | 210 | Ribbon | Actual ribbon hooks |
| 4 | 0 | Ribbon emitter | Actual emitter hooks |
| 5 | 0 | Green trail | Same hook owners as type1 |
| 6 | -1 | Same motion initializer as type0 | All null |

Every unknown002 word is zero. All27 nonnull fields bind real maintained owner
symbols, including the repeated motion initializer and shared trail hooks. The
seven-row extent ends at4AF208, where distinct byte-oriented lookup data begins.
Raw references at40D845,43CE93,447B64 and447BA0 use MOVSX byte indexing into that
next table. The following bytes do not form further callback descriptors.

A cold pinned normal-COFF compilation owns the complete168-byte writable `.data`
contribution at offset0 under the actual array symbol. There is no emitted code
or `.CRT` initializer. All27 DIR32 fields have zero source addends and exactly
the expected nonnull slot offsets; each canonical target resolves through the
maintained source-owner ledger. Replaying every relocation and comparing the
entire168-byte data image gives zero differences. No bytes are masked or copied
from the target into source. This is complete data-provider evidence, not a new
function exact entry, final linked-address proof or native product closure.

The creator fixture now links81 TUs, including the actual supplier plus motion
and green-trail initializers. It no longer defines a replacement descriptor
array. Its entry image is saved once before test mutation and restored for
canonical consumers; deliberately changed/no-initializer cases remain explicit
prepared inputs. All emitter lifetimes, asymmetric/signed/equal frame cases and
actual type3 child update/removal now use the original defaults in both locking
modes. The preceding78-TU result remains a historical prepared-input checkpoint.

Additional actual-default consumers pass: type0 selects script77/layer23, copies
the entire52-byte motion and VM offset, and installs four null hooks; type5
selects the real green initializer and shared hooks, passes its initial color
ramp and15 updates/62 RNG16 steps; type6 selects the actual -1 mesh branch,
retains null update/draw and does not call its nonnull motion initializer even
with null input. Real disabled mesh construction, tail append, cleanup and VM
removal run. Canonical data remains unchanged across those consumers. Actual ANM
script bodies are still prepared halt inputs, not reconstructed original ANM
resources, and no original-game runtime claim follows these examples.

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/compile-probe.sh src/SecondaryEffectDescriptors.cpp build/data/SecondaryEffectDescriptors.obj /TP /O2 /Ob1 /Gy /MT /Isrc /EHsc
scripts/repo-python scripts/test-secondary-effect-factory.py
```

The data inspection uses the existing normal-COFF reader in
`compare-coff-function.py` to inspect the one complete `.data` owner, all27
relocations, zero addends and their source symbols, then binds canonical owner
addresses before the complete comparison. That function comparator's command
line remains function-only; no data acceptance lane or manufactured function
entry is introduced. Current tools/target were verified before the cold compile.
The final fixture's new sources and test TU were compiled and relinked with the
unchanged ordered provider objects, then the full fixture was executed again.
Completed data/fixture families are removed after checkpointing.

Review follow-up: straight-line decoding of `.text` stops at40F653 because of
inline data and cannot establish a whole-text scan. A fresh raw scan checks every
possible fixed relative branch/call encoding across all617173 text bytes, in
addition to recursive owner CFGs and exhaustive raw section pointers. It finds
no exterior interior targets for the supplied ribbon math, initialization,
update, emitter update or six hooks. Original conservative boundary/origin
classifications remain intact. Next concrete44AF00/1700 controller and the
state/creator/ending cycle; TU/link/data/resource/product/runtime closure remains
separate from these supplied descriptor consumers.

## Complete controller source, exact ending callback and corrected x87 contracts

`SecondaryEndingController.cpp` now supplies the complete44AF00/1700 behavior.
It captures the canonical session owner once, clears the real80-byte creation
block, reads actor X/Y with Z left zero, sets counter3000 and calls the actual
412990 interface for `UFO_EtBreak2`. Sound6, script208/layer23 allocation/binding/
publication, ten real type1 creations, retained item metadata, all five modes
and notification calculations follow with the observed pointer/field reloads.
`SecondaryActorFactory.hpp` supplies the checked50h creation-block contract and
real name/block/RET8 declaration. It does not supply the creator body or waive
its state update before node publication.

The controller/notification/item/settings views project existing storage; they
do not define new game objects or establish original nominal classes. Item fields
map exactly onto the existing16-byte9C8 suffix. Settings+8/+14/+38/+90 remain in
the existing canonical storage, whose old declaration is only an88h prefix.
`g_SecondaryEndingBreakScript` supplies the actual immutable script-name bytes.

Fresh byte review corrects two earlier hypotheses in the arithmetic notes above:

- FCOMP(0.5,input), TEST AH,41 and JP reach the arithmetic branch below0.5 or
  when unordered. Mode2 selects8 for input>=1,6 for0.5<=input<1, otherwise
  float(2+input*4*2). Mode-1 analogously selects4/3/float(2+input*2). Values below0
  are not clamped. Mode1 and mode3 retain their independently observed1/2 and2.
- Every mode-dependent item4/5/13/14/15 uses angle negative-half-pi and speed2.2.
  FLD2.2 followed by two FSTP instructions stores speed, then consumes the lower
  retained angle. Both native __ftol2_sse conversion paths consume only their own
  operand, retaining that lower angle. The earlier both-inputs2.2 reading was
  incorrect; no source acceptance or runtime claim relied on that hypothesis.

`SecondaryEndingControllerMath.hpp` retains these actual inline factor and
notification parts. Notification keeps signed division toward zero, quotient
minus its signed remainder, wrapped32-bit products and final addition, and
unrounded product-times-float until the CRT integer conversion. Native has four
copies of the notification logic; the helper explicitly inlines into those
owner sites. It is not attributed as a separate native function. With ordinary
inline hints VC9 outlined it and produced a1080-byte caller plus helper; that
does not match native ownership and was not retained as an exact unit.

The bounded real-CRT math driver executes the same production header, without
owned creation/state/controller replacements or diagnostic address anchors.
Golden cases cover both factors below/equal/above0.5 and1, negative values,
adjacent floats, infinities and NaN arithmetic. Full notification images pass
translated XYZ/factor/duration, signed positive/negative decimal division,
truncation toward zero, INT_MAX product wrapping and final signed addition
wrapping. Its physical actor/item inputs are prepared storage; it never calls
their constructors or claims execution of the complete controller entry.

The retained cold controlled producer is a complete1752/native1700-byte primary
PE/MAP/PDB contribution with a current receipt. Its492 reachable instructions
cover1730 code bytes, followed by2 alignment and20 table bytes, with no unknown
owner bytes. All85 fields are accounted:
79 external fields resolve uniquely through their actual symbols/addends and
constant data, with exactly native multiplicities;6 are its own dispatch/table
fields. Its five table entries and alignment remain part of the full owner,
not a shortened code prefix. Complete native acceptance still rejects the size
and changed local offsets; no controller exact credit is added.

The controlled normal-COFF item TU retains the native four-stack-argument/RET16
item contract, but its normal call sites also require the public stack sound ABI
where native controller uses private EAX sound/stack float. An earlier complete
LTCG context reached1700 with all85 fields but promoted item position to EAX and
had a60h local frame. The retained source's actual zero-vector aggregate restores
the native70h frame and preserves native case order1/2/3/-1/0. Neither context
establishes original TU/inline/link profiles. Keep the ABI and scheduling frontier
with the genuine incoming actor/state contexts. The candidate also strength-
reduces the decimal quotient/remainder calculation, where native retains IDIV10.
Do not force registers, pad code
or relax fixed local destinations to accept equal size.

The actual44A890/8 `SecondaryActorEndingCallback` now calls this controller and
returns zero. Independent cold normal-COFF comparison covers all8 bytes, the
complete COMDAT, current receipt and its sole REL32 bound to44AF00, with zero
differences. It is accepted exact after review. Its unused actor arrives in ECX;
the controller reads the canonical session actor instead. Original nominal
callback declaration and authorship remain indeterminate.

Fresh recursive review covers all474 instructions/1678 native code bytes,
two alignment bytes and the full20-byte switch table. Raw scanning of every
possible fixed control encoding across all617173 text bytes finds no exterior
interior entry for controller or callback. The only absolute callback pointer
is44A935, inside the44A92F actor+103C installation. Controller's other absolute
references into its extent are its own dispatch pointer and five table fields.
Existing conservative boundary/origin classifications stay intact.

```bash
scripts/repo-python scripts/build-match-unit.py --unit run-secondary-ending-controller --unit secondary-actor-ending-callback
scripts/repo-python scripts/compare-linked-function.py --unit run-secondary-ending-controller
scripts/repo-python scripts/compare-coff-function.py --unit secondary-actor-ending-callback
scripts/repo-python scripts/test-secondary-ending-controller-math.py
```

Controller remains a strict rejection; callback is exact and inline math checks
pass. Completed comparison/math/review families and receipts are removed after
checkpointing. The complete controller/ending/creator/state runtime gate remains
open: no actor creator/state stub, null hook or manual publication closes it.
Fresh state call review confirms its34 direct game callees now have source,
alongside actual CRT/SDK boundaries. [State updater413840/4773](ACTOR_STATE_UPDATE.md)
and [creator412990/582](ACTOR_CONSTRUCTION.md) now have complete source and native
frontiers, including the owned switch/map and state-before-publication order.
All four actor globals and the instruction adapter are supplied; the full4154D0
dispatcher follows its [direct dependency queue](ACTOR_INSTRUCTIONS.md) before
the real recursive cycle. Whole native product and original runtime remain open.

## Session-owner 4534 drawing and auxiliary callbacks

`SecondaryEndingControllerDrawing.cpp` now supplies natural C++ for the two
callbacks installed by the three-chain owner. The source view names the timer at
+10, the auxiliary chain at+24, countdown end frame at+28, secondary actor ID at
+38, destructor-owned animation ID at+3C, notification VM ID at+44, counters at
+48/+4C, factor at+50, notification position at+54, notification factor at+60,
duration at+64 and amount at+68. These are overlays of the existing 4534 owner,
not a new allocation or class claim.

The draw callback requires a nonzero secondary actor ID and timer current at least20. It draws the two counters at (512,260,0) and (512,280,0), then the
truncated factor percentage at (512,310,0), using the observed font changes and
formats. The auxiliary callback draws the `*factor` notification at the captured
XYZ with scale2 and font4, alternates its selected color across the duration's
five-frame halves, and draws the grouped amount only when positive. It then
restores the observed scale, color and style fields.

When the actor ID is present and timer current exceeds59, the auxiliary callback
walks the secondary-master list using the actor's +27B4 ID, then performs the
separate actor lookup. It places the countdown at actor world position plus
(224,16,0) for the countdown text. The VM position helper adds the same
(224,16,0) again, so the published VM offset is actor world position plus
(448,32,0). Remaining frames are first stored as single-precision seconds;
hundredths are then truncated from that stored float, and the callback publishes
the notification VM's visibility, counter-value/unknown004 scale and position.
The missing-VM path intentionally retains the native clear-ID-then-dereference
ordering; no invented null-safe return is added. The shared animation-binding
view now names the VM `scaleX` field at +40; its offset view remains at +430 and
flags at +47C.

The focused real-CRT owner fixture now exercises both callbacks, including the
20-frame draw boundary, three-line layout, duration color, grouped amount,
countdown position, VM scale and actual secondary-animation positioning helper.
All 35 protocol cases pass. This is source-semantic evidence only. The current
normal-COFF probe produces helper bodies223/native210 and593/native649 bytes;
the two callback wrappers are7 bytes each versus native10-byte wrappers. The
linked-PE probe has separate PDB contributions of217/592 bytes for the helpers
and16-byte wrappers, so the strict complete-owner extent check rejects both.
The native callbacks preserve EBX around their helper calls; the maintained
helpers use ordinary stdcall stack parameters. The linked PE/PDB context
therefore remains nonexact; none of these four owners receives exact credit.
Continue with compiler-context experiments rather than forcing registers or
inserting assembly/padding. The independent FindSecondaryActorById (39 bytes), FindAnimationVmById
(79 bytes) and PositionSecondaryAnimationById (63 bytes) providers remain exact.
The two animation providers replay with zero linked-byte differences, including
all five position-provider linked fields; the actor lookup retains its single
renderer/global relocation.


## Session-owner 44F4 list update and draw paths

`SessionOwner44f4Callbacks.cpp` now supplies the 296-byte update body at
`0x428270`, the 45-byte draw traversal at `0x4283A0`, and ordinary C++ wrappers
for the 92-byte update callback at `0x4283D0` and 25-byte draw callback at
`0x428430`. The native update owner arrives in EDI from its callback; the
maintained helper uses a normal C++ pointer parameter, so this source boundary
is semantic evidence, not an ABI/exactness claim.

The first tween's bytes at owner-node offsets `+7C/+7D` are now named as the
expiry delay and update marker. A nonzero delay advances as an unsigned byte;
reaching two removes the node before its state/virtual checks. State one or a
true virtual `Slot08` also removes the node. Removal invokes virtual `Unlink`,
repairs both neighboring links, decrements the owner count, updates `last` when
needed, and releases the allocation. Surviving nodes copy current to previous,
advance the first timer using the session animation scale, and set the marker.
The draw traversal captures `next` before calling virtual `Slot0c` and skips
nodes in transition state one.

The update callback reads the actual `g_SecondaryDialogueSession->flags`
(`0x4B44E8`, flags at `+0x60`), not the main runtime flags. It gates bit zero,
bit two and `0x400`; bit one temporarily sets `g_AnimationTimeScale` to zero,
runs the node update, and restores the previous value. The draw callback gates
bit two before walking the list.

The real-CRT owner fixture now exercises delay expiry, transition removal,
virtual removal, link/count/last repair, unit and fractional timer paths, marker
writes, draw skipping, all update gates, pause-time restoration and draw gating.
All 36 owner protocol cases pass. The normal-COFF candidate is 278/native296 bytes for update (19/272 comparable
bytes match), 45/native45 for draw traversal (31/45 bytes match), 90/native92 for
update wrapper (1/68 comparable bytes match) and 26/native25 for draw wrapper
(0/17 comparable bytes match). All four remain nonexact. The native helpers
consume owner pointers in EDI/EAX across their wrappers; normal C++ signatures
introduce ordinary stack arguments. Do not claim exactness or force the registers
with assembly/padding.

The callback boundaries are now independently reviewed. `0x4283A0` is 45 bytes,
not 40: its 6-byte unreachable `lea ebx,[ebx]` is internal alignment, leaving39
code bytes. The 92-byte update callback is referenced by the initializer at
`0x428048`, and the 25-byte draw callback by `0x42809D`; the latter tail-jumps to
the draw traversal. All three read-only spans have complete instruction decoding,
no external interior references, and adjacent INT3 separation. Origin remains
indeterminate for each; boundary review does not grant exactness.

### Match the draw traversal and correct both callback flag reads

The actual draw callback and its traversal are now built together in their
own small VC9 LTCG context, with the real callback as entry. This recovers
EAX as the traversal's owner input without any artificial ABI declaration.
The traversal's complete 45-byte primary contribution matches with no
linked fields and zero differences. The first callback control was 24/25
bytes: it tested byte +0 rather than +60. Although the earlier native notes
identified +60, the maintained source used the lifetime projection's first
word. Both callbacks now access the existing `RuntimeSessionUpdateView`
flags member (offset +60); do not change the accepted lifetime layout.
The corrected draw callback cold-compiles to all 25 native bytes, including
its global load at +4 and actual traversal tail jump at +21, with zero
replayed differences. Both enter the exact ledger. The update callback and
worker are still separate frontiers.

The real-CRT owner test now uses the independent runtime-update projection
and sets unrelated state flags at +0 to 0x407 while exercising all update
and draw gates at +60. All 36 cases pass. This correction affects actual
source behavior, not merely an encoding preference.

### Recover the live removal links and rounded timer threshold

The actual update-callback entry context establishes the EDI worker input.
After capturing the delay byte and successor, increment the byte only if it
is nonzero and branch on the incremented value. This retains the unsigned
0xFF-to-zero rollover. The two removal paths reload node->next after writing
previous->next, and reload node->previous for the successor and owner tail
updates, matching the observed native memory reads rather than reusing old
snapshots. The timer lower comparison uses the native double representation
of **0.99f** (0.9900000095367432), not the distinct double literal 0.99.
The upper endpoint remains 1.01f. Both equality cases follow the fractional
path. Forward the actual worker result through the callback's ordinary and
paused branches, restoring the global scale before returning in the latter.

The final selected cold actual-entry graph gives **292/296** for the worker
(initial linked control 274 bytes) and **87/92** for its callback (initial
linked control 89 bytes). Both complete owners bind all six native roles,
with no extra or anonymous fields. Strict size checks still reject both;
removal branch placement, register choices and the callback flag-load
schedule remain open. An explicit nested early-removal/for-loop control gave
the same extent and field roster and was discarded. Both accepted draw
owners were independently cold-rebuilt after the update changes and remain
45/45 and 25/25 with zero differences.

The existing 36-case real-CRT fixture passes with additional observations
at 0.99f, 0.995f and 1.01f, and delay rollover. No new exact credit for the
update owners.
