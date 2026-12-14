# Scene VM drawing dispatch and immediate strips

The five maintained owners below were reconstructed from TH12 evidence, using
TH11's renderer owner as a structural reference. Original nominal types,
authorship and production TU remain indeterminate.

| Owner | Complete native extent | Observed native inputs |
| --- | --- | --- |
| `EnableRuntimeFog` | `4302C0..4302F5`, 54 bytes | EDI runtime |
| `DrawSceneAnimationVertexStrip` | `45C3A0..45C4C5`, 294 bytes | ECX renderer, EAX VM, stack vertices/count |
| `DrawSceneAnimationVertexFan` | `45C800..45C8F5`, 246 bytes | EAX VM, stack renderer/vertices/count |
| `DrawSceneAnimationVm` | `45C900..45CDEF`, 1264 bytes | EAX VM, stack renderer |
| `GetSceneAnimationPosition` | `45D8C0..45D932`, 115 bytes | ECX VM, EAX hidden output |

The dispatcher previously had an analyzer-only 1151-byte code span. Its full
owner also includes the alignment NOP at `45CD7F`, the 21-entry dispatch table
at `45CD80`, and the seven-entry nested table at `45CDD4`. All 28 destinations
are internal instruction starts; only those owned table cells reference its
interior. `BuildAnimationQuadForMode` remains a separate owner at `45CDF0`.
All other owners have complete reachable CFGs and no external interior entries.
The native manifests retain respectively 2, 11, 10, 57 and zero linked fields.

`DrawSceneAnimationVm` first checks active and visible bits. It does not invoke
the draw callback: layer traversal invokes that callback before calling this
dispatcher. The callback can alter the VM seen by dispatch. Adding another
callback here would duplicate mesh publication. VM flags select `(flags >> 23)
& 31`; a missing active/visible bit returns `-1`, whereas unknown modes return
zero even with a transparent primary color.

| Hex mode | Behavior |
| --- | --- |
| `00..08` | Primary-alpha gate, then rounded/adaptive/unrounded/billboard/projected/fogged/world helper; propagate its status |
| `09/0C/0D` | Strip helper with generated vertices and wrapped doubled point count |
| `0B` | Fan helper with generated vertices and wrapped doubled point count |
| `11` | Primary-alpha gate; enable fog, draw world, disable fog; return zero |
| `0E/12/13/14` | Capture XY/width/height/angle, apply parent contribution, apply world state, reload mode and colors, call the matching primitive helper |
| `0F/10` | Capture XY/width/angle, apply parent contribution, apply world state, reload mode/count/colors, call the matching primitive helper |
| Other | Return zero |

Primitive helpers use decimal mode suffixes and reviewed logical inputs.
Their actual rectangle, fan, outline and polar bodies are now maintained;
see [scene primitives](SCENE_PRIMITIVES.md). Billboard
construction and projected transform preparation now have maintained bodies;
see [projected VM drawing](PROJECTED_VM_DRAWING.md). World drawing and state have maintained bodies;
see [world VM drawing](WORLD_VM_DRAWING.md). Applying world state may change the live mode or color;
the second dispatch must reload them while retaining the captured geometry.
Geometry from one family is not redispatched through the other family.

Position composition first rounds each `position + offset` component to float,
then adds extra offset and rounds again. X uses sum plus extra; Y/Z use extra
plus sum in the native x87 sequence. The primitive paths add only the immediate
parent's composed X/Y, multiply the captured dimensions by its scale, and add
its Z rotation. They do not recursively traverse ancestors or scale the captured
position. Point count is at `3FC`, vertex storage at `478`, and colors at
`3BC/3C0`. Primitive paths do not share the quad paths' primary-alpha gate.

The strip helper has its own active/visible/primary-alpha gates. It flushes a
nonempty receiver batch, updates receiver texture, enters geometry mode 3 with
FVF `144` and diffuse ARG2 state, and applies maintained VM draw state. The
texture-stage operation cache is then read from the **global** renderer at
`4B5647`, even when that differs from the receiver. If needed, ALPHAOP/COLOROP
become MODULATE and the live global renderer is reloaded for the cache write.
It submits triangle strip data with `count - 2`, preserving unsigned wrap.

