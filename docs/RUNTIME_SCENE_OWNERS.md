# Runtime scene ownership and ending teardown

This batch reconstructs the complete five-owner dispatcher at `0042F830`, the
ending parent and animation destructors, and the worker's real C++ lifetime.
The original Japanese 1.00b target was verified before read-only local Ghidra
and locked Capstone review. Current cold results are recorded in the ledgers;
source presence, codegen, origin and native product closure remain separate.

| Complete native owner | Bytes | Linked fields | Current cold result |
| --- | ---: | ---: | --- |
| Ending animation destructor `00410A50` | 178 | 4 | Exact |
| Ending scene destructor `00410EA0` | 405 | 36 | Exact |
| Worker constructor `00464BD0` | 21 | 1 | Exact |
| Worker virtual destructor `00464C20` | 16 | 2 | Exact |
| Worker scalar deleting destructor `00464BF0` | 36 | 3 | Exact |
| Five-owner dispatch `0042F830` | 141 | 16 | Nonexact; current candidate 138 |

All five accepted owners have cold complete primary PE/MAP/PDB ownership,
current producer receipts and exhaustive zero-difference replay. The existing
worker Stop retains its complete 101-byte zero-difference comparison. The outer
shutdown producer now includes the actual dispatcher and ending bodies; its
current candidate is 439/431 after actual session/sound queue integration;
all 35 fields are source-bound but the complete-size guard rejects it. The
earlier 431-byte/12-leading-byte diagnostic belongs to the prior context; see
[session lifetime](RUNTIME_SESSION_LIFETIME.md). Neither nonexact caller receives exact credit.

## Five-owner dispatch

`ReleaseRuntimeSceneOwners` clears `004CF468`, then processes these global
cells in order. It reloads each cell when that owner's turn is reached, saves
that pointer across cleanup, and deletes the captured allocation. It does not
clear those cells itself; cleanup functions can change later selections.

| Global cell | Maintained identity | Native cleanup | Source state |
| --- | --- | --- | --- |
| `004B44E8` | Existing `g_SecondaryDialogueSession` | `00422290` | Complete nonexact source |
| `004B4530` | `g_TitleScene` | `0043F4F0` | Complete nonexact source |
| `004B44F8` | `g_GameplayScene` | `0042EC00` | Complete exact source |
| `004B43D8` | `g_EndingScene` | `00410EA0` | Complete source |
| `004B4518` | `g_ReplaySession` | `0043B450` | Complete nonexact source |

The first cell keeps its earlier source identity; that query's name does not
establish the full owner's nominal class. Title loading references `title.anm`
and `title_v.anm`. The gameplay and replay labels describe provisional roles;
none of these names claims recovered original identifiers or authorship. The
secondary-session cleanup consumes one stack pointer and RET4. Its complete
body is now maintained; see [session lifetime](RUNTIME_SESSION_LIFETIME.md) for
its lower boundaries and current cold comparisons. Gameplay and nested ASCII lifetime are now
actual C++ source; see [gameplay lifetime](GAMEPLAY_SCENE_LIFETIME.md).
Replay teardown is now actual C++ source; see
[replay lifetime](REPLAY_SESSION_LIFETIME.md) for its conditional global clearing
and cursor-array destruction. The ending destructor obtains its private EBX
receiver
naturally from the actual source graph. The newly sourced nonvirtual title
destructor also retains its native stack receiver/RET4 contract naturally; see
[title lifetime](TITLE_SCENE_LIFETIME.md) for current codegen and RTTI evidence.

The dispatcher is a complete 141-byte native owner, with 47 reachable
instructions, 16 linked fields, RET and CC neighbors. Its natural current
candidate is 139 bytes: native saves/restores ECX in addition to EBX/ESI.
That extra pair remains an original caller/TU/compiler-context frontier. No
unused input, artificial stack local or padding is added to force it. The
full canonical size guard rejects the owner; it has no exact ledger entry.

## Ending identity and parent cleanup

Factory `00411060` allocates 0x28 bytes, zeroes them, publishes the ending
cell and invokes initializer `00410C60`. That initializer selects names from
the `e00.msg`, `e01.msg`, ... table at `004AF128`, reads the selected resource,
and allocates the 0xF0-byte animation/script child. This supports the ending
role without reconstructing those startup owners or committing their data.

`EndingSceneView::~EndingSceneView` covers `00410EA0..00411034` (405 bytes,
106 reachable instructions). It performs these operations in order:

1. Capture update element and chain manager, conditionally enter runtime
   critical section zero, remove the captured element, independently retest
   flag 8000 before leaving and decrementing the byte depth.
2. Freshly load the draw element and manager and repeat that protocol.
3. Delete the child at `+18`, then clear that member.
4. Release renderer document slots 28, 29, 30 and 31. Each slot captures its
   own current renderer; Destroy receives the initial file, while operator
   delete reloads the file pointer from that captured slot after Destroy.
   Finally that slot is cleared. A replacement renderer affects the next slot.
5. Conditionally free `+14` script data, clear it, and unconditionally clear
   the script field, ending cell and auxiliary cell `004CE55C` at the tail.

