# Secondary master ownership and teardown

Four complete TH12 lifetime owners now have natural source adapted from TH11.
Their boundaries, physical accesses, callbacks and versions were independently
reviewed before compilation. Names describe recovered roles; original nominal
classes, authorship and production translation-unit organization remain unknown.

| TH12 entry | Full extent | Source operation | Canonical status |
| --- | ---: | --- | --- |
| `0040E940` | 201 | PrepareSecondaryMasterDestruction | Frontier |
| `00412F10` | 362 | DestroySecondaryMaster | Frontier |
| `004130E0` | 97 | CreateSecondaryMaster | Exact |
| `00413170` | 29 | DeleteSecondaryMaster | Exact |

## Observed master and creation

The factory allocates **7Ch** bytes, rather than TH11's 78h. The maintained
master now models that observed extent with state flags +0, chain pointers
+8/+C, one indexed cell +1C, flags +3C, actor file +40, timer +50, program +64,
actor-list first/last/count +68/+6C/+70, and unknown words +74/+78. Compile-time
checks bind the complete extent and relevant offsets. The tail word and the
other opaque bytes acquire no invented ownership. Indexed/document capacity
and overlap interpretation remain open despite knowing the allocation size.

The native allocation path is real construction: clear timer flag bit zero,
memset all 7Ch bytes, set state bit one and publish g_SecondaryMaster. An ordinary
inline constructor retains these operations at the actual new expression.
Replacing construction with raw operator-new plus a manual if block produced
an 89-byte candidate with a different pointer/result lifetime; typed construction
reproduces all 97 bytes without extra arguments or forced registers.

The factory invokes InitializeSecondaryHost even for a null allocation result.
A nonzero initialization result conditionally tears down/deallocates the captured
master and returns null. Success returns that captured pointer. No singleton-
already-present check, new allocation guard or fabricated failure result is added.
Initialization's current implementation returns zero, but the full native caller
retains its error path and is compared without removing it.

## Precleanup and dynamic actor destruction

Precleanup scans renderer document slots 8 through 11. For each slot it walks
both VM lists at renderer +8856B8/+8856C0, compares VM file +3F8 with the slot's
pointer, and ORs VM flags +47C with **10000000h** (TH11 used 04000000h). There is
no null-document skip: null slots also mark VMs whose file pointer is null.
VM list next pointers are retained before the flag update.

It then walks master.first, capturing each node's next pointer before deleting
a nonnull actor. Native dispatch uses the actual scalar deleting-destructor
slot +14h, thiscall receiver and flag one. The declaration-only actor interface
extends the five independently reviewed global-access slots with that virtual
destructor. It supplies no original actor constructor or destructor body.

The source issues no separate node deletion or list-head/count reset. An actor's
own destructor may unlink and release embedded node storage, which is why the
captured next pointer matters. The partial node view establishes actor +0 and
next +4 only, not a separate node allocation. After the walk, +74 and +1C become
zero, and each nonnull update/draw chain has pause bit one cleared. Other flag
bits remain intact. The native helper returns with its ordinary stack master
argument and RET4; no register-forcing declaration substitutes a private ABI.

## Complete destruction and singleton release

Destroy first invokes precleanup, then unregisters both chain elements. Under
main-runtime flag 8000h it enters/leaves critical section zero and adjusts the
matching depth byte around each unregister operation, rechecking that flag at
the original sites. Chain removal owns its own unlink/deallocate policy.

All 32 program file cells at offsets C..88 are visited, independently of
fileCount. The program pointer is reloaded for each cell. This loop dereferences
program before the later null check; no null-program policy is inserted.
Each nonnull blob is freed, then the program's base destructor and deallocation
run conditionally, and master.program becomes null. The base program destructor
frees only the subroutine array; this parent supplies the input-blob ownership.
Its inline definition exposes the genuine base cleanup in this actual caller.
The existing base-destructor recipe therefore binds to the destruction TU's
primary contribution, not a support-object copy.

TH12 then **always** releases renderer slots 8..11. TH11's stage-flags-and-nine
guard is absent. Both signed nonnegative and unsigned upper-bound checks remain
inside the loop. Each nonnull document is destroyed, the current slot pointer
is reloaded for operator delete, and the slot is cleared. Renderer state is
reloaded in the loop. Native Win32 address arithmetic and document/VM layout are
kept separate from a portability or full renderer-allocation claim.

Destroy clears the global master at the end but does not free its own receiver.
DeleteSecondaryMaster captures the singleton, invokes Destroy when nonnull and
then deallocates that captured pointer even though Destroy cleared the global.
An already-null singleton is a no-op. The factory's error cleanup similarly owns
the final master deallocation separately.

## Evidence, compiler boundary and examples

All four complete extents have native CFG/reference/neighbor review and no
external interior entries. Source-presence and origin review remain separate
from exact codegen. Exact entries require cold pinned VC9 primary-TU PE/MAP/PDB
ownership, current source/header/tool/producer receipts, exhaustive linked fields
and zero differences over every native byte. No Oracle implementation changed.

The precleanup recipe uses its complete linked owner. The teardown producer's
normal-COFF precleanup support retains the observed stack-call contract; its
standalone exactness remains independently gated. Per-unit producer acceptance
does not close the full product's TU/profile partition. Current diagnostics and
all affected historical script/program replays are under `.analysis/master-lifetime/`.

```bash
scripts/repo-python scripts/test-master-lifetime.py
```

The actual factory, precleanup, destruction, singleton release, host setup,
program/file, logger, chain registration/removal, document destruction and VM
marking sources link with VC9 i386 and the real CRT. Explicit fixtures provide
SCPT resource bytes, acquisition/callback services, virtual actors and a standard
COM-prefix texture receiver. These are not original game implementations or
address anchors.

Bounded cases cover publication before loading, constructor extent/tail zeroing,
VM matching including null documents, marking before actor deletion, a deleting
actor changing its node's next pointer, selective field/pause clearing, actual
program/document cleanup, texture Release, chain unlinking and singleton no-op.
Both critical-section modes execute with real initialized Wine critical sections
and balanced depth checks. Original game inputs and diagnostic comparison images
are not run. Dual-runtime equivalence, unreviewed actor behavior and portability
remain open.

The current linked precleanup contribution has the full native 201-byte extent
and its sole renderer field, with fourteen byte differences confined to tail
scheduling: the candidate loads the update-chain pointer before the +74/+1C
clears, whereas native performs the clears first. Its normal-COFF diagnostic is
216 bytes and grants no independent exact credit. Destruction has all 362 bytes
and every reviewed field, with two SIB-byte differences at +305/+308 exchanging
base/index roles for the same slot address. Both full guards remain enforced;
matching extents or effective addresses are not promoted as exact.

Final cold replay covered 30 affected owners: all nineteen previously exact
owners remain exact, creation and singleton deletion add two complete exact
owners, and nine frontiers retain their rejection conditions. The lifetime,
program-extension and program source examples pass with the frozen sources.
