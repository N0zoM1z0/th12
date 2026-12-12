# Stage update, object streams and mesh consumers

This group adds independently reviewed source for the complete Stage update,
object update, Stage-layer drawing, mesh reset and mesh publication owners.
TH11 StageUpdate, StageLayerDrawing and StageMesh supplied structural
references; all TH12 offsets, stream fields, constants, control flow and
calling inputs were checked against the pinned Japanese 1.00b target.

| Entry | Owner | Native bytes | Candidate bytes | Result |
| --- | --- | ---: | ---: | --- |
| 00403020 | UpdateStageSceneStorage | 1742 | 1840 | frontier |
| 00404620 | UpdateStageSceneObjects | 153 | 151 | frontier |
| 004046C0 | DrawStageSceneLayer | 728 | 724 | frontier |
| 00410020 | ResetStageMesh | 325 | 325 | frontier: eleven differences |
| 004101F0 | PublishStageMesh | 123 | 123 | exact |
| 00403EC0 | StageSceneUpdateCallback | 10 | 7 | frontier |

## Complete ownership and physical projections

The 1742-byte update extent contains 463 decoded instructions, of which 459 are
reachable. Four owned skipped instructions cover thirteen bytes: the three-byte
LEA at 4030CD, a dead two-byte jump at 4031D6, the seven-byte LEA at 4031D8 and
one NOP at 4031DF. The analyzer's 1729-byte body omits these bytes; the
maintained boundary and comparison retain the complete extent. No target bytes
are copied into source and no inert padding is added to reproduce them. Object
update, layer drawing and reset have complete reachable CFGs. Publication
retains its skipped three-byte LEA at 41020D inside the complete 123-byte
owner, repairing the analyzer's 120-byte body. There are no external interior
entries or inline tables. Original authorship, names, nominal classes and TU
organization remain indeterminate.

The existing Stage construction/VM headers remain unchanged. New projections
describe 0x1C-byte objects, primitive prefixes/commands and sixteen-byte
instance records. An object's signed layer byte is +2, flags +3 and
variable-length primitive stream +1C. Each primitive has signed
kind/stride/script/VM shorts at +0/+2/+4/+6, followed by offset XYZ and two
scales. The instance stream starts at the existing Stage +18 pointer and
terminates on a negative object index.

Stage +35B0/+35B4/+35B8 are integer accepted/rejected/drawn counters during
layer drawing, sharing the twelve bytes previously projected as drawOffset. The
existing binding block is also a mesh: rows/columns, IDs, row VM pointers,
vertices and positions occupy its six words. Distortion fields are minimum
radius +35E0, radius +35E4, phase X/Y +35EC/+35F0 and mode +35F4. A separate
observed global pointer at 4B43CC supplies a mode-one gate flag at +7C; its
full owner and nominal role remain open. Random state reuses the established
g_TextRandomState cell at 4CE568. No duplicate global storage is introduced.

## Update and object lifetime

Flag 8, or flag 4 with transition timer current at least 60, returns one
without updating camera, scripts, mesh or the +35D8 counter. Other calls clear
camera offsets and its update vector, normalize target offset into direction
and set tint 00808080. Unless flag 4 has reached frame 30, object VMs update
first, then the Stage script, then all eight embedded VMs. Their execution
return values are ignored. A nonzero accent then opens the three auxiliary VMs:
snapshot the current global time scale, force one before the first call and
restore the snapshot after all three calls. Scale changes inside the first
auxiliary call are visible to later auxiliary calls. Accent clears before the
entire camera is copied to the existing runtime camera. Active calls increment
+35D8 modulo 2^32 even when the distortion gate suppresses mesh work.

Object update uses the signed header object count and reloads the loop bound.
Only flag 1 opens a primitive stream, but every nonnegative primitive kind
executes its signed-index VM. Instruction +3F0 is sampled after execution to
count live VMs. The command stride is also read after the call and remains
signed. No live VM clears only object flag 1. Empty streams clear that flag;
inactive objects and negative header counts skip execution. No bounds checks,
pool Reset or cleanup are invented.

