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
| Initialization `0043F3D0..0043F4E2` | 275 | 15 | Two byte differences |
| Drawing dispatch `0043FC00..0043FC8B` | 140 | 14 | 120-byte complete candidate |
| Update chain thunk `0043FC90..0043FC96` | 7 | 1 | Exact, normal COFF |
| Draw chain thunk `0043FCA0..0043FCA6` | 7 | 1 | Exact, linked PE |
| Stage-list drawing `004463C0..0044655A` | 411 | 19 | Six diagnostic byte differences |
| Replay-selection drawing `00446C20..004470BB` | 1180 | 51 | 1237-byte complete candidate |

The accepted linked owners were verified across complete cold primary
PE/MAP/PDB contributions, source/tool/producer receipts and exhaustive linked
fields with zero replay differences. The update thunk separately passes full
normal-COFF relocation comparison. The destructor's complete replay finds only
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
unchanged. `InitializeTitleScene` at0043F3D0/275 now has the complete source
described below. These static results do not prove a
runnable title system or original-game thread behavior.

## Initialization and callback dispatch

`TitleSceneInitialization.cpp` supplies the complete two-chain/two-document
initializer. It captures the title global, constructs update/draw elements,
sets callback/context/flags, registers priorities6/56 and publishes each chain
after registration returns. Then acquire document24 followed by document25,
storing the results at +14/+18. Either null result calls ordinary `AppendLog`,
not `AppendErrorLog`, and returns -1. No rollback or error-flag write is added.
Success sets the first selection's wrap flag and clears the shared +4CE55C word.
The filename/error strings remain bound external data, not supplied definitions.

The complete cold primary owner is 275/275 with all 15 fields and only two
differences at +184/+235: native acquisition slot in ECX versus candidate EAX.
The actual registration, acquisition and log bodies are co-visible. This is
the existing acquisition-provider ABI gap, not a missing initializer path.
A private filename-first interface check gives 273 bytes, all15 fields and
91 full differing/missing positions, including two missing bytes, while
retaining EAX slot input. An ordinary cdecl hypothesis retains 275/two. Both
are discarded; the maintained document interface is unchanged.

Three additional missing inventory owners are now explicitly reviewed:
drawing dispatch140 consists of 107 reachable code bytes/45 instructions,
one alignment NOP and eight local DWORD destinations; its two chain thunks
are seven bytes each, with three/two instructions. Adjacent boundaries and
all absolute interior references were reviewed. The initializer's address
fields at43F419/43F46E bind the actual chain callbacks. Origin remains
indeterminate; these physical owners do not establish nominal original types
or authorship.

The update thunk pushes ECX to the updater's genuine stack/RET4 boundary and
is full normal-COFF exact. The draw thunk is full linked-PE exact only after
including the real initializer's callback-address stores: a direct-call-only
probe allows LTCG to re-ABI it to an EAX-input five-byte jump. Real address
escape retains ECX and the native MOV EAX,ECX/tail-jump sequence. No private
register declaration is substituted. The 1184-byte updater remains unsupplied.

`TitleSceneDispatch.cpp` also supplies the complete drawing switch: states
8/10/11/14/15 invoke their handlers, and every path returns1. The retained
candidate is120/native140, with all14 decoded fields bound in the complete
diagnostic and 112 differing/missing positions including 20 missing bytes.
Candidate-local destinations are rebased while preserving their own relative
offsets; they are never remapped to the native layout. Supplying the actual
state11 body recovers its private EDI receiver and the dispatcher's saved EDI,
superseding the declaration-only116-byte result. The dispatcher's native
eight-byte-aligned frame is still absent. Thus the real provider explains the
register requirement but does not by itself explain the frame. Actual source,
TU and compiler context remain open; no unused aligned local or fake ABI is
introduced.

## Replay-selection drawing and time identity

`TitleReplaySelectionDrawing.cpp` supplies the complete state11 handler.
Physical phase2 draws the current25-entry page at (58,80,0), advancing Y by15
with double intermediate arithmetic. Page bounds, selection and the ASCII
owner retain native reloads around the actual formatter. Missing entries use
the normal/user empty format. Present entries format metadata and calendar
fields, character/shot, difficulty, stage and the promoted metric. User entries
copy four bytes from replay+1E7 to the separate five-byte name buffer and
terminate it; source adds no availability or length check.

