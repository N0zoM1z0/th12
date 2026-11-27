# Stage execution — R03 C2 entry obligations

R03 C1 now supplies actual render-target lifetime, baseline device state and
surface capture with real file binding/VM execution. Stage source owners already
exist, but their focused drivers still replace some owned acquisition, VM,
transition, mesh or drawing providers. Preserve those narrow observations and
close the actual dependencies before accepting a Stage execution source gate.

## Correct the transition contract before integration

Native DrawStageSceneStorage calls 4529A0 at 40391D with **six** stack words:
`(3,30,0,0,0,11)`. Complete factory `4529A0..4529F4` owns 85 bytes and returns
with RET18h. It allocates 44h bytes, initializes the embedded timer's flag,
clears the complete object, sets object flag two and forwards the receiver plus
all six words to 452A60. Allocation failure returns null. This is native evidence
for a real sixth argument, not permission to add an unused ABI parameter.

The earlier maintained Stage header/caller and synthetic fixture used only five
words. C2 now corrects the source call, declaration, both drawing/object fixtures
and linked binding symbol coherently. The three intermediate words retain
neutral names pending initializer/callback type review. The earlier five-word
source examples did not validate the native transition contract.

The complete initializer `452A60..452EF3` owns 1172 bytes including its nine-cell
switch tail at 452ED0. It registers actual update/draw callbacks using the
existing chain services. Its sixth forwarded factory word feeds draw priority:
after tracking the initializer's pushes, `[esp+2C]` at 452E01 is that word and
is passed to AddToDrawChain at 452E12. Stage's observed value is eleven.
Review the other words and all callback owners before assigning their final
types/names or writing the initializer. Invalid modes do not gain a fabricated
safe fallback. Linear decoding of the private table is not executable CFG proof.

### Consumer correction checkpoint

Both Stage drawing/object real-CRT drivers pass after the six-word correction.
The transition fixture now checks the native priority eleven and all three zero
intermediate words. It remains an explicit owned-provider fixture, so these
focused examples do not close actual transition integration.

| Selected owner | Candidate/native bytes | Complete result |
| --- | --- | --- |
| Main Stage draw | 1134/1133 | Full-size rejection; all 80 candidate fields decoded |
| Overlay Stage draw | 854/854 | Cold exact retained; all 69 fields, zero differences |
| Draw callback | 7/7 | Normal COFF exact retained; its sole relocation |
| Overlay callback | 7/7 | Normal COFF exact retained; its sole relocation |