## Mesh geometry and distortion

Mesh reset returns immediately for zero rows. Other values calculate the screen
origin `(x + 192 + 32, y + 16, 0)`, X/Y steps from rows/columns minus one, and
traverse rows outside columns. Each position is copied into its matching
28-byte vertex. UVs divide position by 640/480, clamp only negative values and
retain values above one. Color is FFFFFFFF and RHW is one. Negative rows skip
writes but still call publication. One-element dimensions retain native
division behavior.

The selected reset cold replay still has 325 bytes and all six fields, with
eleven differing bytes. They are confined to `+0xF3..+0xF8` and
`+0x117..+0x11B`: the native x87 code loads the current Y/X coordinate and
adds the resident step, while the candidate loads the step and adds the memory
coordinate. Operand spelling, named next coordinates and cached loop bounds
did not change those bytes. Volatile-coordinate, strict/fast FP and size-tuned
variants failed full extent. Do not treat equal size or equal arithmetic as
exactness.

In the actual actor-state context reset is 322/325 with EDI for the mesh
instead of native EAX. Adding the real publisher, the real mesh callback and
both stage-update callers in retained-object diagnostics did not restore the
reset ABI. The separately exact publisher and callback are not thereby exact
in the actor image. See [actor mesh state](ACTOR_STATE_UPDATE.md).

Publication walks rows minus one and uses each row VM's +478 generated buffer.
For each column it copies the complete current-row 28-byte vertex, then the
matching next-row vertex, forming an interleaved triangle strip. All seven
words, including color, RHW and UV, are retained. Zero rows return immediately;
other rows use the signed modulo-2^32 rows-minus-one bound. Nonpositive derived
bounds and zero columns skip copying.

Mode one resets `(-192,0,384,128)`, differing from TH11's height 448. A nonnull
gate with flag 1 skips reset and phase changes. Otherwise every vertex receives
alpha C0. Column amplitude is `24 - column * 24 / (columns - 1)`, not TH11's
constant twelve. Only interior vertices receive sinusoidal XY displacement;
their vertex/source Z values become zero. Phase X advances through columns and
across rows by float-promoted double 0.6684240102767944; phase Y decreases per
row by 1.4959965944290161. Stored phase increments are 0.04908738657832146 and
0.039269909262657166, normalized after rounding to float.

Mode two snapshots radius, subtracts two when minimum is lower without
clamping, and resets a square of the old diameter centered at screen (224,240).
Radial tests use squared XY displacement. Inside points normalize a separate
copied direction, apply factor-scaled radial and sinusoidal offsets, and set
alpha 60; outside points clear alpha. The working displacement Z starts at zero
and subtracts its previous unnormalized value at each point. It is not an
uninitialized C++ local. The separate normalized copy does not overwrite that
carried value. Phase X/Y steps are pi/2 and -0.6981317400932312 through
columns. Interpreting the Y load requires accounting for the preceding
four-byte argument push: native `[esp+18]` still loads the old phase-Y cell,
not the radial temporary. Stored phase Y adds an actual two-step RandomNext32
sample scaled by pi/40 plus its fixed increment. The source retains native
float/double rounds and color-channel conversion operations rather than
replacing them with constant colors or broader precision.

## Stage layer drawing

Layer setup publishes runtime camera two, applies perspective, reloads the
published active camera for its viewport and stores index two. The renderer's
byte at +4B5644 becomes one. Signed instance/object layer selection precedes
culling. Culling receives a local XYZ offset copy, distance squared and the
actual perspective camera. Rejection increments rejected count and clears only
instance flag 1. Acceptance sets object flag 2 and walks the signed primitive
stream; only kind zero draws.

