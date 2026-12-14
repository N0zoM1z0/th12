# Stage resource loading, initialization and destruction

The later [actual resource integration](STAGE_RESOURCES.md) executes this family
through real archive/ANM acquisition, activation/update/draw and teardown without
owned-provider fixtures. The focused fixture and historical native contexts
below remain independent observations; selected actual-provider comparisons
are recorded with that integration.

The complete TH12 Stage loader, initializer, destructor and three registered
callbacks now have independently reviewed source. TH10's `StageLifecycle.cpp`
and TH11's `StageLifecycle.cpp`/`StageResource.hpp` supplied structural references;
TH12's physical offsets, camera copy, callback priorities, resource slots and
cleanup order were verified directly.

| Entry | Owner | Native bytes | Candidate bytes | Result |
| --- | --- | ---: | ---: | --- |
| 00402A40 | InitializeStageSceneStorage | 630 | 630 | exact (registration input graph) |
| 00402CC0 | DestroyStageSceneStorage | 603 | 603 | exact (selected lifecycle graph) |
| 004044F0 | LoadStageSceneStorage | 297 | 297 | exact (selected loader graph) |
| 00403EC0 | StageSceneUpdateCallback | 10 | 7 | frontier |
| 00403ED0 | StageSceneDrawCallback | 7 | 7 | exact |
| 00403EE0 | StageSceneOverlayCallback | 7 | 7 | exact |

The existing Stage creator at 00402F40 also becomes complete 159-byte exact with
the real destructor provider. Native public declarations were not altered to
force its private stack-receiver convention.

All native instructions in these six owners are reachable. Explicit span
reviews establish the two seven-byte draw/overlay callbacks missing from the
initial inventory. Their following CC bytes are excluded. The existing
ten-byte update callback and the three larger owners have no external interior
entries, inline tables or escaping non-call branches. Original authorship,
names, nominal classes and production TU organization remain indeterminate.
Stage update/object/mesh source is maintained in
[STAGE_OBJECTS.md](STAGE_OBJECTS.md), with draw/overlay source in
[STAGE_DRAWING.md](STAGE_DRAWING.md).

## Physical Stage and shared storage

Stage still owns 0x3724 bytes with eight embedded VMs at +1CC and three at +2794.
The view now names chains +8/+C/+3600, mutable data +10, object table +14,
instances/script bases +18/+1C, animation +1C4 and raw object-VM storage +1C8.
Variant +35D4, bindings +35DC and cached source +3604/+3608 precede the 0x118-byte
camera at +360C. Named fields preserve the existing constructor/member-array
layout. Unknown data remain opaque rather than being assigned new behavior.

The camera source is a projection of the existing MainRuntime storage at +434,
not a second global camera. Stage publishes through the existing
`g_StagePrimary` cell at 004B43C0 and the secondary cell at 004B43BC. The loader
uses the same filename workspace 004D4F38 already named
`g_SecondaryProgramFilename` by the ECL loader. No separate Stage path buffer or
primary-pointer storage is introduced.

## Loading and initialization

If cached source +3604 is null, loading clears the shared path, appends the
supplied filename and obtains the source/size through LoadResourceFile with
mode 0. Failure returns -1 immediately. A cached source skips both path rewriting
and I/O. Every call allocates a new mutable copy; earlier working allocations
are not freed here. The native caller owns cleanup before reusing that path.

Animation acquisition uses `(variant & 1) + 3` and the copied header's filename
at +10. Failure logs through AppendLog without setting the error-log flag and
retains the copied/cached allocations for teardown. On success, the object table
starts at header +0x90, instance/script offsets become pointers and each signed
object-count iteration fixes one table entry relative to the copied base.
The cached source stays unmodified. The signed short VM count determines raw
`count * 0x4B4` allocation; no VM constructors run for that dynamic buffer.
Native malformed-input and allocation behavior is preserved without new guards.

Initialization snapshots the global variant before loading and publishes the
primary pointer before the load call. Load failure then uses AppendErrorLog
and returns -1; the creator's destructor handles cleanup and clears its published
pointer. It does not restore an older primary pointer.