Phase4 captures the selected metadata, animates its header Y during the first
ten ticks using double subtraction/division, then draws stage rows1..7 from
(220,128,0), advancing Y by18. For an available row, stages below6 use the
next stage's nonnull snapshot values at+C/+38; otherwise use the originally
captured metadata values at+14/+6C. Slot/selection reloads remain independent
of that metadata snapshot. Both drawing phases restore the latest ASCII
owner's white color and style0; other phases return1 without those writes.
Formats and name tables remain external bindings, not copied game data.

Metadata has an **eight-byte timestamp at+C**, requiring four-byte structure
packing. The call at46D8E4 is `_localtime64`, not `_localtime32`: its native
fields+7/+22 call477735 (`___getgmtimebuf`) and46D62C (`__localtime64_s`).
The696-byte secure callee reads both timestamp DWORDs at46D697/46D69C and
checks the high/low64-bit range. Selected read-only VC9 archive inspection
finds39-byte wrappers in both `libcmt.lib:localtim.obj` (`__localtime32`) and
`loctim64.obj` (`__localtime64`). Their unrelocated code bytes are identical,
but their second REL32 binds different secure functions. The earlier masked
`localtim.obj` fingerprint establishes library family only; it cannot choose
the time width. The origin note is corrected without granting CRT exact credit.

The retained cold complete owner is1237/native1180. All51 decoded fields bind
by actual symbols/member roles; full diagnostic comparison retains1198
differing/extra positions, including57 extra bytes. Strict size comparison
rejects it. The EDI receiver is recovered naturally, but the candidate uses a
64-byte-aligned frame and a multiply-based remainder in the header path where
native has a plain18h local frame and signed division. An ordinary cdecl
declaration yields the same1237-byte body as the retained logical stdcall.

Two bounded private profile checks are rejected. `/fp:fast` retains1237 bytes
and64-byte alignment but changes native division by10 into multiplication by
0.1. `/Os` gives1113/native1180, all51 fields and1136 full differing/missing
positions including67 missing bytes; its aligned20h locals and branch-chain
dispatch also differ. Applying `/Os` to the supporting dispatcher yields68
bytes instead of140. Neither profile is retained. These complete source and
dependency findings grant no exact, runtime or whole-product credit.

## Stage-list drawing and settings ownership

`TitleStageSelectionDrawing.cpp` supplies the complete state8 handler. Phases
2/3 set the ASCII style word +18F94 to1. Once the title timer reaches10, or
immediately in phase3, queue six stage rows at (296,216,0), advancing Y by18
using the native double addition. Selection colors are grey for an unselected
row, light grey for an unavailable selected row, and yellow for an available
selection; phase3 blinks that last row to black when signed `frame % 4 >= 2`.
The handler restores white and style0 even when the phase2 drawing delay has
not expired. Other phases return1 without these writes. Reload the ASCII
global after each formatter call; the final reset uses that latest owner.
The existing `selectedIndex` source member at+18F80 is the ARGB value copied
by the actual text queue, despite its historical field name.

The stored-data projection has six 45F4h records, selected by character/shot,
and four groups of six eight-byte stage cells at record+5AC. A cell's value
is at+0 and availability byte at+5. Thus the availability addresses coincide
with the already exact flag initializer's shifted +5B0/+1 projection; this
does not establish a canonical complete stored-data allocation. Unavailable
and available rows use separately bound formats and the native stage-name
pointer table. No table/string definitions are supplied by this code.

The title reader uses fields of the existing session-settings storage rooted
at004B0C40: primary selection+50, secondary+54 and difficulty+68. Replacing
independent scalar aliases with that field view restores the native settings
reloads after the color store, eliminates the extra receiver spill and recovers
the full411-byte size. A switch over phases2/3 recovers the native unsigned
range guard; direct field access for the formatted value avoids folding5A4
into the cell pointer. These are ordinary data/control-flow owners, not added
barriers or register declarations.

The retained cold complete primary PE/MAP/PDB owner is411/411 with all19 fields
bound by actual member/symbol role in a full diagnostic. Six bytes remain at
+127/+133/+139/+246/+252/+258: twice, the candidate loads primary then secondary
instead of native secondary then primary, with the corresponding LEA operands
reversed. The strict field-binding gate rejects four member-read positions;
there is no exact credit. Commuting the sum, a two-dimensional shot-pair view
and explicit selection snapshots retain these six differences. The first
scalar-alias/branch-chain source was406 bytes. The producer includes the real
dispatcher/initializer and the actual independent ASCII formatter/queue graph.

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
