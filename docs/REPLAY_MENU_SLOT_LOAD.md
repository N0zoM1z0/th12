# Exact replay menu slot factory

LoadReplayMenuSlot43B6F0/198 is complete cold exact. All10 linked fields and
all198 bytes agree, including the source-bound EH handler49760B, security cookie,
operator new, both cursor lifetime functions, vector constructor helper, memset,
reader43C350, replay destructor43B450 and operator delete. The five-TU producer
uses actual replay/input lifetime sources and independent filename/lifetime
probes. There are no forced registers, fabricated return paths or padding.
The private diagnostic address-anchor image is never executed.

## Construction, return and exception protocol

Ordinary `new ReplaySessionView` constructs eight24h cursor members and then
zeros the complete2E0h allocation. Thus even the cursor link self-pointers are
zero by the time the reader sees the owner. Word10 is set to2 before calling
ReadReplayMenuSlot with the original filename pointer. It is not a published
singleton factory: it does not assign g_ReplaySession or recapture that global.

Zero reader result returns the same owner with all reader writes retained.
Every nonzero result, including negative words, destroys and deallocates the
owner, then returns null. Cleanup uses the actual destructor and preserves its
channel, metadata, payload, chain-order and singleton-clearing semantics.
The caller receives a stack filename/RET4 boundary; the reader receives stack
owner and filename/RET8. [ReadReplayMenuSlot43C350](REPLAY_MENU_SLOT_READ.md) now
has complete source, retaining441/all18/full6 nonexact in its selected context.

The constructor's allocation cleanup state ends before mode2 and the reader
call. A reader exception propagates without destroying the newly allocated
owner. Do not introduce a smart pointer or catch/delete guard. Bounded examples
observe that retained allocation, then explicitly delete it in test cleanup.
Allocation exceptions precede the reader call. A hypothetical allocator returning
null instead of throwing reaches the native mode write at null+10; no invented
null-success/failure branch is added to the source.

## Boundary and origin

The independent native review retains60 instructions/all198 bytes, both RET4
exits, fourteen preceding and ten following INT3 bytes. Real callers include the
first menu handler433451/4335D8, later handlers433F78/434466/434CBB/4351A8,
title update43F7D0 and other owners4465AE/446617/448A78/448E5C.
Whole-file exterior/interior absolute scans find none. Eleven raw relative
coincidences413EF3,414A72,42B6C1,43ADD9,43ADE2,43ADE8,43ADFD,43AE03,
43AE09,43B51F and43B651 overlap unrelated MOV/CMP/FILD/FSTP/FIMUL/LEA
operands rather than control displacements. Existing reviewed boundary and
indeterminate-origin classifications remain separate from exact codegen.
No original symbol or archive establishes nominal class, authorship or TU order.

## Selected verification

```bash
scripts/repo-python scripts/build-match-unit.py --unit load-replay-menu-slot
scripts/repo-python scripts/compare-linked-function.py --unit load-replay-menu-slot
scripts/repo-python scripts/test-replay-menu-slot-load.py
```

All8 four-TU VC9 i386 real-CRT examples pass, with actual factory, cursor/input
lifetime and replay destructor sources. Only the file reader and chain removal
have explicit observation fixtures; owned allocation tracking uses malloc/free
and checks each deallocation once. Full2E0h initialization, pointer identity,
reader writes, zero/positive/negative/high-bit results, owned input chunks,
metadata/payload, chain release order, singleton publication by the reader,
reader exceptions and allocation exceptions are covered. This does not prove
file parsing, original-game runtime equivalence, product closure or portability.
Historical menu/deletion/lifetime cohorts were not replayed: no existing source
or header changed. Their canonical recipes remain separate. The reader now has
source above; its register frontier remains open. The [save writer now has
source](REPLAY_MENU_SLOT_SAVE.md) with its own complete nonexact comparison.