For VM mode bits masked by 0F800000 at least 02000000, primitive plus instance
offsets populate VM +430/+434/+438. Nonzero scales divide by the actual sprite
width/height and set VM flag 8. Fog is enabled only for mode 04000000. The fog
cache is sampled in the separate enable/disable gates and flushed before state
changes. VM flags reload afterward; bit 12 controls depth writes. The native
TH11 mask, fog mode and bit 11 are different. Draw count increments after the
VM service, and stride is read afterward so service mutations affect traversal.
Acceptance sets instance flag 1 and increments accepted count, including empty
streams. A final disabled depth-write state is restored; other state is
retained.

## Comparison and source examples

All nineteen affected units have complete current cold comparison reports and
input/tool/producer receipts. The five previously accepted affected owners
retain zero differences: Stage construction, creation, both seven-byte drawing
callbacks and the 854-byte overlay. Only complete 123-byte publication enters
the exact ledger. The unchanged Stage storage/VM headers need no wider replay.

The update callback now has a linked recipe with the real update body. Its
candidate still pushes its receiver and remains seven versus ten bytes; the
native EBX-receiver convention requires its actual remaining registration/
producer context. No unused callback, forced register or fake ABI was added.
Stage update remains 1840/1742 and object update 151/153. The subsequent actual
culling producer measures layer drawing at 724/728; see
[STAGE_CULLING.md](STAGE_CULLING.md). All full size/ownership/field guards remain.

The reset recipe uses its actual publication body in a small independent mesh
producer. This restores all 325 bytes from the earlier 322-byte opaque-callee
producer, including the native receiver convention. Eleven bytes still differ:
VC9 loads each X/Y step from its x87 stack before adding the stored coordinate;
native loads the coordinate before adding the stacked step. A bounded private
commuted-expression probe did not change these differences and was not
retained. Equal size and commutative arithmetic do not grant credit.

Initial sphere phase analysis missed the argument push before 403604. The first
five producers and source/test inputs were preserved before correcting phase-Y
and the corresponding assertion. Corrected source examples pass. Native sine
calls bind to compiler intrinsic __CIsin, not ordinary stack-argument _sin. The
superseded full reset graph is retained privately; it is not a second canonical
implementation.

The linked graph contains actual update, mesh, object/layer, registered Stage
callbacks, drawing/camera/timer, batch/fog, random and angle providers. The
known normal-COFF angle implementation retains its own compiler lane. The
reset/publication pair also has a small real producer with the actual
publication body. Stage script execution and VM interpretation/drawing remain
external services. Culling has its own maintained source and comparison in
[STAGE_CULLING.md](STAGE_CULLING.md). Independent dynamic producer calls
retain logical receiver, layer and geometry inputs; no fake unused argument is
introduced to force a native private register. Diagnostic address-anchor images
are never run.

`scripts/test-stage-objects.py` builds maintained update/object/mesh/layer,
Stage drawing/callback/camera/timer, random/angle and VM construction code with
real VC9 i386 CRT and Win32 critical sections. D3D/D3DX and the open services
are explicit synthetic fixtures. Complete runtime/renderer fixture storage
includes the observed fog/tint tails. The tests cover signed counts, negative
VM indices and command strides, bound reload, ignored VM/script results,
time-scale mutation, camera normalization/copy ordering, early transitions,
counter wrapping, UV clamps, pause gating, wave interiors, radius overshoot,
carried Z, random state, local culling offsets, depth/fog transitions, callback
stride mutation and integration through the primary Stage drawing entry.
`scripts/test-stage-mesh-publication.py` separately executes actual reset and
publication, checks all vertex words in two interleaved strips, preserves
adjacent canaries and exercises zero/one/negative rows and zero columns. The
update driver deliberately retains a publication fixture to inject controlled
position mutations before distortion.

These checks do not execute original resources, the original EXE or diagnostic
comparison images. Full script/VM ownership, culling codegen, mesh construction,
whole-game linkage, original-resource play and dual-runtime/portability
validation remain open. Private reviews, complete fields, snapshots and logs
are under `.analysis/stage-objects/`. Superseded compiled snapshots were pruned
during handoff cleanup; source/recipe history is in Git. See
[artifact retention](RE_ARTIFACTS.md). Commits stay local; do not push.
