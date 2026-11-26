# EnemyInf unlinking, VM bindings and destruction ownership

Four complete TH12 lifetime owners now have maintained source adapted from
TH11 after independent target review. The actual destructor replaces the
constructor test's former synthetic destructor; unreviewed game-global virtual
services remain explicit aborting test fixtures only.

| TH12 entry | Native bytes | Operation | Canonical status |
| --- | ---: | --- | --- |
| `00402870` | 231 | ReleaseVmBindingBlock | Exact |
| `00412BE0` | 82 | DetachSecondaryActor | Exact |
| `00413570` | 384 | DestroySecondaryActor | Frontier: 414-byte candidate |
| `004123A0` | 31 | Compiler scalar deleting destructor | Frontier: 30-byte candidate |

All four existing extents have complete CFG/reference/neighbor review and no
external interior entry. No function is accepted by shape or matching length
alone. Source presence, reviewed boundaries, attribution and exact counts remain
separate ledgers.

## Distinct state arrays

The destructor walks sixteen VM IDs at actor +1120, state **+E0**. The constructor
clears these to zero as part of its 1774h state clear. A distinct set of sixteen
cells at actor +1220, state **+1E0**, receives FFFFFFFFh at the end of construction;
their original purpose remains unknown. The earlier construction-only name for
that second array was corrected after this independent lifetime evidence.

Both offsets now have compile-time checks. Constructor examples assert zero IDs
and separate sentinels before destruction, then inspect raw storage at the two
native offsets afterward. This check does not depend only on the source field
names. The complete historical 126-byte state owner remains independently exact.

## Embedded node and master bookkeeping

Detach uses the actor's embedded node at +12C0, state +280. It updates master
first/last if they refer to that node, patches adjacent previous/next links,
clears only the detached node's next/previous and decrements count. The payload
is retained. There is no independent node free or new already-detached guard.

The natural source uses direct actor members for head/tail replacements and the
node view for neighbor operations. This exposes the native EDX receiver through
ordinary stdcall source, without an unused ECX argument or a forced convention.
All 82 bytes and the actual master field replay exactly.

Actor destruction first detaches, then tests state flag **00400000h**. When set,
it clears the signed-index cell at master +1C+4*index without a new bounds check.
TH11's 00080000h flag is not copied. The original indexed capacity stays open.

## VM invalidation, references and base cleanup

The actor caches the renderer and visits all sixteen +E0 IDs. Each nonzero ID
searches both renderer lists in order; a found VM receives flag 10000000h at
+47C and, when marker +18 is null, each direct related payload receives that bit.
Every actor ID cell is then cleared, including misses. The +1E0 cells are left
alone. Nodes have the same nonnull-payload contract as native; no recursion or
new lookup allocation is introduced.

The optional references pointer at 004B4514 exposes only a partial view. A tracked
pointer at +8980 matching this actor becomes null and its lock byte +8984 becomes
zero. A different tracked pointer/lock is preserved. Exactly 256 records from
+AAC, stride 78h, are inspected and every matching actor cell is cleared. Other
record bytes survive. This is not a complete player/global allocation claim.

When the attached block at actor +2790 is nonnull, its internal cleanup runs and
then operator delete frees that cached block receiver. The actor clears its
field afterward. Base SptInf destruction then restores the base vptr and frees
the auxiliary VM/node pairs. The embedded main and borrowed program are not
independently freed. The compiler deleting wrapper conditionally owns final
actor deallocation for flag bit zero.

## Binding block cleanup

The block view models its observed cleanup prefix: signed count +0, opaque word
+4, IDs +8 and three owned buffers at +C/+10/+14. A nonvirtual prefix destructor
is the maintained C++ representation of this cleanup; original nominal type and
complete enclosing allocation remain unknown. The parent supplies unsized
receiver deallocation separately.

Cleanup frees and nulls +10 and +14 first. It walks indices below wrapped signed
count-1, reloading the ID array/count at the observed points. Nonzero IDs search
both lists, with a fresh renderer access for the second list, and use TH12's
10000000h direct-related marking protocol. Each visited ID cell becomes zero.
The final array element is not visited. It then frees/nulls IDs and +C, preserving
count and the opaque word. Cleanup itself does not free the receiver.

The complete 231-byte owner and all four free/two renderer fields pass canonical
comparison. This does not turn its 18h prefix view into an allocation-size claim.

## Compiler evidence and retained boundaries

Native detach is called only by actor destruction; that body is called only by
the scalar deleting wrapper. The diagnostic producer retains those actual call
boundaries. It uses the maintained constructors, manager defaults and block
cleanup, not byte-emitting replacements or game-global placeholder bodies.

The native user destructor receives its actor on the stack and returns RET4.
The current C++ producer instead retains thiscall and produces 414 bytes against
all 384 required bytes. Its generated deleting wrapper has 30 against 31 bytes.
Their strict complete-extent guards remain enforced. A bounded pinned-compiler
experiment confirmed that accepting a destructor `__stdcall` spelling does not
establish that ABI: VC9 still emits the thiscall symbol/body. The ineffective
annotation was removed. Real compiler/caller/profile context remains open.

The native GS/EH handler at 00497408 selects FuncInfo 004ABAD8 with one unwind
state. Its action at 00497400 loads the receiver and tail-jumps to SptInf base
destruction at 00411E80. The manifest retains the precise owner-qualified static
handler field and cookie binding; no handler/table bytes gain separate exact
credit. This review is not a claim of complete runtime exception equivalence.

Cold pinned VC9 /GL acceptance requires complete primary-source PE/MAP/PDB
ownership, current source/header/tool/producer receipts and exhaustive linked
fields. Private diagnostic and native EH records are in `.analysis/actor-lifetime/`.
Diagnostic address-anchor images are never executed. No Oracle guard changed.

## Source examples

```bash
scripts/repo-python scripts/test-actor-lifetime.py
scripts/repo-python scripts/test-actor-construction.py
```

The real maintained lifetime/construction sources link with VC9 i386 and the
real CRT. Cases exercise head/middle/tail/singleton unlinking, virtual deletion
through the actual manager base, IDs in both lists including index fifteen,
marker-controlled related invalidation, tracking matches and nonmatches, first
and last reference records, attached-buffer cleanup and skipped final IDs.
Standalone block cleanup retains its storage while clearing owned pointers and
preserving the opaque/count fields. Actual auxiliary VM/node pairs are allocated
and cleaned. Borrowed programs remain alive.

The constructor driver now registers each fixture node before real destruction.
Its raw-offset checks distinguish the VM IDs from +1E0 sentinels. No original
game-global override body is supplied. Whole-game closure, native exception-path
equivalence and portability remain open.