The fan helper has no active/visible/alpha gates of its own. It enters receiver
geometry 3, applies draw state, updates receiver texture, unconditionally
flushes the global batch and disables depth writes. It then tests receiver
**geometry** against 1, sets diffuse ARG2 and stores geometry 1. This unusual
cache use is native behavior, not the strip's texture-stage operation cache.
It submits a triangle fan and leaves depth writes disabled. Neither helper
introduces a new count guard or restores state beyond the observed protocol.

Fog enable tests the cached word against exactly one, flushes the global batch,
publishes one, then calls `SetRenderState(FOGENABLE, TRUE)` and returns its
HRESULT. Already-one returns zero. World-with-fog mode always calls disable
after drawing, rather than restoring a previously enabled state, and ignores
the world helper's return value.

`scripts/repo-python scripts/test-scene-vm-drawing.py` builds a real CRT-linked
VC9 i386 executable from these owners plus maintained draw-state, fog-disable
and layer traversal. Explicit D3D/flush/basic/projected/world/primitive service
fixtures record call order and genuine inputs. Examples cover all dispatch
families, primary-alpha distinctions, parent geometry, a `2^24` float-round
boundary, late mode/color reloads, distinct receiver/global renderers, global
replacement during a stage call, wrapped counts, fog HRESULT/cache behavior,
and callback-before-dispatch under a real critical section. The fixture device
submits no real graphics. This is source evidence, not original-game runtime
equivalence, complete rendering ownership or a runnable diagnostic anchor PE.

Current cold results use complete public primary-TU PE/MAP/PDB ownership,
current pinned compiler/source/producer receipts and exhaustive decoded fields.

| Owner | Candidate / native bytes | Strict result |
| --- | --- | --- |
| Fog enable | 54 / 54 | Exact, zero differences, both linked fields |
| Triangle strip | 294 / 294 | Cold exact, all 11 linked fields; R03 B1 packed-alpha refinement |
| Triangle fan | 246 / 246 | Exact, zero differences, all ten linked fields |
| Dispatcher with actual primitive graph | 1396 / 1264 | Complete-size rejection, all 57 candidate fields decoded |
| Position composition | 91 / 115 | Complete-size rejection, no linked fields |
| Actual Stage layer caller | 724 / 728 | Complete-size rejection, all 29 candidate fields decoded |

All candidate field inventories are complete; rejected extents receive no
partial credit. [R03 B1](DRAWING_EXECUTION.md) resolves the strip lead with the
existing packed alpha-byte view and separate gates. Its complete cold owner now
matches every byte and all 11 fields; fan remains exact. Actual dispatcher-to-
primitive integration supplements the older narrow service-fixture examples.
With actual primitive ownership the dispatcher aligns to eight bytes and allocates
`0x64` bytes versus native `0x24`; the prior scene-only context had an unaligned
`0x54` frame. Primitive helpers' actual private interfaces and TU context remain
open. Position composition has
a twelve-byte local allocation versus native 24, directly stores the result,
and commutes some x87 input loads; its tested rounding behavior does not waive
those code differences. No padding, cropped extents or artificial ABI inputs
are used.

### Restore byte alpha gates and shared geometry

The native dispatcher 0045C900 tests active/visible separately and
compares the packed alpha byte in each gated arm, before transferring
to the corresponding drawing service. Keep the immediate failure
return for a zero alpha, independent successful return paths, and the
shared position, parent-position and geometry locals for the two
primitive families. The second dispatch still samples the live flags
and colors after ApplyAnimationVmWorldState. Primitive modes are not
newly alpha-gated. In the same record-drawing diagnostic graph this
reduces the dispatcher from 1296 to 1240 bytes with 58 fields (one
extra runtime pointer); that graph lacks the actual fog/primitive
context and is not a selected comparison.