All four directly selected owners are cold-built with current input/tool/
producer provenance. The incomplete five-word main candidate had 1132 bytes;
adding the required argument does not by itself close exact codegen. No prefix,
shifted-field or size-only credit is granted and no comparison rule changes.
Actual transition providers and Stage callers are the next useful context.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-stage-scene-storage --unit draw-stage-scene-overlay --unit stage-scene-draw-callback --unit stage-scene-overlay-callback
scripts/repo-python scripts/compare-linked-function.py --unit draw-stage-scene-storage
scripts/repo-python scripts/compare-linked-function.py --unit draw-stage-scene-overlay
scripts/repo-python scripts/compare-coff-function.py --unit stage-scene-draw-callback
scripts/repo-python scripts/compare-coff-function.py --unit stage-scene-overlay-callback
scripts/repo-python scripts/test-stage-drawing.py
scripts/repo-python scripts/test-stage-objects.py
```

## Transition provider source closure

The initializer's actual callback-address stores identify these reviewed owners.
All now have maintained source; exact and frontier results remain separate:

| Owner entry | Current complete ledger extent |
| --- | --- |
| 451ED0 | 93 bytes, actual update source, cold exact |
| 452350 | 132 bytes; source and cold exact viewport draw |
| 4523E0 | 130 bytes, actual update source, cold exact |
| 452470 | 74 bytes; source and cold exact inset draw |
| 4524C0 | 123 bytes, actual update source, cold exact |
| 452540 | 64 bytes; source and cold exact fullscreen draw |
| 452580 | 74 bytes; source and cold exact second inset draw |
| 4525D0 | 172 bytes, actual update source, four-byte frontier |
| 452680 | 81 bytes; source and cold exact alternate draw |
| 4526E0 | 265 bytes, actual update source, cold exact |
| 4527F0 | 361 bytes, actual update source, 354-byte frontier |
| 452960 | 27 bytes; source and cold exact release callback |
| 4529A0 | 85 bytes; actual six-word factory, cold exact |
| 452A60 | 1172 bytes including alignment/table; equal-size initializer frontier |

Direct calls from the reviewed callback bodies additionally expose the existing
reviewed 451F30/499 (called by 452350/452470/452540/452680) and cleanup 452F00/166
(called by 452960). Already owned providers include actual SetStageTimer,
AdvanceStageTimer, RandomNext32, FlushRenderBatch and UnregisterChainElement.
The CRT delete/new providers stay library bindings. The reviewed sixteen-owner
transition graph now has actual timer, RNG, chain, drawing and lifetime providers,
with all nine factory modes executed through real draw/update and cleanup in
both locking modes. Initializer and two update callbacks retain complete
native frontiers; the scoped source gate grants no extra exact credit.

The [bounded owner review and actual creation graph](SCENE_TRANSITIONS.md) retain
five previously missing callback boundaries and indeterminate origins. The
earlier register mistakenly called 451F30 untracked; its existing reviewed row is
preserved. Neighbor 452140/517 is not called by this sixteen-owner graph and its
separate role remains unclaimed. Actual Stage integration is next: existing
focused Stage fixtures do not establish it. Whole-product/runtime remain open.

## Dependency order

1. The scoped transition source gate now passes: six-word factory/initializer,
   actual callbacks, chains and rendering helpers have bounded execution
   examples. Integrate this actual creation path into Stage's transition branch;
   preserve its three full codegen frontiers without broad historical replay.
2. Integrate Stage script/object/mesh update with actual R02 interpretation,
   factory/binding and generated vertices, retaining the runtime camera alias.
3. Integrate actual culling, layer traversal, perspective/camera, fog/state and
   R03 drawing. Exercise the native transition branch as well as ordinary draw,
   overlay and retained-mesh paths; null fixtures cannot close those obligations.
4. Close acquisition/init/teardown against their actual resource and animation
   providers, preserving the reviewed source-cache, slot and destruction rules.

Keep complete native comparisons, exact codegen, the scoped source gate, native
product and original/reconstructed runtime separate. Conditional timing/record
providers still belong to R05/R07 before full frame closure in R08.

## Actual script/object/mesh update integration

The initial `test-stage-execution.py` update checkpoint used 53 actual owned
translation units; the drawing follow-up below extends the current driver. Stage update calls actual object iteration, Stage interpretation and ANM
execution. Stage command fourteen performs actual reset/binding and ANM execution;
command seventeen performs actual mesh destruction/construction, row VM factory,
pool allocation, binding, list publication, lookup and generated-strip allocation.
No owned provider in this graph is replaced by a test function.

The real-CRT examples pass with locking disabled/enabled. Synthetic ANM programs
write independent markers, bind a sprite and finish one object while another
continues. A Stage program changes camera position, binds a script VM and writes
the runtime command cell on its next frame. The examples verify object lifetime,
actual binding counts and VM/script clocks, plus the complete runtime camera-two
copy and observed Stage update gates.

Command seventeen constructs 17-by-7 and then 17-by-17 meshes through the actual
renderer pool and ANM script 51h. Every row retains actual ID, layer, sprite,
point-count, mesh and callback bindings. Reset publishes baseline strips before
Stage's distortion modifies interior vertices; invoking the actual row callback
then republishes every adjacent-row strip. The test compares every published
vertex with its source. A live distortion gate preserves the existing mesh and
phase. Replacing the mesh marks old row VMs for removal through actual binding
cleanup; sphere update advances the actual RNG. No publication hook injects or
manufactures positions.

SDK math forwards to `d3dx9_40.dll`, the DLL name imported by the canonical PE.
Wine supplies those SDK implementations, rather than test-authored normalize/
projection/matrix math. This is a source integration check, not original Windows
SDK or original/reconstructed game runtime equivalence. SDK drawing endpoints
and Stage acquisition/teardown are outside this first update checkpoint.

Stage command thirteen stores to canonical 4CF2A8, runtime +9C0h. The test's
single shared runtime storage explicitly extends through that cell, beyond the
partial MainRuntimeView and StageRuntimeView projections. This preserves the
existing global alias without claiming a complete original runtime class size.

```bash
scripts/repo-python scripts/test-stage-execution.py
```

The focused historical Stage drivers retain their narrower fixture observations.
This actual update graph is the prerequisite for the next drawing/transition
integration, then acquisition/init/teardown. Selected actual-provider native
comparisons are tracked separately below; passing source examples add no exact
credit. Complete C2, native product and original/reconstructed runtime are open.

### Cold actual-provider update contexts

The three selected Stage update/object/script recipes now use the actual
53-source dependency graph and independent Stage/mesh/geometry inputs. Their
ordinary declarations and native target extents are unchanged. Cold pinned VC9
builds produce complete public primary-TU PE/MAP/PDB contributions:

| Owner | Native bytes | Candidate bytes | Native/candidate fields | Result |
| --- | ---: | ---: | ---: | --- |
| UpdateStageSceneStorage | 1742 | 1789 | 53/54 | Full-size rejection |
| UpdateStageSceneObjects | 153 | 151 | 1/1 | Full-size rejection |
| ExecuteStageSceneScript | 3120 | 3100 | 92/92 | Full-size rejection |

Every candidate's entire owned extent is decoded and normalized. No prefix,
matching field count or source example enters the exact ledger. The earlier
partly anchored update/script contexts produced 1840/3088 bytes; actual ANM and
pool bodies change optimization and yield 1789/3100. Those sizes remain
frontiers, not a proxy for semantic or whole-product completion.

Objects retains a stack receiver and actual stack-argument ANM call. Its
candidate reserves one local word and reuses the dead incoming parameter slot
for the live count; native reserves two words. Loop alignment/control flow and
the frame teardown consequently differ. No padding, dummy local or forced ABI
is added to fill the two-byte size gap. Main update additionally retains two
separate final phase-Y NormalizeAngle calls where native shares one tail call
between its two distortion modes. Original class/TU/profile and float lowering
remain later convergence evidence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-stage-scene-storage --unit update-stage-scene-objects --unit execute-stage-scene-script
scripts/repo-python scripts/compare-linked-function.py --unit update-stage-scene-storage
scripts/repo-python scripts/compare-linked-function.py --unit update-stage-scene-objects
scripts/repo-python scripts/compare-linked-function.py --unit execute-stage-scene-script
```

