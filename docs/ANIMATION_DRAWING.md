# Animation geometry and submission

The complete TH12 geometry, state and submission owners now have natural C++
adapted from TH11, with TH12 fields and parent handling reviewed independently.
UV conversion, color scaling, draw-state transitions and triangle-list append pass canonical complete
comparison. The other owners remain explicit source-present frontiers; equal
contribution sizes and borrowed algorithms do not establish exact codegen.
Original authorship, nominal classes and production TU partition remain unknown.

| TH12 entry | Complete extent | Owner | Current state |
| --- | ---: | --- | --- |
| `004555F0` | 52 | SetAnimationUv | Exact |
| `00459A40` | 25 | ScaleAnimationColorChannel | Exact |
| `00459CF0` | 344 | ApplyAnimationVmDrawState | Exact |
| `00459E50` | 1320 | DrawAnimationVm | Frontier |
| `0045A380` | 56 | ResetRenderBatchBuffers | Frontier |
| `0045A4A0` | 142 | AppendRenderQuad | Exact |
| `0045A570` | 1141 | BuildAnimationVmQuad | Frontier |
| `0045A9F0` | 51 | DrawUnrotatedAnimationVm | Frontier |
| `0045AA30` | 1041 | BuildUnroundedAnimationVmQuad | Frontier |
| `0045AE50` | 54 | DrawUnroundedAnimationVm | Frontier |
| `0045D970` | 40 | FloorAnimationCoordinate | Frontier |

## TH12 physical views

The VM parent is +3C, local scale +40/+44, width/height +58/+5C and UV offsets
+60/+64. The four UV pairs begin +7C. Primary/alternate color are +3BC/+3C0,
sprite +3F4, position +424, offset +430 and extra offset +43C. Submission caches
four XYZ corners at +448 before writing UVs or culling. Flags are +47C/+480.
These replace the inspected TH11 geometry/color/position offsets.

The renderer's cached texture is +4B563C, blend +4B5640, geometry +4B5642 and
point filter +4B5646. The application count is +A8; tint and enable cells are
+88ED4C/+88ED50. These views refer to the same native renderer used by the
already recovered batch queue. Unknown intervening fields and full allocation
extents remain open. Existing shared headers were not changed for this group.

The scratch vertices are four 28-byte RenderVertex records at `004D47E8`.
Position, color and UV references are bound to that symbol plus their observed
member/element offsets. Runtime camera and device accesses join the existing
MainRuntime root `004CE8E8`, at +54C and +8 respectively. This is binding evidence,
not independent acceptance of those data owners.

## Geometry and alias-sensitive parent operations

Both builders first round scaled width and height to float. A non-null parent
multiplies those dimensions by its own scales, with another float rounding.
X anchor is `(flags >> 19) & 3`; Y is `(flags >> 21) & 3`. Anchors zero, one and
two center, start at the summed local origin, or end at it. Selector three leaves
that axis unchanged. The rounded builder applies floor only to centered origins;
the unrounded builder retains fractional coordinates. Half-dimensions are
float-rounded, and the Y selector is re-read after the X stores.

TH12 then adds the parent's position + offset + extraOffset to each corner.
Each operation forms two float-vector sums before adding to the destination.
It reloads the parent between corners, preserving aliases through output stores.
Do not cache the parent translation across all four writes or recursively walk
ancestors; neither behavior is established by these owners.

The native ordering also adds the parent's Z contribution to each existing
corner before overwriting every corner's Z with the child's offset.z +
position.z + extraOffset.z. The maintained source retains this ordering. It does
not replace it with a redesigned hierarchical Z transform.

The floor adapter converts a stack float to double, calls `00493290`, rounds to
float and returns through x87. The native callee's fast path truncates positive
fractional mantissas and subtracts one for a negative nonintegral input, supporting
floor semantics. Its sparse CRT/analyzer ownership remains outside this group.

## Submission, UVs and color

