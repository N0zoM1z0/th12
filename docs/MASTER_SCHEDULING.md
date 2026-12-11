# Secondary master scheduling and physical accessors

TH11 provides useful scheduler, callback and accessor source, but the TH12
original was independently reviewed for boundaries, flags, physical layout and
call bindings. Source names describe recovered roles, not established original
classes or authorship.

| TH12 entry | Full bytes | Operation | Canonical status |
| --- | ---: | --- | --- |
| `004124B0` | 11 | StoreSecondaryHostSlot040 | Frontier, 10-byte candidate |
| `004124C0` | 9 | ReadSecondaryHost068 | Exact |
| `004124D0` | 10 | StoreSecondaryHostSlot01C | Exact |
| `00413190` | 102 | UpdateSecondaryMasterActors | Exact |
| `00413210` | 7 | SecondaryMasterUpdateCallback | Exact |
| `00413220` | 6 | SecondaryMasterDrawCallback | Exact |

Five small entries were missing from the initial inventory. Read-only explicit
span reviews decoded every byte, checked adjacent padding and found no external
interior references. The scheduler's existing complete 102-byte boundary and
CFG also passed review. All six have separate source-presence and indeterminate
origin records; no original-authorship claim follows from similarity.

## Scheduler and callback contracts

The master tick begins at first-node +68. Each node supplies actor +0 and next
+4; next is retained before a callback or virtual deletion can change/free the
current node. An actor's observed state begins at +1040, and its flags are at
+26F8, state-relative +16B8. These partial views do not establish an actor's
allocation, remaining members or implementation.

TH12 tests **01000000h**, rather than TH11's 00200000h. When set, the scheduler
skips state update and conditionally deletes the current actor. Otherwise it
calls the stdcall state updater at `00413840` with the state pointer. A zero
result reloads actor from the node and clears only **00020000h**, rather than
TH11's 00004000h. A nonzero result reloads and tests actor before deletion.
The first flag test and successful-update flag clear have no added null guard.
The genuine virtual deleting destructor uses slot +14h and flag one.

After the list, including an empty list, the scheduler advances master.time at
+50 using the existing StageTween source and returns one. The real timer source
exposes its private ESI call convention naturally in the linked producer. The
timer's own standalone comparison remains a frontier; this scheduler acceptance
does not grant that callee exact credit or close the full product.

The update callback receives context in ECX, forwards it on the stack to the
scheduler, and returns its result. The draw callback ignores context and returns
one. Actual host initialization publishes addresses `00413210` and `00413220`
at native `00412CF6` and `00412D4B`, distinguishing the draw callback from the
separate six-byte constant-return body at `00413200`.

## Flag view and exact evidence

A whole-word mask expression produced a 105-byte scheduler contribution.
Modeling the observed bit 24 as a C++ bitfield within the flag-word union
produces native `test byte ptr [actor+26FBh],1`, retaining the full-word clear
and all other control flow. This is a useful source representation for the
VC9 Windows i386 owner, not proof of the original declaration or portability.
No instruction bytes, padding, artificial arguments or forced registers occur
in source.

The canonical 102-byte owner requires cold pinned VC9 /GL PE/MAP/PDB primary-TU
ownership, current source/header/tool/producer receipts and exhaustive replay
of both actual call fields at +37/+89. The four small exact owners use complete
normal-COFF replay with every relocation. Diagnostic address-anchor images are
never executed. Current private evidence is under `.analysis/master-scheduling/`.

## Accessors and the remaining register frontier

The getter returns master.first at +68. The +1C store receives an actor in ECX
and signed index in EDX under ordinary fastcall. It stores at master+1C+4*index
without a bounds check. This does not establish an array capacity or ownership.

The +40 store similarly writes an indexed file pointer, but native receives
payload in EAX, index in EDX and uses ECX for the singleton. The ordinary public
fastcall source produces ten bytes, against all eleven required native bytes.
That complete source remains uncredited; no dummy argument or register-forcing
ABI is substituted. The existing +3C low-bit setter is unchanged.

## Bounded source examples

```bash
scripts/repo-python scripts/test-master-scheduling.py
```

The real scheduler, callbacks, accessors, StageTween and StageEasing sources link
with VC9 i386 and the real CRT. Explicit virtual-actor and actor-update service
fixtures exercise deletion changing current-node linkage, saved-next traversal,
an update replacing node.actor before flag clearing, and a nonzero update
clearing node.actor before conditional deletion. Empty-list timer advancement,
callback results and the observed accessor cells are also checked.

The 4773-byte original actor state updater is declaration-only here; the fixture
does not reconstruct it. Full gameplay, original/reconstructed runtime
equivalence, actor lifetime implementations and portability remain open.

December 11 selected natural stdcall/LTCG trial of the file-slot
store with independent file/index and readback inputs retained a
ten-byte owner (singleton EAX, index ECX, file EDX), rather than
the required eleven-byte EAX-file/EDX-index owner. No established
native caller was found in the target's direct/absolute entry
reference scan. The existing public source is unchanged and
there is no exact credit.