## Actual drawing and transition integration

The current driver extends the initial update checkpoint to 72 actual owned
translation units, with real renderer construction/destruction and buffer reset,
culling, layer traversal, camera/perspective/fog, all ANM drawing providers,
renderer update/removal and the complete transition graph. The same real-CRT
examples pass with locking disabled/enabled; no owned service is replaced.

Renderer construction is a real prerequisite: it initializes ordinary quad RHW
and template state. A zeroed synthetic renderer alone left RHW uninitialized in
the first drawing attempt. The driver now invokes the maintained constructor,
verifies its real chain installation/quad initialization, detaches those chains
through actual removal to isolate Stage inputs, and calls the actual buffer
resetter. Renderer teardown uses its actual destructor. It does not seed a
replacement quad or insert a test implementation of initialization.

An ordinary Stage object binds/executes a real ANM program, passes actual
perspective culling with the Wine SDK math implementation, traverses its Stage
layer and submits a buffered six-vertex quad. A distant instance exercises the
actual rejection path and counters. Overlay creates a layer-26 VM through the
actual pool/factory and builds the draw list through actual primary update.
Buffered quad submission occurs after the layer lock is released; the test
checks that deferred flush protocol at the synthetic GPU endpoint.

A Stage-created 17-by-7 mesh supplies sixteen actual row VMs. Actual primary
update builds their layer-28 list. After a vertex changes, actual layer traversal
invokes the installed row callback and all sixteen strips reach the GPU with
every submitted vertex matching the current mesh. These strips submit directly
while the layer's actual lock is held. Destroying the mesh and running actual
primary update removes every marked row, frees generated buffers and clears
pool usage/list state. No manual draw-list or strip publication substitutes for
those providers.

The Stage transition branch calls the actual factory with `(3,30,0,0,0,11)`.
Its registered update/draw elements retain priorities fourteen/eleven and actual
owner values. Actual draw dispatch submits the black inset rectangle; overlay
finishes the Stage timer protocol; actual update dispatch advances the fade and
then invokes auxiliary self-deletion of both chains at frame thirty. Lock depths
and lists return to zero/empty. SDK failures are ignored where the owned code
ignores them; no address-anchor image is run.

```bash
scripts/repo-python scripts/test-stage-execution.py
```

This passes the bounded Stage update/draw/transition source integration gate.
Actual Stage acquisition/init/teardown remains the next C2 prerequisite. The
native codegen frontiers, full C2, complete executable and original/reconstructed
runtime gates remain separate and open. SDK math under Wine and synthetic GPU
inputs do not establish original-game rendering or native SDK byte equivalence.

