# Scene animation allocation, binding and publication

Ten TH12 owners now have independently reviewed source. TH11's
`AnimationVmFactory.cpp` supplied the publication and lock structure; TH10's
`AnmManager.cpp` supplied the two-slot pool pattern. Neither game's VM layout,
flags, reset policy or factory signature was copied as a TH12 contract.

| Entry | Maintained owner | Native bytes | Candidate bytes | Result |
| --- | --- | ---: | ---: | --- |
| 004027E0 | ConstructSceneAnimationVm | 107 | 107 | exact |
| 00402520 | ResetSceneAnimationVm | 315 | 315 | exact |
| 00461250 | PublishSceneVmPrimaryBack | 123 | 123 | exact, title caller graph |
| 004612D0 | PublishSceneVmPrimaryFront | 118 | 118 | exact, title caller graph |
| 00461350 | PublishSceneVmSecondaryBack | 123 | 123 | exact, title caller graph |
| 004613D0 | PublishSceneVmSecondaryFront | 118 | 118 | exact, title caller graph |
| 004621C0 | AllocateSceneAnimationVm | 200 | 200 | exact |
| 00454D10 | BindSceneAnimationScript | 223 | 223 | exact, actual surface-capture graph |
| 00454DF0 | BindSceneAnimationScriptAtPosition | 228 | 228 | exact, same graph |
| 004615A0 | SceneAnimationFileView::CreateVmId | 369 | 369 | frontier, actual surface-capture graph |

Each complete contiguous body was decoded and independently traversed: all
instructions are reachable, every branch stays in its owner, and there are no
external interior entries or inline tables. Following CC padding is excluded.
Original authorship, names, nominal class definitions and production TU layout
remain unknown. The current graph links the [interpreter source](ANIMATION_VM_EXECUTION.md)
at 00455630; its own full comparison remains nonexact.

## TH12 physical storage and ordering

Heap size and inline stride independently establish a 4B4-byte VM. The renderer
owns 4096 inline VMs from +BC, occupancy bytes at +4B40BC and a signed cursor
at +4B50BC. Allocation checks the current slot and at most one successor, wrapping
with signed modulo 4096. The first free slot is returned unchanged; the second
free slot is reset before marking it used. When both are occupied, allocation
allocates a heap VM, constructs it on success and calls Reset on the result
without a null guard.
It does not scan the rest of the pool. Every route advances the cursor once
more after selecting the VM.

Construction runs twelve timer-member initializers before clearing all 4B4
bytes and setting spriteId +3E4 to -1. These initializers explain the native flag
masks preceding memset. Reset preserves layer +20 and the raw offset triple +430,
clears the whole VM, restores those fields, installs unit scales/identity matrix,
white color, low flag word 7, timer previous -999999, ten zero durations and both
node owners through per-node Reset operations. Reset does not restore the
constructor's sprite sentinel.

Publication owns the update node +4, not the draw node +10. Primary head/tail are
renderer +8856B8/+8856BC; secondary head/tail are +8856C0/+8856C4. Inserting behind
a tail preserves its existing successor and repairs that successor's previous
link. Prepending inserts the old head after the freshly cleared new node.
The common counter +88ED48 increments modulo 2^32, skips zero and is copied to
both VM +0 and the by-value ID result. These fields extend beyond the earlier
lookup-only renderer view; the new view shares the existing g_RenderBatch
storage rather than introducing a second registry.

Successful file binding resets the VM, copies script/file IDs to +3EA/+3E6,
clears mask C00, installs file +3F8 and both instruction pointers, lazily sets the
VM timer's scale to 004B2ED0 and previous to -1, clears flag 1 and executes. The
positioned variant also copies the supplied triple to +424 after reset. A missing
script or busy document clears the entire VM with memset. Both success routes
increment renderer +A0 after execution, reloading g_RenderBatch so a callback's
replacement renderer receives the increment. Interpreter return values are
ignored. TH11's mask 600 and nonresetting binding are different.

The factory has five actual inputs and a hidden ID result. It increments the
existing document +130 counter before allocation. A negative supplied layer leaves the VM's existing layer
unchanged.
It sets `flags2` bit 0 at VM +480 before binding; successful binding subsequently clears
it through Reset. Keep this observed order. Optional coordinates populate the
preserved offset: flag 1 computes `(double(x) + 32.0) + 192.0` and
`double(y) + 16.0` before float stores. Flag 8 chooses positioned binding and requires a valid supplied pointer.
Flags 2/4 choose front insertion and the secondary list. Invalid binding still
publishes an ID and retains the incremented file counter.

Native 4615A0 receives **layer in EAX and position in ECX**, with stack words
file, hidden ID output, script and flags, ending RET16. The reviewed entry copies
EAX to EBX before testing/storing VM layer+20, and ECX to EDI before the optional
position branches; script is loaded later from entry stack+0C. A caller's EAX 23
is therefore layer 23, not script 23. In particular 421740 supplies script 0/layer 23,
and the retained-animation constructor 41F900 supplies scripts 0..3/layer 23.
The instruction-UI package corrects the older direct-callee label which confused
these physical inputs. Source declarations retain five logical inputs and leave
private registers to the actual compiler context.

