# Title scene lifetime

The original Japanese 1.00b target was verified before local read-only Ghidra
and locked Capstone review. This batch supplies actual C++ title construction,
destruction, size query and singleton release, replacing the prior destructor
boundary in the five-owner dispatcher. Original authorship, complete member
declarations and production TU organization remain open.

| Complete native owner | Bytes | Linked fields | Current result |
| --- | ---: | ---: | --- |
| Constructor `0043F250..0043F318` | 201 | 4 | Exact |
| Destructor `0043F4F0..0043F6A7` | 440 | 36 | Two byte differences |
| Allocation size `0043EED0..0043EED5` | 6 | 0 | Exact |
| Global release `0043F720..0043F73B` | 28 | 3 | Exact |
| Creation / worker start `0043F6B0..0043F719` | 106 | 7 | Exact |
| Loader thread `0043F320..0043F3C4` | 165 | 12 | Exact |

The accepted owners have complete cold primary PE/MAP/PDB contributions,
current source/tool/producer receipts, exhaustive linked fields and zero
replay differences. The destructor's complete canonical replay finds only
register operand bytes 358 and 363 different: candidate loads/pushes the exit
ID through EAX, while native uses EDX. Its complete 440-byte extent and all 36
fields agree; it receives no exact credit and no register-forcing ABI or local
is introduced to hide the remaining difference.

## RTTI and physical owner

The vtable at `004A20CC` points to the six-byte size method, not a deleting
destructor. Its complete-object locator at `004AA5EC` points to type descriptor
`004B338C`, whose name is `.?AVTitleInf@@`. The hierarchy includes `TaskInf`.
The source models a base size-query interface, the observed base prefix, and a
nonvirtual title destructor. Reconstructed source names remain views; the
original virtual method name and the base's complete declaration are unknown.

The separate worker table at `004A3738` has locator `004AA868` and descriptor
`004B346C`, named `.?AVThreadInf@@`, with no additional base in its hierarchy.
That establishes the native worker class name, refining the earlier lifetime
notes without claiming its original member declarations or authorship.
Source RTTI names/data are not credited as exact product data by these code
comparisons.

The 0x5C38 title extent is independently supported by the allocation at 43F6B2,
its virtual size query, and the constructor's full memset extent. Observed
layout includes update/draw chains at 0C/10, selection objects at 28, 100, 1D8
and 5990, the timer at 2B4, exit VM ID at 66C, 100 replay pointers at 5A80,
pending storage at 5C10 and the worker at 5C1C. Opaque storage retains the
unreviewed intervals; it is not executable padding.

## Construction and compiler context

Natural member construction initializes each selection's depth/current/
excluded count to zero, wrap to one and count to 999, clears the timer's
initialization bit, and constructs the worker. The body then clears **the
entire object**, including these defaults and both vptrs, sets flags to 2
and publishes the global title pointer. Source preserves this observed order;
it does not restore the wiped defaults or repair the vptr after memset.
The size query returns `sizeof(*this)`, grounded by the real allocation extent.

The first uniform `/O2 /Ob1 /Gy /MT /EHsc /GL` context emitted 178 bytes:
it called the actual standalone worker constructor where native inlines it.
A single bounded check enabled `/Ob2` only for supporting
`RuntimeWorkerLifetime.cpp`, keeping the title primary TU at `/Ob1`. This
recovers the entire 201-byte native constructor, all four fields and zero
differences. The manifest records that per-TU support profile for the title
producer. This is a verified compiler candidate, not recovery of original
whole-product flags or TU partition. Existing accepted worker recipes retain
their own recorded profiles.

The destructor includes the genuine worker member and C++ exception cleanup.
Its EH field binds the owning compiler-emitted static handler to `004974AE`;
ordinary absolute member displacements remain fixed, including renderer file
slot address adjustments that numerically resemble image addresses.

## Creation and loader entry

`CreateTitleScene` is now cold complete 106-byte primary PE/MAP/PDB exact,
including all seven linked fields. Allocate/construct the full 5C38h title,
clear the shared loading word, stop its embedded worker, publish its entry and
active/stop fields, then start `_beginthreadex` with the title context and the
worker's thread-ID destination. Native construction failure still flows into
worker access; source does not add a null recovery path. The context contains
the genuine title constructor and worker bodies with their existing per-TU
profiles. The scene-dispatch caller at 4312AC remains unsourced.

The entry value 0043F320 was absent from the provisional inventory. Independent
canonical review finds a complete 165-byte owner ending at 43F3C4: all 47
instructions, including one reachable NOP, belong to the recursive CFG; both
returns and the neighboring seven/eleven-byte INT3 gaps are accounted for.
There are no absolute interior references or external branch patterns into
the extent. Both entry-address fields are in creation at 43F6ED/43F6F8. The
inventory, boundary and origin ledgers now include this owner; reviewed
behavior does not establish original authorship.