### Cold actual-provider drawing contexts

Two additional drawing recipes preserve the canonical accepted contexts and
supply the actual 68-source Stage/ANM/drawing/transition graph. Independent
factory words, chain priorities, layer inputs, camera/runtime and timer inputs
remain real logical inputs; no ABI declaration is changed. Both selected
owners were cold-built as a complete shared primary-TU family.

| Owner | Native/candidate bytes | Exhaustive fields | Complete result |
| --- | ---: | ---: | --- |
| Main Stage draw, integrated | 1133/1105 | 80 | Full-size rejection |
| Overlay Stage draw, integrated | 854/854 | 69 | 25 byte differences |

Every candidate's complete owned extent is decoded and normalized. Overlay
replays all 69 fields but differs at offsets 0..23 (excluding unchanged bytes)
and 844/850 in register-save/gate/restore ordering. Its core size and linked
fields do not grant exact credit. The accepted canonical overlay remains under
its unchanged existing recipe; this additional provider context is nonexact.
Main's native prologue establishes an eight-byte-aligned frame; the integrated
candidate uses a different ordinary frame/register arrangement. It remains a
complete 1105-byte frontier with all eighty fields decoded.

The first integrated producer already gave 1105/854 with the same 25 overlay
byte differences. Retaining independent camera/runtime/timer calls cold-rebuilds
to the same results. Thus those helper inputs alone do not close the remaining
frame/save/TU differences. Keep this negative finding before repeating that
experiment. No padding, artificial return/register declaration, masked table or
matching-prefix credit is introduced.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-stage-scene-storage-integrated --unit draw-stage-scene-overlay-integrated
scripts/repo-python scripts/compare-linked-function.py --unit draw-stage-scene-storage-integrated
scripts/repo-python scripts/compare-linked-function.py --unit draw-stage-scene-overlay-integrated
```

Next source gate: actual Stage loading, reserved-slot ANM acquisition, relative
fixups/source-cache reuse, initialization and teardown. Preserve raw dynamic-VM
allocation and the initializer's disabled chain bits. Trace their later binding/
enabling callers before claiming a runnable Stage startup. Complete native
exact, product and original/reconstructed runtime closure remain open.


## Activation prerequisite for actual initialization

[Stage control review and reconstruction](STAGE_CONTROL.md) identifies the
actual 4056E0 activation that follows disabled-chain/raw-VM initialization.
The 74-provider driver now executes it and both real retained/primary countdown
controls. Both countdown controls are now cold exact; activation retains its
complete native frontier.
This resolves the later-binding/enabling lead above. The parent 4227C0/989
session/gameplay orchestration belongs to R08. Actual resource acquisition and
Stage initialization/teardown remain the next C2 source gate.


[Shared resource prerequisites](STAGE_RESOURCE_SUPPORT.md) additionally close the
missing runtime-unlock/trace declarations in maintained source. The actual
archive/resource and reserved-slot ANM acquisition path remains to be integrated
through Stage initialization, the newly sourced activation and teardown.

## Actual archive/ANM acquisition and Stage lifetime integration

[Stage resources](STAGE_RESOURCES.md) extends the real-CRT driver to 96 actual
owned translation units. Both lock modes pass generated compressed STD and ANM
archive loading, real cipher/decompression/Pbg I/O, actual reserved-slot document
acquisition/decoding, copy/fixups/cache reuse, disabled chain registration,
activation, ANM marker/clock and billboard GPU submission, resource retention,
deletion and missing/invalid-resource cleanup. The test preserves raw dynamic-VM
allocation and uses actual SDK math with explicit device/stream inputs. No owned
provider is replaced. Initialization and update share runtime camera two; each
load checks all camera bytes against its current input before overrides.

Selected cold acquisition/lifetime contexts are complete: creator is exact at
159 bytes/all seven fields; initializer 619/630, loader 297/297 with shifted
fields and destructor 603/603 with four register bytes remain explicit frontiers.
Independent registration input and a separate return-consuming warm diagnostic
do not close those differences. Historical accepted producers remain preserved.

Together with the earlier actual update/mesh/draw/transition examples, this
passes C2's bounded dependency gate. Next is R04's actual program installation/
extension and reference/stack graph, using these resource providers. Existing
exact rows, original production TU/global data, R08 orchestration, native product
and original/reconstructed runtime remain separate.