Success copies all 0x118 camera bytes from MainRuntime, then sets position
(0,0,-600), target offset(0,300,600), up(0,1,0) and eye offset(0,0,0). Distance
squared becomes 9610000. Three actual 36-byte chain elements preserve unknown
flag bits, clear callback auxiliaries, set owned/active low bits and attach the
Stage context. Priorities are 12 for update and 2/5 for draw/overlay. Finally,
initialization clears reset fields +35D8/+94/+E0, sets the timer's previous anchor
to -1 and ORs script flag 1 at +35BC. Registration results are ignored.

## Destruction and member lifetime

The update, draw and overlay chains are removed in that order. Each step
captures the current chain manager, conditionally enters critical section 0,
unregisters, reloads MainRuntime flag 8000 and conditionally leaves. The manager
is reloaded independently for the next chain. A null element still leaves the
other cleanup steps intact.

Destruction frees/clears the mutable data, cached source and raw object-VM buffer,
then destroys/deallocates the optional bindings block. The repeated source-null
store is preserved. The raw object-VM buffer has no element-destructor pass.
Existing binding cleanup marks referenced VMs and releases its owned arrays.

Unless resource flag 1 is set, destruction releases the reserved animation slot
`(variant & 1) + 3` under the native signed/nonnegative and unsigned 32 guards.
This applies even when loading failed before acquiring an animation. After
DestroyAnimationDocument, final deallocation reloads the slot rather than using
a cached file pointer. The slot is then cleared. The primary/secondary globals
are cleared only if they still point to this Stage.

Automatic C++ member cleanup follows the body: auxiliary VMs are destroyed in
reverse order, then the eight main VMs. Their actual 34-byte destructor frees
optional +478 storage. The native vector-destructor calls and generated EH field
remain part of the full comparison. The Stage factory still calls initialization
after a null allocation result and deletes the object on nonzero initialization.

## Compiler and runtime evidence

The native manifests include every decoded absolute operand and external control
destination. Stage recipes include the real creator, initializer, loader,
destructor, callbacks, VM construction, chain operations, binding cleanup,
document destruction and source-level logging/resource/acquisition providers.
The two draw/overlay callbacks also have normal-COFF recipes with their actual
stack-based callees. The update callback requires its still-open private-EBX
callee graph; an ordinary declaration remains a nonexact frontier.

All twenty-five affected units have current cold comparisons and input/tool/
producer receipts. The six previously exact affected owners remain exact:
Reset, allocation, VM destruction, Stage construction, the secondary scene
callback and VM removal. The independent normal-COFF VM constructor does not
include the changed Stage header and needs no replay. Only the three new
zero-difference results enter the exact ledger. No unrelated historical cohort
was rebuilt.

Initialization remains 625/630 and fails the complete-owner size guard. Stage
destruction now owns all 603 bytes and replays every field, but differs at four
register-encoding bytes: the slot reload after document destruction uses EDX
instead of EAX, and the first generated vector-destructor buffer uses EAX
instead of EDX. Loading owns all 297 bytes with seventeen register-operand
differences in allocation/copy, object fixups and raw-VM allocation. The update
callback remains seven candidate versus ten native bytes because its actual
EBX-receiver callee is not yet recovered. None receives exact credit.

The first loader producer retained only constant archive-mode calls and removed
the resource loader's third argument, shifting mid-function fields. The final
graph includes the existing independent dynamic-mode `ResourceFileProbe`,
preserving the native pushed mode zero and complete field positions. The
teardown bounds use a signed nonnegative test followed by an unsigned upper
bound. Preserving those operand types restores both native branches without
padding or artificial register declarations.

`scripts/test-stage-lifecycle.py` runs the maintained Stage loader/init/teardown,
constructor/creator, real chain insertion/removal, binding cleanup, document
invalidation/destruction and both log owners with real VC9 i386/CRT and Win32
critical sections. Explicit fixtures supply resource retrieval, animation
acquisition and the update/drawing services. The drawing owners have their own
D3D/device-fixture driver. Synthetic
STD data exercises copy/relative-fixup behavior, source-cache reuse, signed
object counts, variant snapshotting across I/O, full camera bytes, actual chain
priorities/context and direct callback results. Success/failure cases cover
nonfatal/fatal logs, reserved-slot cleanup on failed loads, retained-resource
flags, mesh VM marking, raw dynamic-VM ownership and member-buffer cleanup.

