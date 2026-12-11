# Actor distortion query and animation-ID services

R04 C's first lower package supplies four complete maintained owners. The
existing extents have independent native instruction/CFG/return/neighbor review
and no external interior references. Attribution remains indeterminate: field
behavior, vtable consumers and native call edges do not establish authorship or
original nominal classes/TU partition.

| Native entry | Bytes | Maintained operation |
| --- | ---: | --- |
| 00412780 | 25 | SecondaryActorDistortionStatus |
| 00461E30 | 63 | PositionSecondaryAnimationById |
| 00461F40 | 36 | RebindSecondaryAnimation |
| 00454FA0 | 285 | SceneAnimationFileView::RebindScript |

## Distortion status and pointer-valued IDs

The status query reuses the existing global at 004B43CC. It reads a complete
32-bit word at owner +7C and returns one only when both bits zero and five are
set. Other bits do not affect the predicate. A narrow word projection records
this actual read width while the existing Stage byte projection and complete
C0h storage remain unchanged. No new global or null guard is introduced.

The position service receives an ID pointer, not the earlier by-value ID wrapper.
It reads that word once and calls actual lookup with the current renderer. A
miss preserves the ID and does not read the position. Success writes VM +430:
X adds double 32 and then double 192 before its final float store; Y adds double
16; Z copies the input float. Existing lookup's first-list precedence and second
list search remain intact. Input may point at the destination offset itself;
no temporary alias-safe replacement changes the observed store/read sequence.

The rebind wrapper also reads an ID pointer without clearing misses. Success
passes the found VM, its +3F8 file and the supplied script to the actual lower
rebind owner. It allocates no VM and does not substitute ordinary BindScript.

## Rebinding preserves existing VM state

RebindScript captures the selected script body before checking busy. A null body
or busy file leaves every VM byte untouched, with no execution/count increment.
There is no script-range check or file/VM null recovery absent from the native
owner. The successful path:

1. Stores truncated script ID and the file, then undoes X mirroring if flag400h
   is set, using the native double -1 multiplier and flag update.
2. Assigns seven to only the low flag word, preserves the upper word, sets color
   to FFFFFFFFh and clears the main timer's frame values.
3. Clears only tween durations zero through seven. Tweens eight/nine, positions,
   IDs, callbacks, auxiliary storage and other state survive this reset.
4. Clears flagC00h, stores the file's low-word index/file and captured script
   start/current pointers, sets timer previous to -1 and clears flag bit zero.
5. Calls actual ExecuteAnimationVm and increments the renderer's +A0 counter,
   reloading the global renderer after execution.

The timer's initialization flag determines whether its scale pointer is set to
the global. An already initialized timer retains its supplied scale pointer.
The interpreter result is ignored; ordinary termination or an execution-hook
return still precedes the count increment. The second file store and timer
reset remain explicit source operations, not a new whole-VM initialization.

## Execution and native comparison scope

```bash
scripts/repo-python scripts/test-actor-services.py
scripts/repo-python scripts/build-match-unit.py --unit secondary-actor-distortion-status --unit position-secondary-animation-by-id --unit rebind-secondary-animation --unit rebind-scene-animation-script
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-distortion-status
scripts/repo-python scripts/compare-linked-function.py --unit position-secondary-animation-by-id
scripts/repo-python scripts/compare-linked-function.py --unit rebind-secondary-animation
scripts/repo-python scripts/compare-linked-function.py --unit rebind-scene-animation-script
```

The passing source driver links 48 actual owned translation units, including
the interpreter and every owned provider required by it, real VC9 i386 CRT and
the existing Wine d3dx9_40 SDK forwarder. Its bounded
inputs check flag combinations, ID miss/zero preservation, first/second-list
lookup, aliased positioning, selective reset, mirror undo, retained tween8/9 and
initialized timer scale, complete no-op on busy/missing scripts, and execution
through the actual interpreter. An actual member execution hook changes the
renderer input; the lower owner must increment the replacement renderer's count.
No owned provider is replaced. Original-game runtime/exception-path equivalence,
malformed-input safety, whole-product closure and portability remain open.

The initial native context specializes lookup's renderer to the global because
only ID wrappers call it. Status is complete exact25; position and rebind wrapper
are complete57/63 and30/36, missing their native renderer-load fields. The lower
owner is complete285/285, four fields, but register/save and field positions
differ. Those frontiers receive no credit. The retained follow-up exposes the
actual lookup's independent renderer input, restoring its generic contract;
production bodies and declarations stay unchanged. All four complete cold
follow-up results are now classified:

| Owner | Native/candidate bytes | Native/candidate fields | Complete strict result |
| --- | ---: | ---: | --- |
| Status | 25/25 | 1/1 | Exact |
| ID-pointer position | 63/63 | 5/5 | Exact |
| ID-pointer rebind | 36/36 | 3/3 | Two differing bytes, +1/+8 |
| Lower rebind | 285/285 | 4/4 | Field-position rejection |

Status and position enter the canonical exact ledger after complete boundary/
origin review. Wrapper replays every field but loads/pushes its ID through EAX
instead of native ECX. Lower fields are 70/238/267/272 instead of 71/237/266/271;
its script/body cache uses ESI/EDI instead of native EDI/ESI, and the file-index
temporary's EBP save/restore is moved into the body. Its C00h flag clear also
moves before the tween clears. Equal size does not relax field positions. Genuine
actor-state caller/TU context is the next evidence; no fake register or padding
operation is introduced. These two complete frontiers stay open.

The four complete comparisons and actual-provider execution examples pass this
lower package's bounded dependency gate. The actor state updater still requires
the remaining six unmapped direct services before full actor execution. This
does not close R04 C, native product or original/reconstructed runtime behavior.

All exact decisions require complete primary PE/MAP/PDB ownership, current cold
source/tool receipts, every native linked field and fixed callee binding. Native
diagnostic anchor images are never executed. No comparator guard changes.

The 36-byte script-rebind ID wrapper at 461F40 now matches exactly in a
fresh selected linked context with the actual file rebind and lookup
providers. The AnimationVmId value view eliminates the two prior operand
differences. Independent file, VM and renderer inputs retain the relevant
real interfaces. The larger actor dispatcher contexts are not replayed.
