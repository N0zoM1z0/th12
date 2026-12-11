# Animation event callbacks and live relationship traversal

TH11's event propagation pattern remains useful, but TH12 adds an optional VM
callback before each event write. Two complete native owners now have reviewed
source; original nominal callback declarations, authorship and production TU
partition remain open.

| TH12 entry | Complete native bytes | Operation | Canonical status |
| --- | ---: | --- | --- |
| `00461970` | 102 | SignalSecondaryAnimationEvent | Exact |
| `004619E0` | 129 | SignalAndExecuteAnimationEvent | Frontier: 113-byte candidate |

Both existing inventory owners have complete CFG/reference/neighbor review and
no external interior entry. The second includes its six-byte dead alignment
bridge before the related loop. No new inventory entry or boundary relaxation
was needed. Boundary/source/origin ledgers remain distinct from exact codegen.

## Observed callback contract

The independent event-prefix view binds ID +0, related +14, marker +18, signed
16-bit event +3C4 and callback +494. It does not establish the VM allocation size.
It also leaves the existing binding/drawing views and their source receipts
unchanged.

Each nonnull callback receives the actual VM in ECX and the sign-extended signed
event in EDX. No stack input or cleanup is present at these indirect calls. The
source uses an ordinary two-input fastcall function-pointer declaration for
that observed callback ABI, not a fabricated convention for a direct helper.
Returned bits are ignored; the original nominal return declaration is unknown.
No original callback implementation is supplied.

Notification looks up the ID using the real source lookup. A miss returns.
On a hit it loads and conditionally invokes that VM's callback, then stores the
event word. The callback therefore sees the old event. Only after the callback
and store does it inspect marker +18. A null marker visits direct related
payloads in list order, applying the same callback-before-store operation.
A nonnull marker suppresses the related walk, not the root callback/write.
Related relationships are not traversed recursively.

These are live reads. A parent callback can replace related or change marker
before the helper reads them. Each child payload is cached across its callback
for the event write, but node.next is read afterward. Saving next before the
callback would introduce different behavior from native.

## Notification followed by execution

The second owner performs callback, event store, then ExecuteAnimationVm on the
root, before inspecting marker/related. The interpreter can therefore change
whether or where propagation continues.

Each related iteration similarly caches its child for callback and event store,
then **reloads node.vm** for ExecuteAnimationVm. If a callback replaces that
payload, the old child receives the event while the replacement is passed to
the interpreter. Node.next is read after execution as well. Source retains these
distinct identities and ordering instead of sharing a cached payload or saved
next pointer across all operations.

The interpreter entry is `00455630`, with a real stack VM argument and RET4;
its result is unused here. [R02 B](ANIMATION_VM_EXECUTION.md) supplies its complete
12,992-byte native owner hypothesis and complete source candidate. R02 C now
uses that source in this topic's runtime examples; it no longer defines an
interpreter service fixture.

## Compiler evidence and the retained frontier

The complete notification owner passes cold pinned VC9 /GL PE/MAP/PDB primary-
source ownership, current source/header/tool/producer receipts and exhaustive
replay of the renderer and lookup fields with zero differences over all 102
bytes. The actual support lookup in this event context also has the full 79-byte
native body with zero byte differences as a separate diagnostic; that grants no
additional canonical count or support-object ownership waiver.

The execution variant has 113 candidate bytes against all 129 required native
bytes. Native has an EBP frame, eight-byte stack alignment, unconditional EDI
preservation and loop alignment; the current small declaration-only interpreter
context retains an omitted frame and conditional EDI save. The strict full-
extent guard rejects it. The real interpreter's caller/profile/alignment context
remains open. No unused double, padding, fake argument or compiler-byte patch is
introduced to force that shape.

[R02 C's actual execution contexts](ANIMATION_CONSUMERS.md) now cold-build
notification at 106/102 and notify/execute at 130/129, with all 2/4 candidate
fields decoded. Both strict full-size comparisons reject them. Real execution
restores the latter's EBP/aligned frame and unconditional EDI preservation, but
the event is a stack argument with RET8 instead of native BX with RET4. The
independent exact 102-byte producer and 113-byte frontier remain unchanged.
Private historical reports are disposable; maintained recipes and findings
supply reproducible cold comparisons. No Oracle implementation changed.

## Source examples

```bash
scripts/repo-python scripts/test-animation-events.py
```

The driver links the actual interpreter and owned lower providers with VC9 i386
and the real CRT. Callback inputs check signed negative events and observe the
previous event value. They mutate parent marker/head, current node payload and
next to distinguish captured notification recipients from live traversal and
execution recipients. Actual instruction processing consumes and clears the
executed VM's event, writes a reference-based assignment and reaches a real
member observer after wait/frame work. That observer can suppress propagation
by changing the root marker. Cases also cover null callbacks, misses and no
recursive grandchild notification.

No owned provider is replaced. Six unexercised SDK math service fixtures fail if
called. Original callback implementations, complete gameplay,
original/reconstructed runtime equivalence, malformed relationship handling and
portability remain open.

## December 11: fixed event wrappers

The distinct 45-byte owners 0040D5D0 and 004219E0 notify event2 and event3
respectively. Both are called by the unsourced 5072-byte 00425C20 state
owner (00426340/63 and 00426347). The direct callback receives the old
event word, then the fixed event is stored; the no-callback path stores
the same value and returns separately. These are notify-only operations,
not recursive broadcast or interpreter calls. The ordinary branch-local
stores and bounded live-VM caller retain the native ESI receiver and
complete two-return sequence. Both physical owners pass strict selected
cold comparison at45 bytes with no linked fields and zero differences.

The focused `scripts/test-fixed-events-random.py` real-CRT fixture
exercises both fixed wrappers with and without a callback. The callback
sees the old event, mutates it and removes itself; the wrapper then
stores its fixed event. The related node and child are unchanged.
All examples pass. This is source-semantic evidence only.

## ID-slot offset event (00421820)

This independent 16-byte entry reads the existing AnimationVmId slot,
adds seven to the supplied selector and narrows the event to a short
before calling SignalSecondaryAnimationEvent. It is not the already
exact direct-VM offset-event entry00421A10. A typed aggregate copy and
ordinary event-first signature recover ECX selector, EAX ID slot and
the native EBX event/stack ID edge to the real notify provider. The
complete selected cold replay is exact with its one REL32 field. No
original incoming reference or nominal declaration is asserted. The
existing direct-VM module and its recipe remain unchanged.

## Actual interpreter context

The 129-byte SignalAndExecuteAnimationEvent owner at 4619E0 now
matches strictly in a fresh selected primary context with the real
LTCG ExecuteAnimationVm body and actual lookup. Its previous 113-byte
candidate lacked the aligned EBP frame and unconditional EDI save.
The maintained event source is unchanged. The complete comparison
binds the global renderer, lookup and both interpreter calls, with
zero differences across all 129 bytes. In the same producer context,
SignalSecondaryAnimationEvent at 461970/102 retains its exact result.
The transitive interpreter graph is still open; this acceptance does
not grant the interpreter itself exact credit or runtime closure.
