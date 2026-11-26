# Scene renderer construction and destruction

`ConstructSceneRenderer` reconstructs the complete `45DFA0..45EA13` constructor.
The 2676-byte primary-TU PE/MAP/PDB owner passes cold VC9 comparison with all
126 linked fields and zero differences. Its ordinary C++ constructor declaration
naturally retains the native stack receiver, EAX this result and RET4 in the
placement-construction context. The original nominal class, authorship and
production TU remain indeterminate.

Independent boundary/CFG review covers 821 instructions, including the owned
three-byte skipped LEA at `45E10D`; all other 820 instructions are reachable.
There are no external interior entries. Following CC padding is excluded.
The real caller at `44F762` allocates `88ED54` bytes and calls construction on
success, then publishes EAX through `g_RenderBatch` at `44F77F`. Construction
itself does not publish or replace that global.

## Complete physical allocation and member lifetime

The new `SceneRendererView` reconciles the existing pool, file-slot, batch,
registry and tint projections without changing their maintained declarations.
Unknown members remain opaque; the complete size is `88ED54`.

| Offset | Observed storage |
| --- | --- |
| `000000` | Four `0x28`-byte surface records with a first-word key |
| `0000BC` | 4096 inline `0x4B4`-byte VMs |
| `4B40BC` | 4096 occupancy bytes, then signed cursor at `4B50BC` |
| `4B50C0` | 32 animation-file pointers |
| `4B5140` | World matrix |
| `4B5180` | One independent VM |
| `4B5638` | Drawing mode and following state-cache fields |
| `4B56A0` | Textured count, then 131072 28-byte vertices and two pointers |
| `8356AC` | Primitive count, `0x50000` bytes of buffer storage and two pointers |
| `8856B8` | Primary and secondary head/tail pairs |
| `8856C8` | 32 layer-head VMs |
| `88ED48` | ID counter, tint and tint-enabled word |

C++ member construction runs the existing VM constructor for the pool, the
independent VM and the layer-head array. The two vector-construction calls,
constructor/destructor address fields and generated EH state remain in the
complete comparison. Then the body clears **all** `88ED54` bytes. Only the
4096 pool VMs receive Reset afterward. The independent VM and layer heads
remain entirely zero, including the constructor's former sprite sentinel.
No speculative Reset pass is added for them.

Mode becomes one, texture/blend/geometry and the observed cache fields become
zero, byte `4B5644` becomes FF, and the four surface keys become -1 in increasing
surface order. Batch base/end pointers remain null here; the separate buffer
resetter is responsible for setting them later. The separately reviewed native
destructor is described below.

## Global quad templates

The constructor initializes RHW to one and UVs to `(0,0), (1,0), (0,1), (1,1)`
for both the existing 28-byte `g_AnimationQuad` at `4D47E8` and four 24-byte records
at `4D4788`. The latter are named `g_AnimationTemplateQuad`, with an opaque
12-byte prefix and observed RHW/U/V words. Their consumers and original vertex
type remain unreviewed. The stores leave both arrays' earlier fields untouched;
the textured quad's diffuse colors are also untouched.

The native chained-assignment store order is retained. Correcting that order
was required to preserve fixed global addends. The final four surface-key
stores also retain native order: a reverse chained assignment produced ten
real code-byte differences despite an equal 2676-byte owner. Neither field
reordering nor equal size was accepted as exact.

## Registered chains

The constructor allocates thirty 36-byte chain elements. Their initialization
preserves unknown flag bits, clears callback auxiliaries and links, sets the
link's owner, then ORs low bits 3 and stores the renderer as context. No element
pointer is stored back into the renderer. Registration results are ignored.
The two updates are primary at priority 27 and secondary at priority 8.

The 28 draw registrations bind layers 0 through 25, then 30 and 31. Layers
26 through 29 have no registration in this owner.

| Layer | Draw priority |
| --- | --- |
| 0–4 | 4, 6, 8, 9, 11 |
| 5–10 | 13, 16, 17, 18, 19, 20 |
| 11–15 | 23, 25, 26, 28, 30 |
| 16–20 | 34, 36, 38, 41, 42 |
| 21–25 | 50, 51, 52, 63, 64 |
| 30, 31 | 66, 65 |

Allocation/registration order is layers 0–20, 23, 24, 25, 22, 21, 30, 31;
the actual chain service sorts by priority. All 28 drawing callback bodies now
have complete source and cold exact comparisons; see
[SCENE_RENDERER_CALLBACKS.md](SCENE_RENDERER_CALLBACKS.md). Their distinct target
entries, existing primary/secondary update bodies and real chain registration
are maintained sources in the constructor comparison. The current diagnostic
entry also supplies independent camera/batch calls to preserve those genuine
interfaces. Constructor 2676 and primary callback 10 retain zero differences
with this actual drawing graph.

Finally the live runtime device receives `SetVertexShader(NULL)`. Its HRESULT
is ignored. This constructor does not initialize the entire device pipeline.

## Primary update callback closure

