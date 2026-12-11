# Animation document lifecycle

The renderer-owned acquisition member now passes its complete cold primary
124-byte/eight-field comparison. Its real gameplay caller89/all10, script
extension238/all5 and title initializer275/all15 are also complete exact.
The receiver reads its own slots and is forwarded to BeginLoad; the global
inline entry delegates to that actual member. See
[receiver ownership and evidence](ANIMATION_ACQUISITION_OWNER.md).
BeginLoad remains450/454/all20/full281 and receives no exact credit.

Historical free-function and earlier loop results below describe separate
checkpoints. The independent renderer input remains necessary: bounded source
examples exercise cached and miss acquisition on a second renderer while
preserving the global renderer and its slots.

This extends the reviewed [chunk and texture family](ANIMATION_RESOURCES.md)
with TH12's document allocation, cache acquisition, teardown, slot scan and VM
invalidation. TH11 supplies natural C++ control flow; TH12's complete native
owners independently establish the physical fields and changed invalidation bit.
The compile-only producers are not a runnable resource manager.

| Entry | Complete extent | Owner | Status |
| --- | ---: | --- | --- |
| `0045FC90` | 454 | BeginLoadAnimationDocument | Frontier |
| `0045FE60` | 124 | AcquireAnimationDocument | Exact |
| `004603D0` | 135 | UpdateAnimationDocumentSlots | Exact |
| `004604A0` | 51 | FreeAnimationDocumentSlot | Exact |
| `004604E0` | 243 | DestroyAnimationDocument | Exact |
| `00461BE0` | 78 | MarkMenuFileAnimations | Exact |

## TH12 layout and behavior

The native allocation and zero-fill both request **138h bytes**, rather than
TH11's 134h. Fields through the sprite/script/texture arrays (+118/+11C/+120),
busy (+124), pending destruction (+128) and accumulated texture bytes (+12C)
retain their prior offsets. +130 remains opaque. Cleanup frees and clears an
additional owned pointer at **+134**, before freeing the chunk data at +108.
The renderer's 32 document slots begin at **+4B50C0**, replacing TH11's +4350C0.
These are measured physical views, not recovered original C++ class names.

Loading checks the signed upper slot bound, formats the requested path, reads
the resource and allocates/zeros the document before checking the resource
result. It stores the document in the requested renderer slot even if the
resource load failed. The native code does not add a negative-index guard,
allocation-failure recovery or cleanup on every later failure. Successful
loading counts the chunk chain, allocates 20-byte texture and 72-byte sprite
records plus script pointers, then loads each chunk source. It preserves native
allocation order, filename copy and early returns.

Acquisition returns an existing slot after its cached trace. Otherwise it loads
a document, sets busy to one, and sleeps in 1 ms increments while runtime flags
+590 lack bits 180h and the ordinary busy field remains nonzero. The final trace
precedes returning the document. This reconstruction does not replace that
native polling protocol with synchronization or a new error policy.

Teardown first returns if chunk data is absent. Otherwise it marks dependent
VMs, releases every non-null COM texture, frees its owned source bytes, and frees
texture, sprite, script, additional-storage and chunk-data allocations in order.
Each released pointer is cleared. It does not free the document allocation;
slot deletion separately invokes scalar delete and clears the slot.

VM invalidation traverses renderer lists at **+8856B8/+8856C0**, whose node fields
are VM pointer +0 and next +4. It compares each VM's document pointer at **+3F8**,
then ORs **10000000h** into VM flags **+47C** on a match. The inspected TH11 body
uses a different bit (04000000h); transplanting that literal would be wrong.
The operation marks both lists without unlinking or destroying nodes. The
maintained `MarkMenuFileAnimations` label is broader than its historical name:
actual native callers include resource teardown and several scene owners.

Slot free rejects unsigned indices >=32, destroys a populated document, reloads
the slot for scalar delete and clears it. Slot update scans all 32 cells, handles
pending destruction before busy loading, and returns after the first busy
advance. Its native pending-destruction path clears the slot and then writes
pendingDestroy through an unchecked slot reload. That problematic behavior is
retained for reconstruction; this compile-only graph is not executed as a game.

## Boundaries, provenance and comparison

Complete read-only Ghidra reviews, independently decoded CFGs and original
caller/callee graphs cover all six owners. No external interior entries were
found. Loading includes three internal alignment bytes; acquisition and teardown
each include six. Those bytes remain within complete comparison extents.
Origin attribution remains indeterminate even for matching owners.

Former load/destructor/slot support bodies are now maintained under `src/`.
The shared document view contains the measured TH12 allocation extent, extra
pointer and slot displacement. The existing resource recipes reference these
same maintained owners instead of duplicate borrowed probe implementations.
Private evidence is under `.analysis/animation-lifecycle/`; canonical image
families are `build/match-linked/AnimationDocument*`. Whole-game integration,
resource-failure runtime testing and renderer/VM allocation closure remain open.

## Compiler results

Destruction (243 bytes), slot free (51), slot update (135) and invalidation (78)
pass cold canonical whole-owner comparison with zero differences. Complete
primary-TU public PDB ownership, PE/MAP/PDB identity, current source/tool/producer
receipts and every decoded linked field are checked. The recipes retain the
actual scalar-delete symbol, free calls, renderer global and reviewed callees.
No padding, slices, forced registers or target byte payloads are used.

Loading remains a 450-byte producer for a 454-byte native owner. Its current
sole acquisition caller lets LTCG specialize the renderer to the singleton,
whereas the native loader still receives it on the stack. Cache acquisition is
128 bytes versus 124, with a different private index register and loop layout.
The actual trace callee at 004622E0 is RET-only; an ordinary empty variadic C++
support body makes its register effects visible and reduces the earlier
140-byte acquisition candidate. That tiny support body receives no separate
source/exact credit. Both larger owners retain full native manifests and explicit
frontier status; a size rejection is not a successful native byte comparison.

All eight previously accepted chunk, sprite and texture owners passed explicit
cold replay after the shared layout correction and producer-source migration.
The replay checks their complete canonical extents, not only the new lifecycle
functions. No Oracle implementation changed. Lightweight CI and diff checks pass.

The 36-byte ID-based sprite-binding owner at 461EA0 now matches strictly
in its existing fresh selected linked context: three linked fields, zero
differences. Accessing the ID cell as its AnimationVmId value retains the
native ECX temporary and actual file-owned sprite binding.