This loader reads global state, consumes no context and returns with plain
RET. Its supplied declaration is an ordinary no-argument cdecl function; the
creation source explicitly casts its address to the thread API's callback
type. Keep that native boundary separate from a portable thread interface.

`TitleSceneLoadThread` is cold complete 165-byte primary PE/MAP/PDB exact,
all 12 fields. Failure of `InitializeTitleScene` selects runtime mode2/3 from
flag2000h and returns zero without setting the loading-complete word. Success
with a gameplay scene waits for its current frame to reach180, unless runtime
flags180h cancel the wait; each 16ms sleep is followed by a fresh gameplay-global
read. Then capture renderer document slot1, invoke the real destructor on its
captured value, reload that slot for delete and clear it. A null initial gameplay
global skips both waiting and slot cleanup. Finally set the current title update
chain's flag2 and publish loading-complete1. These snapshots/reloads are native
behavior, not repaired concurrency semantics.

The loader's producer includes its real creation caller and the full existing
title/document context. Separate read-only complete MAP/PDB/field reviews also
confirm creation106/all7 and the actual constructor201/all4 with zero byte
differences in this combined context; their accepted primary recipes remain
unchanged. `InitializeTitleScene` at0043F3D0/275 remains a fixed unsupplied callee
and is the next source owner to close. These static results do not prove a
runnable title system or original-game thread behavior.

## Destruction and publication timing

The complete destructor performs these operations in order:

1. Reset the title vptr, stop the worker, and capture/remove the update chain
   element with its current chain manager. Enter/leave independently test
   runtime flag 8000 and update the byte critical depth.
2. Freshly capture the draw element and manager and repeat the chain protocol.
3. Release animation document slots 24 and 25. Each captures its own current
   renderer slot; Destroy receives the original file, delete reloads from that
   captured slot afterward, and the slot is then cleared.
4. Visit exactly 100 replay pointer slots, loading each when reached. Cleanup
   and delete use the captured pointer. Later replacements affect later slots;
   the title destructor does not clear this pointer array itself.
5. Signal event 1 using the current exit ID and actual animation event source.
   Then load and conditionally free current pending storage, clear it and
   unconditionally clear the global title pointer.
6. Automatically destroy the worker member, resetting its vptr and invoking
   Stop again. An earlier callback can have restarted it; this second stop
   occurs after the title global is cleared.

`ReleaseTitleScene` captures the global pointer before invoking delete. Global
replacement during destruction does not change the allocation it deletes.
It skips a null global. The five-owner dispatcher now uses the same real C++
destructor; the old free-function boundary and its test substitute are removed.
Replay teardown is now actual C++ source; only secondary-session cleanup remains unimplemented at that level; gameplay
and ASCII cleanup are now exact source. See [replay lifetime](REPLAY_SESSION_LIFETIME.md).

## Verification and retained evidence

`test-title-scene-lifetime.py` uses the actual title, worker, chain removal,
VM/document cleanup, VM lookup, replay lifetime and event source with the real
VC9 i386 CRT. Win32/free boundaries are bounded fixtures. Unused VM
interpreter execution aborts instead of supplying game behavior.

The driver checks guarded full construction, wiped defaults, qualified size
query, null global release, both worker stops, chain/manager replacement and
late lock flags, captured-slot/file replacement, late replay selection through
slot 99, event-before-free ordering, related VM notification, pending storage
replacement and tail publication clearing. A callback rearms the worker and
verifies the second stop observes the cleared title global. Owned test PEs
contain real CRT code and are distinct from diagnostic address-anchor images,
which are never executed. Concurrent-worker and original-game equivalence
remain unproven.

The existing scene-ownership driver now uses the real title destructor rather
than its former mock, and the complete outer-shutdown driver is checked too.
Only actual affected recipe contexts are cold rebuilt. Current target-attested
reviews, RTTI/CFG/field inventories, the first context, bounded support-profile
check, complete current comparisons and test logs are private under
`.analysis/title-scene-lifetime/`.

```bash
scripts/repo-python scripts/build-match-unit.py --unit construct-title-scene
scripts/repo-python scripts/compare-linked-function.py --unit construct-title-scene
scripts/repo-python scripts/compare-linked-function.py --unit title-scene-allocation-size
scripts/repo-python scripts/compare-linked-function.py --unit release-title-scene
# Complete canonical replay currently retains two differences.
scripts/repo-python scripts/compare-linked-function.py --unit destroy-title-scene
scripts/repo-python scripts/test-title-scene-lifetime.py
scripts/repo-python scripts/test-runtime-scene-owners.py
scripts/repo-python scripts/test-main-runtime-shutdown.py
```

Replay integration additionally requires the current title `/EHs` candidate
with actual worker support kept `/EHsc`; using one exception profile for both
changes either replay's native stack ABI or title's final EH-state store. This
retains the table's exact owners and 440-byte/two-difference destructor. See
[replay compiler context](REPLAY_SESSION_LIFETIME.md#candidate-compiler-context)
for the bounded 441/448-byte controls and the unresolved production profile.