The old scene-VM lifecycle driver now focuses on VM owners; its Stage service
stubs and duplicated Stage examples are removed. It is rerun alongside the new
Stage integration test. Original STD/ANM resources and full game update/drawing
are not executed. These are owned-source tests, not dual-runtime original-game
or portability acceptance. Diagnostic address-anchor images are never run.
Private reviews, CFG/operand audits, logs and complete comparisons are under
`.analysis/stage-lifecycle/`. Superseded compiled snapshots were pruned during
handoff cleanup; see [artifact retention](RE_ARTIFACTS.md). Commits stay local
under the operator's no-push instruction.

## Exact closure: capture the document and reload the released slot

The native destructor loads the reserved animation document before testing
for null, calls the actual document destruction owner, then reloads the
same captured slot before scalar deallocation. Express both document
lifetimes explicitly in ordinary C++; do not retain the destroyed document
for the final free, or reload the renderer to choose another slot.

The fresh selected lifecycle producer verifies the entire 603-byte primary
PE/MAP/PDB contribution, including all 47 linked fields and EH/vector cleanup
operands. The former four register-byte differences disappear, with no
compiler recipe change. The real VC9 CRT Stage lifecycle fixture passes its
loader, initialization, destruction and error/ownership examples. This
closes the selected destructor, not the separate historical resource-context
recipes or the complete Stage product. The latter contexts have not been
rebuilt at this checkpoint.

    scripts/repo-python scripts/build-match-unit.py --unit destroy-stage-scene-storage
    scripts/repo-python scripts/compare-linked-function.py --unit destroy-stage-scene-storage
    scripts/repo-python scripts/test-stage-lifecycle.py

The two directly affected StageSceneStorage primary regressions also pass
a fresh selected cold producer: constructor 186/186 with all nine linked
fields and creator 159/159 with all seven, zero differences. The sibling
initializer still has a 625/630 complete primary extent in the lifecycle
producer and is not exact. The larger historical resource graphs remain
unrebuilt; only these directly related selected recipes were replayed.

## Exact initializer closure: retain the dynamic registration priority

The smaller lifecycle producer had only one call to AddToUpdateChain,
with priority 12. LTCG specialized away the genuine priority argument
and removed its five-byte EBX initialization in the Stage initializer.
All remaining native instructions, including the camera copies, three
chain constructors, callback setup and timer/reset tail, agreed.
The new independent lifecycle caller retains real factory, update/draw
registration and dynamic resource-load inputs without artificial ABI
parameters. It is a separate selected producer for the initializer; the
603-byte exact destructor's existing graph is unchanged.

The fresh selected cold producer matches all 630 bytes and all 21 linked
fields, zero differences. This is closure of the existing natural C++
initializer by recovery of its surrounding call contract, not a change
to the initializer's instruction-level implementation. The already
passing actual Stage lifecycle CRT fixture uses the unchanged source.
The unchanged destructor receipt still verifies 603/603 and all 47
fields. The larger resource-context recipes remain historical nonexact
observations and are not claimed to close.

## Exact loader closure: capture allocation and live copy inputs

The native loader captures the cached source size for allocation, reads
the live copy size and source after allocation, publishes the returned
working allocation before memcpy, and then reacquires the working header
after animation acquisition. The three object/instance/script pointer
publications use that header. The VM allocation uses the signed short
count promoted to int and native 32-bit size arithmetic. Express these
lifetimes directly with ordinary typed C++ locals, leaving the per-object
fixup loop and error behavior unchanged.

The retained-provider baseline reproduced 297 bytes and seventeen
differences. The explicit captures close all seventeen; a fresh selected
cold primary PE/MAP/PDB comparison verifies 297/297 bytes and all eleven
linked fields, zero differences. The real Stage lifecycle fixture was
recompiled for the changed loader and relinked with its unchanged
providers; all existing loading, cached-source, error and lifetime cases
pass. Other selected lifecycle comparison receipts include the loader
as a support input and need refresh before their next strict replay.
The much larger resource-context recipes have not been rebuilt.