MainRuntime flag 8000 controls critical section 9 and depth byte 9. The flag is
read again after binding/execution/publication before unlock. A callback can
clear it and cause the native unlock to be skipped; no cached lock flag or
exception guard was added.

## Compiler and runtime evidence

The normal-COFF constructor and linked owners have complete native field
manifests, including every decoded absolute operand and control destination.
PE relocation metadata alone is insufficient for the fixed native image.
Current creation recipes retain the actual menu caller, file binding, allocation,
publication, related/inherited creation and the real Stage constructor provider.
Update/removal sources are scoped to their own actual callback graph. Diagnostic
address-anchor images are not runnable games.

Construction 107, Reset 315 and allocation 200 pass complete cold comparison.
Allocation's earlier single-byte ESI/ECX constructor-receiver frontier is closed
by Stage's actual 8+3 member-array constructor callbacks; see
[SCENE_ANIMATION_LIFECYCLE.md](SCENE_ANIMATION_LIFECYCLE.md). No artificial callback
or callee-ABI waiver was added. The standalone normal-COFF constructor and the
linked callback producer both retain the required ECX constructor entry.
The early menu builds were 116/123 for back publication, 93/118 for front
publication, and 200/223 for the ordinary binder, before the actual title
and capture graphs were retained. All four native
publishers take the VM in EBX and the hidden ID output in EAX and return
without stack cleanup. The front variants retain the successor-repair branch
of `InsertAfter` even though the new node was cleared just before it. The
native clear writes owner, next, then previous. The initial 193/369
factory result specialized the layer, null position and zero flags to the
menu caller. The earlier position-binder graph had a 373/369 factory
with all publication routes still present. The selected title graph now
binds the actual member rather than the free-function adapter; that
factory body is still nonexact.

The positioned binder captures the script pointer once after `Reset` and
writes both instruction fields from it. The second table load previously
kept by VC9 changed extent and private argument allocation. The general
factory and the actual normal-COFF `CaptureRuntimeSurfaces` caller keep the
ordinary binder stack contract distinct: the positioned binder receives EDI
file, EAX VM, EBX position and a stacked script, then `RET 4`. Selected cold
228 bytes and all five linked fields match exactly. Its two native calls are
`0x00414183` (actor state) and `0x00461688` (general creation); the complete
range has no encoded absolute or interior references. The real interpreter
CRT fixture verifies independent XYZ, reset-before-copy on an aliased
position, script execution and missing/busy clears. This does not prove the
full state update or game runtime.

### Match both binders through the actual capture caller

The regular binder also reads the script pointer just once **after** reset,
then publishes the same value to VM+3ECh and +3F0h. Do not reuse the
pre-reset existence check or load the table again between the two stores.
In the retained graph, the second load made the ordinary binder 232 bytes;
a single live capture recovers 223/223 and every native field offset. A
normal-COFF binder control keeps the file ABI but does not recover the
native aligned entry and private Reset input. Keep the actual caller as
normal COFF, not the binder.

The selected cold producer retains the normal-COFF `CaptureRuntimeSurfaces`
caller, the real typed general creator and the interpreter. The ordinary
entry has ECX file, stacked VM and script, eight-byte stack alignment and
`RET 8` without forced alignment or dummy storage. The two primary
contributions replay **223/223 and 228/228** with zero differences,
including all five linked fields in each. The focused factory/record-cleanup
CRT suite passes the regular and positioned binding, clear paths and
renderer replacement cases. These matches do not make the callers or
interpreter exact.

### Recover the factory bind order and the unseeded result

In the general creator, test the positioned flag and fall through to the
ordinary binder when it is clear. The selected capture graph then places
the ordinary and positioned call fields at native +215 and +233. The
return object is assigned by one of all four publishers before release;
do not initialize the caller's result to zero first. The empty ID
constructor is private to this factory staging path.

The cold primary member is **369/369** with all 18 roles and 94 differing
positions after role binding. Strict replay still rejects the linked
field layout: the publisher fields and the release fields are shifted.
The same-size body gains no exact credit. The factory CRT fixture covers
all sixteen flag combinations, binding failure, returned IDs and live
lock-flag reload. Eight affected units cold-replay exact: the two binders,
the title slot helper, the four publishers and the inherited creator.
This replay does not qualify any other caller of the factory.

Earlier menu/sound owners were cold replayed after the shared factory declaration
was introduced; state 82, pop 48 and sprite binding 392 remain separately accepted.
The lifetime update changes the VM header and its real creation/compiler graph;
only its 20 affected units were replayed. Current complete reports and receipts
are under `.analysis/scene-vm-lifecycle/`; the initial creation receipts remain
under `.analysis/scene-vm-factory/` with superseded artifacts in private history.

