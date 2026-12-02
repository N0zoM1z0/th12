# Script viewer name and object cleanup

The full790h physical owner now supplies ClearScriptViewerNames40E850/83 and
DestroyScriptViewer40EBA0/462 as complete exact ordinary source. Its existing startup projection remains unchanged.
The recovered layout is chains8/C, worker10, state30, names34/count38, selectors
3C/114/1EC, VM2C8 and flags78C. VM generated storage is owner740. The constructor
now has complete exact source; see [creation proof](SCRIPT_VIEWER_CREATION.md).

## Name-table ownership

ClearScriptNames tests the table pointer before reading the signed count. For
each index below the freshly read count, it reloads the current table and frees
a nonnull name. The subsequent slot clear reloads the table again: it must not
use an address captured before free. Both table and count may change at that
boundary. Null entries are skipped without a slot store.

After the loop, it reloads and conditionally frees the current table, clears
the pointer inside that branch, then clears it again unconditionally within
the outer nonnull branch. Count is preserved, including zero/negative values.
The reachable two-byte loop-alignment instruction and both final clears belong
to the complete83-byte native extent; none is inserted manually into source.
TH10's related ClearScriptNames corroborates this ordinary source pattern.

## Parent destruction and reads

The parent first calls name cleanup, then removes update/draw chains. Each
removal captures the manager before its null test. Runtime flag8000 separately
guards EnterCriticalSection and LeaveCriticalSection, using critical section0
and byte depth0. The second element and manager are freshly read after the
first removal; callbacks can replace them or change the flags.

It then reads and conditionally destroys these published objects in order:

1. Host4B43E4 through41DC50.
2. References4B4514 through436270.
3. Actor files4B43C8 through4096D0.
4. Secondary master4B43DC through412F10.
5. Owner43c44B43C4 through406930.
6. Retained pool4B44F0 through425A00.
7. Popups4B4524 through43DC30.

Each pointer is captured before its destructor and the captured allocation is
passed to operator delete. Later global slots are read after previous children
finish. The retained helper accepts the actual published pointer slot by const
reference, converts its established prefix to the full owner once, then performs
explicit destruction/deallocation. It does not reload that slot for deallocation
or add RAII cleanup around a child destructor. The master uses its established
explicit destruction service. These source idioms also occur in TH10's related
ownership graph; original nominal classes and production partition remain open.

After all children, native code captures the VM storage pointer740 before
clearing viewer4B43D0. Conditional free and unconditional VM pointer clear
follow. Worker10's destructor installs its real base vtable and calls Stop.
The retained source uses actual automatic VM/worker members for this order.
It neither caches the worker handle before VM cleanup nor clears the viewer
global again after a callback repopulates it.

## EH and complete comparison scope

Both boundaries and origins already have independent canonical review. Name
cleanup has29 instructions/83 code bytes, including the reachable two-byte
loop-alignment instruction. Parent has127 instructions/462 code bytes; both
reviews leave no unknown bytes or uncovered internal gaps. Authors remain
indeterminate. The complete manifests contain2 and47 linked fields, including
all absolute MEM globals/imports and the parent EH/vtable immediates. Native
fields are reviewed from operands rather than inferred from a symbol-free
decoder that omits BSS destinations.

The two cleanup units now share one cold primary TU and36-source image with
the three exact creation owners. See [creation scope](SCRIPT_VIEWER_CREATION.md)
for the five selected units and full command. Actual
providers include all seven child destructors, lower settings/host events,
VM, Stage address escapes, worker, chain removal and document marking/cleanup.
Precleanup retains its established normal-COFF boundary. Ordinary/EHs parent
source sees the actual nonthrowing CRT free contract before its inline VM
destructor; selected worker/VM/helper providers retain their/EHsc profiles.
This is a non-runnable diagnostic address-anchor image, not a game executable.

Native handler497779 owns27 bytes and3 fields. FuncInfo4ABDB8 has36 bytes;
its16-byte two-state map4ABDA8 transitions0 to-1 through worker10 cleanup
497760/11, and1 to0 through VM2C8 cleanup49776B/14. Both load the saved owner
from EBP+4, add the real member offset and tail to actual worker464C20/16 or
VM4026E0/34. There is no child-allocation unwind state. Body, handler, metadata,
cleanup thunks, full support contributions and runtime protocols are separate
checks; matching body size alone cannot close the parent.

```bash
scripts/repo-python scripts/build-match-unit.py --unit construct-script-viewer \
  --unit initialize-script-viewer --unit create-script-viewer \
  --unit clear-script-viewer-names --unit destroy-script-viewer
scripts/repo-python scripts/compare-linked-function.py --unit clear-script-viewer-names
scripts/repo-python scripts/compare-linked-function.py --unit destroy-script-viewer
scripts/repo-python scripts/test-script-viewer-lifetime.py
```

The initial ordinary-delete source gives parent468/native462/all47/full247.
Explicit destruction/deallocation with value parameters gives468/all47/full249.
Six typed child slots load through EAX then copy to EDI, whereas the native
captures directly in EDI. A bounded diagnostic with the actual published slots
passed by const reference gives462/all47/full0 and keeps name83/all2/full0.
No register declaration, byte patch, padding, masked comparison or compiler
profile change implements this identity. The final selected cold producer reproduces both complete primary extents with
zero differences, so both now enter the canonical exact ledger.

## Final cold closure

Name cleanup83/all2 and parent462/all47 replay with zero differences in the
fresh primary PE/MAP/PDB contributions. Target/source/tool/producer binding,
complete ownership and decoded fields are checked by the strict linked Oracle.
The full handler27/all3, FuncInfo36, two-state map16 and worker10/VM2C8 thunks
11/14 each agree after exhaustive role binding. The actual support worker
16/all2, VM34/all1 and worker Stop101/all3 also have full zero-difference
contributions. These support observations add no secondary canonical credit.
The later creation checkpoint additionally verifies the actual VM constructor
107/all1 and preserves this entire EH/member closure. Its three exact creation
units are independent acceptance; startup, game linkage and original runtime
remain open.

## Bounded source protocols

The eight-source real-CRT driver uses actual parent construction/name source, VM construction/
destruction, worker construction/Stop, chain removal and retained-record members.
The seven child destruction services are explicit fixtures; they are never used
for canonical native comparison. Actual parent construction and automatic
embedded VM lifetimes execute on valid allocated physical objects.
Win32 waits/critical sections and free/deallocation observation are fixtures.

Four name cases cover a null table, signed negative count, replacement of the
table and count after name free, and count shrinkage. They distinguish a fresh
slot clear from clearing the old table and retain caller-owned displaced data.
The table-free callback can replace the pointer; final clearing must still win.

The complete-parent case checks all seven captured deallocations, replacement
of later globals, manager capture before Enter, draw-chain/manager replacement,
fresh flag checks and depth bookkeeping. The popup fixture replaces the parent
VM buffer; VM free observes the cleared viewer global and changes both the
buffer and worker handle. Subsequent VM clearing and the actual worker's wait/
sleep/close reloads are checked, including ignored CloseHandle failure.

An empty-parent case preserves worker state when the handle is null. A child
destructor exception case checks actual parent member unwind: later children and
normal global clearing are skipped, VM and worker still clean up, and the
throwing child's allocation is not automatically deallocated by this parent.
The explicit caller releases retained raw allocations afterward. These seven
cases are source protocols, not original-game runtime or asynchronous-fault
equivalence. All seven cases pass in the updated eight-source VC9 CRT driver; the complete
native EH/support closure is separately verified above.
