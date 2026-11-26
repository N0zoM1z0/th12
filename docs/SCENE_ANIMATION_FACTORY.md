# Scene animation allocation, binding and publication

Ten TH12 owners now have independently reviewed source. TH11's
`AnimationVmFactory.cpp` supplied the publication and lock structure; TH10's
`AnmManager.cpp` supplied the two-slot pool pattern. Neither game's VM layout,
flags, reset policy or factory signature was copied as a TH12 contract.

| Entry | Maintained owner | Native bytes | Candidate bytes | Result |
| --- | --- | ---: | ---: | --- |
| 004027E0 | ConstructSceneAnimationVm | 107 | 107 | exact |
| 00402520 | ResetSceneAnimationVm | 315 | 315 | exact |
| 00461250 | PublishSceneVmPrimaryBack | 123 | 116 | frontier |
| 004612D0 | PublishSceneVmPrimaryFront | 118 | 93 | frontier |
| 00461350 | PublishSceneVmSecondaryBack | 123 | 116 | frontier |
| 004613D0 | PublishSceneVmSecondaryFront | 118 | 93 | frontier |
| 004621C0 | AllocateSceneAnimationVm | 200 | 200 | frontier |
| 00454D10 | BindSceneAnimationScript | 223 | 205 | frontier |
| 00454DF0 | BindSceneAnimationScriptAtPosition | 228 | 233 | frontier |
| 004615A0 | CreateSceneAnimationVmId | 369 | 188 | frontier |

Each complete contiguous body was decoded and independently traversed: all
instructions are reachable, every branch stays in its owner, and there are no
external interior entries or inline tables. Following CC padding is excluded.
Original authorship, names, nominal class definitions and production TU layout
remain unknown. The declaration-only interpreter at 00455630 is outside this
batch; its initial 12544-byte inventory extent remains provisional.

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

MainRuntime flag 8000 controls critical section 9 and depth byte 9. The flag is
read again after binding/execution/publication before unlock. A callback can
clear it and cause the native unlock to be skipped; no cached lock flag or
exception guard was added.

## Compiler and runtime evidence

The normal-COFF constructor and the nine linked owners have complete explicit
native field manifests, including an independent audit of every decoded
absolute operand as well as control destinations. The linked-image relocation
decoder alone does not enumerate the fixed native image's absolute operands.
Linked recipes use the actual menu joystick caller,
all five new implementation TUs and the maintained menu/display/sound graph.
No synthetic receiver or caller was added to force register selection. The
menu's constant arguments may specialize the factory; diagnostic linked images
are not runnable games.

Construction passes the complete 107-byte normal-COFF comparison with its one
memset relocation. Reset passes the complete 315-byte linked primary-owner
comparison with its one memset field. Its raw saved-offset-before-layer order,
separate scale assignments and per-node Reset operations retain native register
and store scheduling without artificial ABI inputs. The other eight owners
remain nonexact, with complete current manifests and cold comparisons.

Pool allocation is 200/200 with exactly one byte difference at +68: its linked
constructor receives this in ESI, whereas native uses ECX. The retained
constructor's independent normal-COFF recipe uses ECX and is exact. Keep this
real callee-ABI rejection. Native constructor-address uses at 004029BE/004029DB
and 0045DFCD/0045DFFE are concrete real producer leads; review those owners before
adding them. Do not add an unused callback merely to pin the convention.
The menu's constant layer, null position and zero flags specialize creation to
188/369 bytes. Other producer/caller and TU boundaries remain open.

All 13 affected historical menu/sound owners were cold replayed in their existing
contexts after the shared factory declaration changed. State 82, pop 48 and sprite
binding 392 remain exact; their other measured frontiers are unchanged. The final
VM implementation/header refinement rebuilt only the ten new units in their
six actual compiler contexts. All 23 current comparisons have verified receipts.
The superseded first producer set is retained under
`build/history/scene-vm-factory-initial/`.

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

Private read-only reviews, CFG audit, comparisons and test logs live under
`.analysis/scene-vm-factory/`; canonical outputs remain under `build/match/` and
`build/match-linked/`. No game files, toolchains or analyzer databases are
published, and commits stay local under the operator's no-push instruction.
