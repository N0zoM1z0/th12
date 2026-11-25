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

The original interpreter entry is 00455630. Its observed boundary uses a real
stack VM argument and RET4; its result is unused by these callers. Its provisional
12544-byte inventory is not reconstructed or accepted here. The source supplies
only a declaration, and the runtime examples use an explicit service fixture.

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

Private reviews, complete field manifests, diagnostic assembly and cold reports
are under `.analysis/animation-events/`. Diagnostic address-anchor images are
never executed. No Oracle implementation changed.

## Source examples

```bash
scripts/repo-python scripts/test-animation-events.py
```

The maintained event and lookup sources link with VC9 i386 and the real CRT.
Real fastcall callback fixtures check signed negative events and observation of
the previous event value. They mutate parent marker/head, current node payload
and next to distinguish cached event recipients from live traversal/execution
recipients. The explicit ExecuteAnimationVm fixture checks the event store has
already happened, records actual pointer identity and can suppress propagation
by changing the root marker. Cases also cover null callbacks, misses and no
recursive grandchild notifications.

These fixtures supply no game interpreter or original callback bodies. Complete
gameplay, original/reconstructed runtime equivalence, malformed relationship
handling and portability remain open.