`scripts/test-scene-animation-factory.py` builds real VC9 i386 sources with the
CRT, real Win32 critical sections and an explicit interpreter fixture. It checks
constructor/reset bytes, offset NaN/signed-zero preservation, pool wrapping and
heap fallback, all four list routes, successor repair, ID wrap, binding failures,
renderer replacement, coordinates, all 16 flag combinations and lock-flag reload.
`scripts/test-menu-joystick-display.py` now links actual creation, allocation,
reset, binding and publication instead of a factory fixture. Only script
execution and raw button acquisition remain fixtures in that integrated graph.
The interpreter fixture attaches synthetic children; no original animation
resources execute. These examples establish source behavior, not dual-runtime
original-game equivalence or portability.

### Dispatcher publication controls

A fresh cold dispatcher graph gives 93/118 bytes for each front publisher
and 124/123 for each back publisher. In that graph the front VM arrives in
EDI, the back VM is stacked, and all four have the hidden ID output in EAX.
These measurements are from the enclosing graph, not primary-owner exact
proofs.

A diagnostic based on TH11's typed `AnimationVmId` counter recovers the
native add/compare/add wrap, the two final reloads and the hidden-result
store. Front publishers become 100/118 while still folding the successor
branch and receiving EDI. The dispatcher remains 17,612/17,740 with the
same opcode-263 call discrepancy. Initializing the new node through an
aggregate copy retains both the front successor-repair branch and the
native owner/next/previous order, but clears with registers and stacks the
VM. With the typed counter the front publishers become 122/118, and the
dispatcher regresses to 17,592/17,740. Clearing just the two links with a
fixed-size `memset` preserves the successor branch and saves two publisher
bytes (120/118), but the VM remains stacked and the dispatcher still has the
same deficit. No variant is maintained. The node expression and the actual
caller context both matter; closing only the ID wrap is insufficient to
recover either the publisher or the caller tail. The TH10 expression
`vm->updateNode.InsertAfter(head)` likewise retains the branch in the TH12
control, this time with both immediate zero stores. That body is 126/118:
the eight-byte excess comes from the stacked VM save/load/return sequence.
Making primary front a real VM member with the same hidden ID type leaves
that convention unchanged. Neither call context restores the second 263
publication on its own. A registry-member control in the later two-publisher
graph specializes the registry receiver to the live renderer global, but
still stacks the VM. The dispatcher retains both publishers in that control
while its interval deviation worsens; the receiver change is not maintained.

Retaining the actual related/inherited creation callers and the three
hint-publication sites in the current dispatcher graph leaves front at
93/118 and back at 124/123.
The general factory also writes an initial zero into the hidden output in
the positioned-binder graph; native only writes the published ID. Direct
conditional initialization removes that store, but gives 355/369 bytes
with an extra four-byte reservation. Reordering the ordinary/positioned
bind choice leaves that result; the native-shaped three-test selection is
357/369. None of these result-storage controls is selected.

### Match all four publishers in the actual title graph

Write the node's owner, next, and previous fields in native order. The
shared increment and zero check retain the native add, memory comparison
and wrap add, followed by independent loads for the VM ID and returned ID.
In the front path, sample the successor even after clearing the new node:
that live read preserves the original repair branch and the second lookup
after changing the old head's link. Keep the actual `UpdateTitleState1`
creation path with its real allocation, reset, binding and related VM
providers; no extra receiver or artificial call site is introduced.

Both append publishers cold-replay **123 bytes** each, and both front
publishers **118 bytes** each, with one renderer field and zero differences
per owner. All four receive the VM in EBX and hidden output in EAX, returning
with plain `RET`. The factory fixture checks ID wrap and clearing stale
links on both lists, including the subsequent front insertion. All
exact source-dependent units and the separate stage-mesh canary passed
the targeted cold replay. These are canonical title-context matches, not
a claim that the four private ABIs agree in the enclosing actor dispatcher.

### Keep the binder ABI and factory ID storage distinct

Adding the actual normal-COFF `CaptureRuntimeSurfaces` caller to the
publisher graph restores the ordinary bind's native ECX file, stack VM
and script, and `RET 8`. It has 221/223 bytes with two reads of the script
entry; using one post-reset capture gives 212/223 while keeping that ABI.
Neither has the native eight-byte aligned frame and unconditional ESI
save. Spelling the zero fraction as a local `double` still does not align
the frame. The positioned bind and all four publishers remain independent
matching requirements.

The factory is 363/369 bytes in the canonical publisher graph. With the
actual surface caller and a single capture it is 365/369; constructing
its result directly from the selected publication removes the premature
zero store but shortens it to 353/369. Reversing the binder branch source
order leaves that result unchanged. Both controls retain all four exact
publisher bodies in diagnostic links, but the factory still receives
position in EAX and layer in ECX, opposite to the native calling register
assignment. None of the binder or factory controls is selected.

Private read-only reviews, CFG audit, comparisons and test logs live under
`.analysis/scene-vm-factory/`; canonical outputs remain under `build/match/` and
`build/match-linked/`. No game files, toolchains or analyzer databases are
published, and commits stay local under the operator's no-push instruction.