The source uses actual chain removal, document destruction and VM marking.
The native has 36 linked fields; renderer member displacements remain fixed
receiver offsets, including address adjustments whose values happen to lie
inside the image's numeric address range. They are not normalized as pointers.
The destructor does not delete its own allocation. The wrapper does that
separately, even if the destructor changes the global ending pointer.

## Animation child cleanup

`EndingSceneAnimationsView::~EndingSceneAnimationsView` covers
`00410A50..00410B01` (178 bytes, 64 reachable instructions and four fields).
The 0xF0-byte physical extent follows its native allocation. It embeds the
worker at +0xD0 and holds five IDs at +0x40.

It stops the worker, then captures the current renderer. For each nonzero ID
it searches the primary list before the secondary list and returns the first
matching VM. It marks that VM with 10000000; when its draw-node previous link
is null, it marks every related node too. It does not unlink VMs, clear their
parent links, invoke VM release callbacks or delete their allocations. It
clears every ID, including missing and zero IDs.

Automatic worker member destruction then resets the vptr and calls Stop
again. The source expresses this as ordinary C++ member lifetime. Its lookup
uses immediate return from the first matching list, matching the native common
found path. The initial assign/break spelling emitted 194 bytes with duplicated
null tests; that diagnostic remains separate from the current complete replay.

## Worker C++ lifetime

The table at `004A3738` contains a single scalar deleting destructor. The native
constructor, nondeleting destructor and scalar deleting destructor independently
support replacing the earlier opaque vtable field with a real virtual destructor.
Physical offsets and the 0x1C-byte projection remain unchanged. The later
[RTTI review](TITLE_SCENE_LIFETIME.md#rtti-and-physical-owner) establishes the
native name `ThreadInf`; complete original declarations and allocations remain
open.

| Native owner | Bytes | Maintained C++ source |
| --- | ---: | --- |
| `00464BD0..00464BE4` | 21 | Constructor in `RuntimeWorkerLifetime.cpp` |
| `00464C20..00464C2F` | 16 | Inline virtual destructor in `RuntimeWorker.hpp` |
| `00464BF0..00464C13` | 36 | Compiler-generated scalar deleting destructor |

The constructor writes the vptr and zeros handle, thread ID, stop request and
active fields only. It leaves +0x14/+0x18 untouched. A read-only explicit span review
found the complete 21-byte helper in an earlier inventory gap, with seven
reachable instructions, CC neighbors and no known entry reference. It is
tracked explicitly; its production reachability is not invented.

The virtual destructor resets the vptr and calls actual Stop. The scalar
variant also honors bit zero of the genuine deleting-destructor flags before
operator delete and returns the receiver through the compiler's C++ ABI. The
source does not manufacture that return or add a fake register convention.
The current lifetime producer binds all three complete primary contributions
through PE/MAP/PDB ownership, including the scalar/vector alias at the same
entry. The additional alias is not a second exact owner.

## Verification and retained evidence

`test-runtime-scene-owners.py` builds actual five-owner dispatch, both ending
destructors, worker lifetime/Stop, chain removal, VM construction, document
cleanup, replay lifetime and VM marking with the real VC9 i386 CRT. The
remaining secondary-session cleanup, recording/startup and Win32/free boundaries
are explicit fixtures. It exercises
first-list precedence, missing/zero IDs, related marking without unlinking,
renderer replacement while stopping, late chain/manager selection, lock flag
changes, file replacement between Destroy and delete, renderer changes between
slots, tail global clearing, late selection of later owners and all-null dispatch.
Worker construction is checked against guarded storage and untouched fields.

The existing worker/pause and complete outer-shutdown drivers are also run for
the changed worker header. Their borrowed storage snapshots use raw bytes rather
than copying an object whose virtual lifetime would add extra destructor calls.
Owned test executables use real CRT allocation and release; diagnostic anchor
PEs are never executed. These bounded tests do not establish concurrent-worker,
original-game runtime equivalence, whole-product closure or portability.

Current target-attested reviews, CFG/field inventories, complete cold ownership
reports, rejected frontiers and test logs are private under
`.analysis/runtime-scene-owners/`. Only the actually affected worker/outer and
new owner recipes are rebuilt; unrelated historical cohorts are not replayed.

```bash
scripts/repo-python scripts/build-match-unit.py --unit destroy-ending-scene-animations --unit release-runtime-scene-owners --unit construct-runtime-worker --unit stop-runtime-worker --unit shutdown-main-runtime
scripts/repo-python scripts/compare-linked-function.py --unit destroy-ending-scene
scripts/repo-python scripts/compare-linked-function.py --unit destroy-ending-scene-animations
scripts/repo-python scripts/compare-linked-function.py --unit construct-runtime-worker
scripts/repo-python scripts/compare-linked-function.py --unit destroy-runtime-worker
scripts/repo-python scripts/compare-linked-function.py --unit delete-runtime-worker
# Complete size/field rejection remains expected for a nonexact owner.
scripts/repo-python scripts/compare-linked-function.py --unit release-runtime-scene-owners
scripts/repo-python scripts/compare-linked-function.py --unit shutdown-main-runtime
scripts/repo-python scripts/test-runtime-scene-owners.py
scripts/repo-python scripts/test-runtime-shutdown.py
scripts/repo-python scripts/test-main-runtime-shutdown.py
```