The complete actual-provider cold graph now produces **1348/1264**
(previous 1396/1264), with all 57 native field roles and the aligned
64h frame (native 24h). The full strict extent check rejects.
The related position-composition owner uses separately rounded
intermediate and final vectors, and returns the final three words
without another floating-point computation. A volatile local preserves
the observed result homes; the raw word projection is for the existing
VC9 i386 representation. Its complete contribution is **115/115**
(previous 91/115), no linked fields, and 43 differing bytes. The
native 18h local frame is recovered, but load order and raw-copy
scheduling remain open. The direct float reload and alternate
operand-order controls do not give a match.

The actual VC9 CRT scene-drawing fixture passed with the selected
source. The existing 294-byte strip and 246-byte fan owners also
replay exactly, with all 11 and ten native fields, in the same fresh
cold graph. The separate stage-layer graph was not rebuilt because
its artifact family is absent; no stage-layer result is asserted.
Neither the dispatcher nor the position helper receives exact credit.

### Publish rounded positions into the actual caller-owned result

The native position owner at 0045D8C0 receives the VM and an output
address, computes the intermediate and final rounded vectors, publishes
three raw words and returns with EAX still holding the output. Both
primitive families pass their actual position and parent-position locals
straight to this owner. The previous structure-return source instead
materialized two additional result temporaries in each caller and
copied their three words after the call. Ordinary direct local
initialization did not eliminate those copies with the pinned compiler.

Use a natural explicit result-pointer interface, returning the written
address. Preserve both separately rounded vector stages and publish
their final raw words directly to the supplied output. Both primitive
families and the existing independent probe now use that actual output
interface. The nominal historical declaration remains unverified. The
real owner and its four linked call roles are retained, not inlined or
replaced by a diagnostic stub.

The retained-provider drawing graph improves from 1,348 to **1,268/1,264**
bytes, retaining all 57 fields (30 local, 27 external) and the native
EBX VM receiver. Its aligned local frame is now the native **24h**
(previous 64h). The direct pointer publication keeps the helper at
115/115 with its 18h frame and 43 differing bytes. A separate aggregate
return-copy control grows it to 119, and wide sum captures do not
improve it. The two same-TU strip/fan contributions retain 294 and 246
bytes in this diagnostic; strict cold regression is still required.
No exact dispatcher or position credit is assigned.

The full VC9 CRT drawing fixture passes four new cases: independent
output and output aliases to the VM position, offset and extra offset.
Both 2^24 rounding discriminators, the Z value, result pointer identity,
all other VM bytes and adjacent output guards are checked. The first
test link exposed an accidental fixture constructor dependency; replacing
it with a raw byte snapshot resolved the fixture issue. No target
runtime equivalence is claimed. A fresh selected cold build is pending.

The selected cold drawing producer completed and its receipt verifies.
It reproduces 1,268/1,264 bytes, all 57 linked fields (27 external and
30 local), the 24h aligned frame and EBX VM receiver. The summed external
field-offset deviation falls from 570 to 10. The four position call
fields are 496/512/915/931 versus native 496/512/914/930. The outer
dispatch table begins four bytes later than native. The strict whole
extent comparison rejects the four-byte size difference. The position
helper remains 115/115 with 43 differing bytes. The same complete cold
image independently replays the canonical strip (294 bytes, eleven
fields) and fan (246 bytes, ten fields) with zero differences. The
initial tool call timed out, but the build log, complete outputs and
receipt attest the completed build. Other historical stage, world and
resource contexts were not cold rebuilt; no whole-product closure or
exact dispatcher/position credit is claimed.

### Capture the final Z sum before publishing the rounded XY words

The native position helper rounds the first three component sums, then
rounds the final X and Y values. It captures the raw Y word, loads the
remaining extra-Z component and completes its wide sum, publishes the
raw X and Y result words and only then rounds and publishes Z. Preserve
this computation and publication order with a captured Y word and wide
Z local. No new alias assumption, extra call or artificial padding is
introduced.