Submission adds the renderer camera offsets to all scratch corners. With flag
one it uses four native FRNDINT operations and subtracts float 0.5, then propagates
the rectangle edges. FRNDINT uses the current x87 rounding mode. The current
source calls the real VC9 `_frnd` CRT primitive, retaining an explicit codegen
gap. A bounded compiler probe reports C4163 for `#pragma intrinsic(_frnd)`;
claiming it as a supported intrinsic does not close that gap. No custom assembly
or substitute fixed-rounding algorithm was introduced.

The four resulting XYZ values are copied into the VM before UV updates and
viewport culling. UV values add each VM corner pair to the VM offsets. Bounds
compare against unsigned viewport coordinates/extents through the camera at
runtime +54C, retaining touching-edge behavior. Accepted quads update cached
texture and geometry state, optionally set color, apply draw state and enqueue.
The method returns zero for both culled and submitted quads.

Color selection uses VM flags bit 16 to choose alternate rather than primary
color. Each tint channel computes unsigned `(channel * tint) >> 7`, saturating
at 255. Native calls independently identify AL/CL input roles. The complete
25-byte helper has no linked fields and passes canonical comparison.

The animation execution caller invokes UV conversion four times. That helper
divides X/Y by double 640/480, rounds each to float and clamps only negative
results to zero. It does not clamp the upper bound to one. Both constant values
and the complete 52-byte owner are independently checked.

Append copies complete vertices in order 0, 1, 2, 1, 2, 3 into the receiver's
next-vertex buffer, advances by six records and increments its quad count.
The complete 142-byte owner passes canonical replay without external fields.

## Blend table ownership and native state

The initial state-function inventory ended at `00459E2A`. Its seven-entry
absolute table occupies `00459E2C..00459E47`, preceded by one NOP. Traversal
from entry and all cases covers 315 code bytes; the complete owner is 344 bytes.
All seven former incoming interior references originate in this same table.
A byte-wise query of the tail finds only the owner's dispatch at `00459D2D`
referencing the table. No other inventory owner occupies the recovered tail.
The ledger extent is repaired without modifying the analyzer database.

Blend is `(flags >> 5) & 7`; the seven cases set source/destination factors:

| Case | Source | Destination |
| --- | --- | --- |
| 0 | SRCALPHA | INVSRCALPHA |
| 1, 2 | SRCALPHA | ONE |
| 3 | ONE | ZERO |
| 4 | INVDESTCOLOR | INVSRCALPHA |
| 5 | DESTCOLOR | ZERO |
| 6 | INVSRCCOLOR | INVSRCALPHA |

Case seven only updates the cache. Point filtering comes from flags2 bit one;
transitions flush and set both MAGFILTER and MINFILTER to POINT or LINEAR.
Every call increments the application counter. The manifest includes the table
base and all seven local case pointers as well as runtime/flush bindings.

The reset owner independently joins the existing triangle buffer to next/start
at +8356A4/+8356A8 and count +4B56A0. It also clears a second count at +8356AC,
and resets second next/start +8856B0/+8856B4 to base +8356B0. This establishes
addresses and byte storage, without assigning the second buffer an element type.
The first-buffer initialization pattern is also present in TH11 FrameLoop.

## Retained compiler frontiers

The frozen geometry producer owns 1094 rounded and 1013 unrounded bytes versus
1141/1041 native. The floor adapter is 29 versus 40, lacking the native aligned
frame. The builders differ in private argument placement and temporary/register
allocation. Natural parent branches and complete native field manifests are
retained; no explicit alignment or unused ABI argument compensates for them.

The initial state producer owned 320 versus 344 bytes, with different sharing
of blend-call blocks. Retaining the separate identical case bodies and placing
case six before case five, as in the native block order, recovers the complete
344-byte owner including all eighteen linked fields and the local table. The
final cold canonical replay is zero-difference. No inert operation, padding or
explicit register convention was introduced. Submission is 1335 versus 1320;
ordinary `_frnd` calls and frame/float scheduling remain different. Rounded and
unrounded dispatch wrappers are 49/46 versus 51/54. Reset has the correct 56-byte
extent but 23 differing bytes from zero-register/store scheduling, in both the
initial normal-COFF probe and the retained linked context. None receives exact
credit from extent equality.