The actual constructor supplies the callback address use at `45E15D`, replacing
the earlier unrooted primary callback context. A separate cold recipe makes
`SceneAnimationUpdate.cpp` the primary source and retains the real constructor,
VM and chain providers. `SceneAnimationPrimaryUpdateCallback` at `460C30` now
matches all ten bytes and its one UpdateSceneAnimationPrimary callee field with
zero differences. No callback ABI change or unused input was added. Its current
family is `build/match-linked/SceneRendererUpdateCallbacks/`. The existing
secondary callback recipe is unchanged; complete list-update owners remain
nonexact and retain their existing recipes.

## Verification and open work

`scripts/repo-python scripts/test-scene-renderer-construction.py` runs the
maintained constructor/destructor, VM construction/Reset/removal/publication and
actual chain insertion/removal with real VC9 i386 CRT and Win32 critical sections.
Explicit fixtures supply update/draw/release callbacks, the device and seeded
allocations. Two constructions,
with critical locking disabled/enabled, check the complete non-pool storage,
all pool VMs, callback/context/priority mappings, preserved unknown flags,
untouched quad fields, unchanged global renderer, and the final shader call
returning E_FAIL. The driver uses its own output directory,
`build/tests/scene-renderer-construction/`, rather than the earlier accidentally
shared Stage-drawing directory. Destruction checks are described below.

The diagnostic PE has explicit address anchors for unresolved lower services
and is never executed. Constructor exact codegen, callback
codegen, whole-product closure and original-game runtime equivalence remain
separate. The full game is still a skeleton. Private read-only review, caller
allocation evidence, CFG/field audit, cold comparison, frozen owner inventory
and source-driver logs are under `.analysis/renderer-constructor/`; the current
constructor artifact family is `build/match-linked/SceneRendererConstruction/`.

## Renderer destructor at 45EA40

`DestroySceneRenderer` now has complete source for `45EA40..45EB24`, 229 bytes.
Independent review covers all 67 reachable instructions, including the seven-
and three-byte loop-alignment LEAs at `45EA79` and `45EA9D`. Unlike the
constructor's skipped LEA, both are reached on the first nonempty-list pass.
There are no external interior references. Both boundaries, EH state and all
nine absolute/control fields were reviewed; original origin remains indeterminate.

The body drains the primary list before the secondary list, saving each next
node **before** invoking the actual `RemoveSceneAnimationVm` owner. Release
callbacks therefore run with that owner's original head/tail, unlinking,
occupancy and generated-buffer protocol. In particular, a callback changing the
live next link does not change the destructor's saved iteration cursor.
The destructor adds no critical-section guard of its own.

Automatic member destruction then visits the 32 layer-head VMs in reverse order,
the standalone VM and all 4096 pool VMs in reverse order. The two generated
vector-destructor calls, VM destructor address uses and standalone inline
free/clear at physical `4B55F8` are included in the complete owner. Unlisted
pool VMs still receive member destruction. Listed inline VMs have already freed
and cleared their optional generated buffers during removal, so the subsequent
array pass observes null pointers. Heap VMs are destroyed/deallocated by removal.

This owner does not release animation-file slots, surface resources or the
thirty registered chain elements. It neither frees the enclosing renderer
allocation nor clears `g_RenderBatch`. The reviewed outer caller at `44FBBA`
invokes destruction, deallocates the saved renderer at `44FBC0`, then clears the
global at `44FBCD`. Wider resource/chain shutdown remains separate work.

The first cold primary-TU owner is 227/229 bytes with all nine candidate fields
decoded and complete PE/MAP/PDB ownership verified. Complete comparison rejects
it on size. The candidate loads each node's VM directly into ESI before saving
next in EBX; native saves next first, loads the VM through EAX and then transfers
it to ESI. The second loop's branch/alignment layout also differs. Original
receiver/TU context remains the lead; no padding or unused ABI input is added.
This owner receives no exact credit. Constructor 2676 and primary callback 10
were separately cold-rebuilt after the shared header update and retain every
field with zero differences.

The lifetime driver publishes primary/secondary pool and heap VMs through the
actual list owners, adds unlisted/child/standalone/layer-head buffers and runs
the actual renderer destructor. Release callbacks check that member buffers
and inline occupancy are still live. A changed next link still permits all
four listed releases, in primary-then-secondary order, and both heap deletions.
Raw bytes of the still-allocated enclosing storage confirm all pool, standalone
and layer generated-buffer pointers were cleared, child marking occurred, and
file/surface storage remained unchanged. Registered chains and the global
renderer remain for explicit fixture cleanup. These checks use real CRT frees;
they do not establish exception unwinding or original-game runtime equivalence.

Current destructor artifacts/receipt are in
`build/match-linked/SceneRendererDestruction/`. Full target/caller review,
CFG/field audit, candidate ownership/fields, complete comparisons for all three
affected units and lifetime-driver logs are under `.analysis/renderer-teardown/`.
The subsequent drawing-callback batch also cold-rebuilds these three owners
with all actual callback bodies: constructor and primary callback remain exact,
destructor remains 227/229. Those current reports and receipts are summarized
under `.analysis/renderer-callbacks/`.