The retained-provider complete owner remains **115/115**, native 18h
frame and no linked fields. Differing bytes fall from 43 to **20**. The
final publication sequence now follows the native tail; the first
component sums and final X operand order still differ. A wide-initial
control grows the owner to 121 bytes; reversed operands and individual
wide casts do not improve it. The actual dispatcher remains 1268/1264,
24h frame, all 57 roles and external field-offset deviation 10. Strip
and fan remain 294 and 246 bytes. Fresh cold verification is required.

Four additional real CRT cases check the Z first-stage 2^24 rounding
boundary with independent output and all three VM-vector aliases. The
full fixture passes, including all primitive dispatch and prior alias
examples. No target-runtime equivalence or exact credit is claimed.

### Restore native dispatcher extent through the real outline caller

The actual outline provider's separate live angle and countdown
recover the native stacked renderer and RET28 call boundary. The
retained-provider dispatcher now produces **1264/1264** bytes with
all 57 roles (30 local, 27 external), native aligned 24h frame and
EBX VM receiver. External field-offset deviation improves from 10
to 8. The outline has 378/375 bytes and all eleven roles, with
field-offset deviation 12 (previous 186). See the [outline recovery](SCENE_PRIMITIVES.md#restore-the-outline-angle-local-and-fixed-countdown).
The complete position helper remains 115/115 with 20 differences,
and the strip and fan contributions remain 294 and 246 bytes.
No exact dispatcher credit is claimed; the native extent alone is
insufficient and fresh cold comparison is pending.

The selected draw-scene-animation-vm cold producer reproduces the
complete 1264-byte dispatcher, all 57 linked roles and external
field-offset deviation 8. Strict comparison reaches the exhaustive
linked-field check but rejects the differing field manifest. The
position helper's strict comparison confirms 115 bytes and 20
differences. The same cold graph retains the 378-byte outline provider
with all eleven roles and deviation 12. Receipt provenance verifies.
The 294-byte strip and 246-byte fan both replay exactly, with all
eleven and ten native fields respectively. Other independent historical
caller/provider graphs were not rebuilt in this scoped round; no exact
credit for the dispatcher, position or outline is assigned.

### Scope primitive parameters and capture the live parent

Both the rectangle and radial primitive families have their own
position/parent result vectors and rounded angle/width locals, with
height only in the rectangular family. After the actual position
queries, each family reloads the parent once for the remaining scale
and rotation reads. The world-state application is followed by a live
second mode selection and color/point-count reads; it must not replace
the previously captured geometry.

The scoped locals and explicit parent pointer capture retain the full
1264-byte contribution, all 57 linked roles (30 local, 27 external),
the native aligned frame and external field-offset deviation 8.
The complete retained-provider positional comparison improves from
425 to 415 differing bytes. A separate scoped compound-assignment
control has the same metrics; retain the original operand order and
named parent capture. This is a diagnostic improvement, not an exact
receipt. The position helper is unchanged at 115 bytes and 20
differences.

The actual CRT drawing fixture passes six additional no-parent
primitive cases: the world-state boundary changes the mode, colors,
position, width, height, rotation and point count. All six retain the
previous geometry captures, consume the live mode and colors, and
use the live point count for radial primitives. Existing parent,
alias, strip/fan and layer cases still pass. The changed drawing
owner and fixture were recompiled with retained unchanged providers.
No original game execution or new cold receipt is claimed.

The selected 28-TU cold drawing producer subsequently completed; the
outer tool connection timed out, but the full build log, PE/MAP/PDB
family and verified receipt are present. It reproduces 1264/1264,
all 57 linked fields and 415 differing positions; strict comparison
still rejects the field manifest. The position helper remains 115/115
with 20 differences. Both canonical strip and fan contributions
replay exactly, 294/294 (11 fields) and 246/246 (10 fields).
Only this shared affected graph was rebuilt. Other historical caller
graphs remain unverified.