The real independent-corner caller at `0045CDF0` selects rounded, rotated or
unrounded geometry using `(flags >> 23) & 31`. Its complete 108-byte extent now
includes the formerly omitted four-entry table. That selector and the complete
672-byte rotated builder at `0045AF10` have reviewed natural source; see
[ANIMATION_GEOMETRY_MODE.md](ANIMATION_GEOMETRY_MODE.md). The geometry producer
now retains this actual two-stride caller graph. Native FSINCOS lowering,
private argument placement and complete comparisons remain explicit frontiers.

All compared exact owners require cold source/header/tool/producer receipts,
complete primary-TU public PDB ownership, PE/MAP/PDB identity and exhaustive
decoded linked fields. Private full-span reviews, table traversal, constants,
compiler diagnostics and canonical reports live under `.analysis/animation-draw/`.
No Oracle implementation changed. The probe images are non-runnable; whole-game
linkage and rendered-runtime comparisons remain open.

## Bounded floor-inlining controls

The handwritten FloorAnimationCoordinate helper is not inline. With /Ob1 the
rounded builder therefore retains two calls to that float adapter, whereas
native geometry calls double floor493290 directly. A bounded canonical /Ob2
producer recovers those direct calls and the complete native input protocol:
ESI VM, EBX third corner, EDI fourth corner and two stack corners/RET8. Its
complete1104/native1141 primary has all three fields role-bound but1094 full
differing/missing positions, including37 missing; strict size acceptance rejects
it. The aligned native frame remains absent. Floor itself remains29/40,
unrounded1013/1041, selector124/108 and rotation700/672 in this control.

An independent private source copy keeps /Ob1 and replaces only the two float
adapter calls with the pinned SDK's inline floorf(float). It yields the same
1104/all3/full1094 metrics and native input protocol. Both controls preserve the
explicit input float rounding and double-floor-result float rounding. Neither
is an exact result or a reason to force registers, add alignment/padding, or
change the historical accepted-source ledger. The canonical maintained source/
profile is restored after these controls. Request-graph follow-up is documented
in [ASCII_TEXT_REQUEST.md](ASCII_TEXT_REQUEST.md).

Adding /fp:strict to the /Ob2 control does not recover alignment: complete
floor29/40/all1/full39, rounded1114/1141/all3/full1037 (27 missing) and
unrounded1017/1041/all1/full947 (24 missing) all fail strict size acceptance.
Their complete extents were compared from one shared cold primary family;
no historical cohort was replayed. That profile hypothesis is discarded.

## Handoff receipt refresh, 2026-11-26

A read-only artifact audit found twelve recipes with stale shared-header
provenance. All twelve selected producers were rebuilt cold and fully compared.
SetAnimationUv 52, ScaleAnimationColorChannel 25, ApplyAnimationVmDrawState 344
and AppendRenderQuad 142 retain complete zero-difference exact matches.
The nonexact current extents are floor 29/40, basic quad 1094/1141, unrounded
quad 1013/1041, VM submission 1335/1320, unrotated wrapper 49/51, unrounded
wrapper 46/54, rotated quad 700/672 and mode dispatch 124/108. Complete candidate
PDB ownership and exhaustive field inventories are retained under
`.analysis/handoff/`. No new exact credit or whole-product claim follows from
refreshing those receipts.

### Reset the shared renderer buffer owners

`ResetRenderBatchBuffers` now uses the reviewed `SceneRendererView` instead
of a duplicate partial layout, and captures the two buffer bases before
publishing the corresponding cursor fields. Cold canonical replay retains
the complete 56-byte owner and its global field; differences decrease from
23 to 20. Both zero stores now use EDX as in the target, but XOR scheduling
remains late. A focused real-CRT fixture confirms all other renderer storage
is unchanged and repeated reset is idempotent. The full renderer integration
fixture was not rerun. No exact promotion.
