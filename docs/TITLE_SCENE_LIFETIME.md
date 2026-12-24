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
| Initialization `0043F3D0..0043F4E2` | 275 | 15 | Complete exact |
| Drawing dispatch `0043FC00..0043FC8B` | 140 | 14 | 60 diagnostic byte differences |
| Update chain thunk `0043FC90..0043FC96` | 7 | 1 | Exact, normal COFF |
| Draw chain thunk `0043FCA0..0043FCA6` | 7 | 1 | Exact, linked PE |
| Stage-list drawing `004463C0..0044655A` | 411 | 19 | Six diagnostic byte differences |
| Replay-selection drawing `00446C20..004470BB` | 1180 | 51 | 1212-byte complete candidate |
| Score-list drawing `00447E10..004480B0` | 673 | 30 | 644-byte complete candidate |
| Score-name drawing `00448690..004489DE` | 847 | 40 | 848-byte complete candidate |
| Replay-save/name drawing `00448FB0..00449353` | 932 | 49 | Exact |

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

The current complete cold primary is275/275 with all15 fields and zero
differences. The real acquisition renderer member restores the native ECX slot
protocol at+184/+235; registration and the actual plain logger remain co-visible.
See [receiver ownership and complete comparisons](ANIMATION_ACQUISITION_OWNER.md).

The earlier free-function checkpoint had two differing slot opcodes. A private
filename-first trial gave273 bytes/all15/full91, and cdecl retained275/two;
both were discarded. No extra formal, forced register or padding is retained.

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
8/10/11/14/15 invoke their handlers, and every path returns1. Before score
integration, its candidate was120/native140, with all14 fields bound in the complete
diagnostic and 112 differing/missing positions including 20 missing bytes.
Candidate-local destinations are rebased while preserving their own relative
offsets; they are never remapped to the native layout. Supplying the actual
state11 body recovers its private EDI receiver and the dispatcher's saved EDI,
superseding the declaration-only116-byte result. The dispatcher's native
eight-byte-aligned frame was still absent. State11 alone explains the register
requirement but not the frame. The subsequent actual score provider recovers
that frame; its current complete results are described below. No unused aligned
local or fake ABI is introduced.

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

Before score integration, the cold complete owner was1237/native1180. All51 decoded fields bind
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

A later bounded combined-graph check supplies both actual stage8 and state11
to the same drawing dispatcher. Complete comparisons retain dispatch120/140,
stage-list411/411 with six differences, replay1237/1180 and the exact7-byte
draw callback. Missing visibility of the other supplied drawing handler does
not explain these gaps. Giving both replay phases a single shared position
local also retains the complete1237-byte body and its64-byte alignment; do not
repeat that scope-only hypothesis.
Combining the actual dispatcher, stage-list and replay bodies in one private
TU likewise retains all four complete results. Same-TU visibility alone does
not repair the frame or the six settings operands; the maintained source
partition is unchanged by that discarded check.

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

The drawing projection selects the six character/shot combinations with45F4h
stride. Its root-relative stage-cell base+5AC includes the eight-byte workspace
prefix; the concrete record's base is+5A4. Each record has four groups of six
eight-byte cells, with value+0 and availability byte+5. These addresses also
coincide with the exact flag initializer's shifted+5B0/+1 projection. The actual
constructor initializes **seven** records; the seventh role remains unproved.
See [the complete allocation](SCORE_RECORDING_WORKSPACE.md). Unavailable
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
Replacing the two selection snapshots with const field references, following
the field-liveness lead from TH10/TH09, still gives411 bytes and the same six
differences. Strict member bindings reject it. That private check is discarded;
neither references nor textual read order establishes the native allocation.

## Score-list drawing and stored-record layout

`TitleScoreDrawing.cpp` supplies state10 at00447E10/673. Only physical phase2
changes drawing state. Capture the difficulty from selection+100, initialize
position(48,160,0) and style1. When selection+1D8 is zero, draw ten ranked
entries, starting shade255 and reducing it by16 per row. The packed ARGB color
has alpha/blue255 and matching red/green shade; Y advances by double18.
The bounded native review covers all186 instructions through RET4, all30
linked fields and the neighboring two/fifteen INT3 bytes. Existing reviewed
boundary and indeterminate-origin classifications remain; this does not prove
original nominal types, authorship or production TU partition.

The original drawing projection uses root-relative entry base18h followed by
five difficulty lists of ten1Ch-byte score entries. Its count+590, signed frame
total+594, difficulty counts+598..5A8 and stage base+5AC all include the eight-byte
workspace prefix. The actual45F4h record starts at root+8: entries+10h,
count+588h, frames+58Ch, counts+590h and stages+5A4h. Entry fields are score
DWORD+0, signed stage/rank bytes+4/+5, nine copied name bytes+6, packed64-bit
timestamp+10 and float metric+18. The observed copy span leaves one alignment
byte; the old ten-byte projection did not establish logical name capacity.
[The workspace owner](SCORE_RECORDING_WORKSPACE.md) now binds the full seven-record
allocation and trailing metadata; original data definitions remain open.

A nonzero timestamp uses the genuine64-bit local-time wrapper, then freshly
reloads the workspace pointer and selected record before formatting. Preserve
the captured difficulty/row while reloading those owners. Date fields use the
full year+1900, unlike replay selection's year modulo100. A zero timestamp
uses the separate undated format. Stage and rank are sign-extended; no bounds,
name-length, date-success or missing-record guards are added.

Regardless of the list gate, draw count at(328,378,0), elapsed time at Y396
and the captured difficulty's count at Y414. Time arguments are signed
frames/216000, frames/3600 modulo60 and frames/60 modulo60. These accesses
reload the selected record between real formatter calls. Finally restore the
latest ASCII owner to white/style0. Formats and stage names remain external
bindings. The genuine dispatcher declares this handler's integer return and
stack/RET4 boundary; the old void declaration is superseded.

The real score body changes its consumers even before its own codegen is
exact: the drawing dispatcher acquires the native eight-byte-aligned EBP
frame, and replay drawing loses its separate64-byte-alignment prologue and
recovers the native18h locals with EBP available as a loop counter. This
supersedes the earlier120-byte dispatcher/1237-byte replay context. The
dispatcher cases are now written in native physical order11/10/14/15/8;
the jump-table destinations remain fixed comparison obligations. No stack
alignment annotation, padding or register declaration is added.

Current complete score primary is644/native673 with all30 fields bound by
actual role and643 full differing/missing positions, including29 missing bytes.
Strict size comparison rejects it. Native uses a stack title argument/RET4
and reuses that incoming slot for the row number. The candidate uses private
EDI/RET and1Ch locals rather than18h; entry-address materialization also differs.
Changing the initial phase guard to the family's natural switch preserves644
bytes (the earlier if-guard diagnostic had640 differing/missing positions).
No ABI-forcing wrapper or dummy argument is introduced.

With native case order, complete dispatch is140/140/all14 fields but retains60
full differences: the score call has no native PUSH argument, shifting later
code destinations and changing alignment bytes. Strict exhaustive fields and
fixed local targets reject it despite equal size. Complete replay is now
1212/native1180/all51 fields, with1096 full differing/extra positions including32
extra bytes. The native frame is recovered; header constant-remainder/register
scheduling and full layout remain open. Source presence, frame recovery and
equal sizes grant no exact or runtime credit.

## Name entry and replay-save drawing

`TitleNameEntryDrawing.cpp` supplies the remaining two drawing handlers:
state14 at00448690/847 and state15 at00448FB0/932. Their native title receivers
are stack parameters with RET4 and integer result1. Local review decodes the
complete234/256-instruction extents, including internal alignment/skipped code,
and all40/49 linked fields. Each has four preceding INT3 bytes, followed by
one/twelve INT3 bytes respectively. Their only raw direct callers are the
dispatcher's43FC3C/43FC4C calls; no raw address literals were found. Existing
reviewed boundaries and indeterminate origins remain. Original nominal types,
authorship and production TU partition are still open.

State14 acts only in physical phase2. Capture difficulty once from the shared
settings+68, then draw ten score rows from(48,160,0), advancing Y by double18.
Reload character/shot and workspace for each row, and again after localtime,
while keeping that difficulty and row. The score fields/date formatting are
those of the existing1Ch entry view. When scene+5988 is nonzero, use the
255..111 red/green shade gradient. Otherwise the selected row is white and
other rows are404040 grey; draw the editable name at X84 and Y160+18*selection,
then its yellow cursor and the keyboard.

The editable string starts at title+5978; cursor+5984 and the committed flag
+5988 follow. The projected12-byte span to the cursor does not establish the
original logical string capacity or termination policy. Cursor X is84+9*index,
subtracting9 again for index8. No new bounds or termination writes are added.
State14 deliberately leaves ASCII style1 set. A committed row list also keeps
its last row's gradient color; the editable-name path restores white after the
keyboard. Other phases return1 without changing style/color.

State15 phase2 lists the first25 replay slots from(58,80,0), advancing Y by
double15. Capture each payload across the64-bit localtime call, use its name,
year modulo100, character/difficulty/stage and promoted metric, or the distinct
empty-slot format. The slot iterator advances after formatting, independently
of the row number incremented before the variadic call. These are not the
paged/user-replay reads of state11.

In phase3, capture the selected slot number, animate the header from its list
Y=80+15*index toward240 over the first ten ticks, and format the current global
replay's payload. The name argument is the fixed external pending-name string,
and the stage label is the fixed element8; neither comes from the editable
name or metadata stage. Once the timer reaches10, draw the name at(112,240,0),
its cursor at112+9*index (again subtract9 at index8), then the keyboard. Header
and editor positions have separate source lifetimes. Phase3 does not set
style1 before drawing. Both drawing phases finally clear style before restoring
white; other phases return1 without those writes.

Both keyboards contain91 cells in13 columns, starting at(212,360,0), with X
steps of double18 and Y steps of double16 at row wraps. Cells0..87 sign-extend
bytes from the external character table;88/89/90 use codes81h/7Fh/80h. The
selection at title+5990 controls yellow versus808080 grey. Reload the ASCII
owner at each iteration, and use its latest value for the final white reset.
Character tables, formats and literal strings remain external bindings.

Replay-save/name drawing is now cold complete primary PE/MAP/PDB exact across
all932 bytes and49 exhaustive linked fields. Full raw text E8/E9 and whole-file
DWORD-window scans find no exterior interior reference. The reviewed boundary
accounts for925 reachable code bytes and seven internal alignment bytes;
no part is masked or omitted. This acceptance grants codegen credit only.
Separate complete support-owner reviews in this same cold image also confirm
the actual formatter80/all4 fields and queue207/zero fields with zero byte
differences; their accepted primary recipes are unchanged.

Three real source lifetimes close it: reload ASCII at the loop head, keep
header/editor position objects separate, and capture the final ASCII owner
once after the keyboard's last call. That same owner receives the initial
white reset and the common style0/white reset. Reloading the global between
those writes gives930/932/all49 fields with290 full differing/missing positions,
including two missing bytes. It also changes unrelated list-phase register
allocation. The single captured owner recovers the native EAX/EDX choices and
every byte without annotations, padding, dummy calls or profile changes.

The initial source was826/847 with38 fields and737 full differing/missing
positions for score-name, and917/932 with47 fields and666 full differences for
replay-name. Moving the ASCII reads to their native loop-head positions
recovers all40/49 fields; separate editor/header objects and independent
slot traversal then isolate the final snapshot gap. A loop-latch row increment
and explicit slot iterator produce the same930-byte intermediate. The retained
source uses the ordinary row loop. No such intermediate earned exact credit.

Score-name remains848/native847, all40 fields bound by actual role and628 full
differing/extra positions including one extra byte. Its native stack/RET4 and
10h frame are recovered, but score-record address materialization, advancement
of the derived row offset before formatter calls, and register allocation
differ. Strict size comparison rejects it. Its complete source supplies the
last missing drawing dependency, while dispatcher140/all14/full60, score644/673,
replay1212/1180 and stage411/six retain their prior nonexact frontiers. All five
title drawing handlers now have source; only replay-name gains new exact credit.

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

## Title frame owner and menu dispatch (43F760)

The reviewed stack-receiver owner spans 1184 bytes including a 16-entry
absolute jump table (17 local fields including its dispatch operand).
The maintained TitleSceneUpdate.cpp implements the entire owner:
idle title page 1 counts 1800 frames, resets on low-word input, rotates
demo2/demo1/demo0, loads the actual replay slot, chooses the first of
eight nonnull stage records, publishes replay settings/asset table and
mode 13, destroys the temporary replay and resets the idle counter.
The source retains the native unchecked replay allocation/payload accesses.
The original 5C14h counter and 5C18h flags govern the delayed five-frame
title music start and the initial menu-entry animation request. Page zero
invalidates renderer file slots 5,6,2,0, releases the ASCII transition,
restores saved difficulty for demo return, and routes entry choices
0/1/2/3 to the main, replay or music-page update. All sixteen page values
are covered, including shared dummy-music paths for 2/9/12, then the
native near-unit-scale or float-accumulating timer step. Twelve page
handlers remain separate unresolved logical interfaces; no bodies are
invented. The native jump table has fifteen distinct destinations
(states 9 and 12 share one). Original nominal types and data ownership
are not asserted.

Selected VC9 /GL compilation produced the primary and all ten support
objects (actual replay loader/destructor, menu page/selection, document
mark, music/queue and transition providers plus independent caller
context). The selected cold invocation was terminated during link, so
the retained objects were linked in a resumed diagnostic without
claiming a cold receipt. Full PE/MAP/PDB owner 1084/native1184, 77/77
candidate external fields role-bound against 81 native; 17 local
fields. Full extent remains nonexact. No whole-product or original
runtime claim, assembly or padding.

## Four adjacent menu support leaves

The previously untracked entries 43F110/26, 43F130/45, 43F160/12 and
43F170/12 have complete contiguous decoded bodies, adjacent INT3 and
no exterior interior references in the raw REL32 and full-file pointer
scan. No established direct caller or original authorship is inferred.
TitleMenuSupport.cpp supplies their natural source:
slot lookup returns whether the renderer finds the indexed title VM;
slot 1 teardown destroys the actual document, deletes the reloaded slot
pointer and clears the same cell; gameplay frame reads the global
owner's 4F4h field; indexed stored clear flags read a signed byte at
1E9D0h and mask bit 10h. The original unchecked indices and receivers
are retained.

Fresh selected cold normal COFF accepts the frame reader (12 bytes,
one relocation). Fresh selected cold linked context with actual VM
lookup, document destructor and marker accepts document teardown
(45 bytes, three fields) and clear flag reader (12 bytes, zero fields)
with no differences. Slot lookup has the correct 26-byte extent and
two external roles, but swaps scene/index registers and schedules
the renderer load before the ID push; strict fields reject. No exact
credit for that owner yet. No game runtime claim.

## Replay page and scan worker (2026-12-11)

The 1408-byte owner at `4466A0` now has complete ordinary C++ source
`UpdateTitleState11` in `src/TitleReplayPage.cpp`. The six native states
cover opening and scan initialization, delay, row/group navigation,
confirm/cancel, recorded-stage exclusion and selection, fade/handoff to
runtime mode 13, and completion-gated cleanup of all 100 replay slots.
The previous-selection cells are stored before movement, not replaced by
local-only values. The scan flags retain the native cancellation/completion
bits; the worker starts the actual existing `ScanTitleReplaySlots` owner.
The helper at `446690` is an independently bounded eight-byte call/zero/RET
body. The source deliberately retains the observed no-argument worker
interface (the existing worker-launch boundary casts this to its thread
routine type, as in the ending/script-viewer owners). Its fresh selected
VC9 normal COFF comparison verifies all eight bytes and the single scanner
call relocation. The larger page has compiled but is still nonexact;
82 native linkage fields include seven local switch references.
The title frame now calls the real state-4 joystick and state-11 replay
page owners; its revised linked context is pending, not an exact receipt.

The first targeted cold build produced the primary and all fourteen original
support objects before timeout; resuming the link gave a complete
1308/native1408-byte contribution with 67/75 external native roles and
seven local fields. Independent real worker and renderer inputs in the
maintained context probe prevent their specialization to the one caller.
Together with native physical state ordering (stage selection before
launch), the incremental link produces 1316/native1408, 69/75 external
roles and seven local fields, with all candidate external fields uniquely
bound. The six missing roles are repeated reads of pressed input at
`g_InputState+12`. These are diagnostics, not cold receipts or exact
credit. The independently rebuilt eight-byte worker remains strict COFF
exact after this source refinement.

The replay page selected cold compilation produced the complete support graph,
but was interrupted before receipt. Resumed linked diagnostic was 1308/1408
bytes, 67 mapped external fields and seven local fields. Independent real
worker and renderer caller inputs recover both missing address fields;
ordering the switch arms as native gives 1316/1408, 69/69 mapped candidate
external fields versus 75 native, seven local fields. The six remaining
field differences are consolidated pressed-input loads. No exact claim.
The affected scan worker remains cold COFF exact after the source refinement.


## Practice-stage selection (2026-12-11)

The 1016-byte owner at `445FC0` now has complete natural C++ source
`UpdateTitleState8` in `src/TitleStageSelection.cpp`. All five states
cover the six-stage cursor, scripts 118/120, opening delay, movement,
stored character/difficulty/stage availability, confirmation and rejection,
the native keyboard snapshot and first matching number key, fade/overlay
and mode 7 handoff, plus cancellation and animation retirement. The
stored stage cell uses the existing score workspace record layout.
The original keyboard backend test is preserved: zero selects the
virtual-key indices 31h..39h; nonzero selects scan-code indices 2..Ah.
The title frame calls this actual page owner instead of an unresolved
declaration.

The selected cold linked context produced a complete 1032-byte candidate,
68/68 external fields mapped versus 71 native and six local fields.
The remaining field-count differences are two consolidated pressed-input
loads and one saved-stage index load. The strict oracle rejects the
contribution size (native 1016); no exact credit is claimed. Original
runtime equivalence and deeper game-product closure remain open.


### Integrated title frame and practice-page fixture

The revised selected title-frame cold invocation compiled the primary and
all thirteen support objects, including the real joystick, replay and
practice-stage page bodies. It was interrupted during link and the fresh
objects were subsequently linked as a diagnostic. The complete title
frame candidate is 1088/native1184 bytes, 77/77 mapped external fields
against 81 native and 17 local fields. All three actual page targets are
bound; the other nine page owners remain unresolved. No cold receipt
or exact credit is claimed for this integration.

`scripts/repo-python scripts/test-title-stage-selection.py` compiles and
runs the maintained page, menu-selection and timer-setting code, actual
keyboard snapshot and animation-slot retirement using ordinary VC9
i386/CRT code. It passes opening/clamping, the delay threshold, wrapped
movement, unavailable and available stages in the selected shot/rank
record, first active digit, native backend-result indexing (including
Win32 return 2), disabled polling, ordered frame-10 overlay/transition,
frame-40 mode/stage/music handoff, and frame-6 cancel/retirement.
Animation allocation, event dispatch, sound and transitions are
test-observation boundaries; no original game or diagnostic anchor
binary is executed. This verifies source behavior, not game equivalence.

## Main title page (2026-12-11)

The complete 5092-byte owner at `43FDE0` is now maintained as
`UpdateTitleState1` in `src/TitleMainPage.cpp`. Its three native switch
tables contain 5/8/8 entries (24 local fields including dispatch operands).
Opening handles extra-mode unlock, practice-return selection, initial or
returning title animation IDs and the real 180-frame timer path. The
opening state creates the horizontal/vertical roots, notifies paired
related scripts on either side of the cursor, and changes to selection
at frame 191. Movement and cancel-to-exit retain the actual per-script
notify/execute calls and repeated registry lookups; unavailable extra
mode receives event 29. Confirmation handles all eight options, including
side animation release, double sound for option 5, and exit cancellation.
After the 20-frame delay, page routing, selection push, practice flag,
saved difficulty and extra-difficulty setup follow the native branches.
State 3 is a no-op. The actual main title frame now calls the source
owner, rather than an unresolved declaration.

The native direct-call/absolute-field inventory covers 132 external
fields and 24 local fields. Selected cold compilation produced the
primary and all fourteen real support objects, including the existing
animation interpreter as normal COFF (native stack argument), title
animation, timer, event and menu providers. The invocation was stopped
during link; a resumed link produced a complete 5392-byte primary
PE/MAP/PDB contribution. All 132 candidate external fields role-bind
against 132 native, with 24 local fields. The role multisets differ by
one pressed/repeat read and one difficulty write versus an extra sound
and state-setting call site. The full size differs by 300 bytes; this
is a nonexact diagnostic, not an official cold receipt. The title frame
recipe includes the new main page, but has not yet been rebuilt in this
context. No source ASM, padding or invented page behavior.


### Main title page source fixture

`scripts/repo-python scripts/test-title-main-page.py` compiles the
maintained main page, selection stack/navigation, timer and page
setters, slot creation, real VM registry/related-script lookups and
event notification, with a real VC9 i386 CRT. The fixture passes
locked/unlocked Extra, the 180-frame root creation and 191-frame opening
transition, paired related-script events (including disabled Extra),
movement across excluded choices, cancel-to-exit, all eight confirmation
and delayed page routes, side-VM retirement, the double music-page
sound, saved/practice/Extra difficulty paths, and return with existing
background VMs. VM allocation, interpreter execution and sound are
test-only observation boundaries, not original-game runtime validation.
No diagnostic anchor executable is run.


### Exact main title page, 2026-12-23

`UpdateTitleState1` now replays with zero differences: 5,092 bytes, every
linked field and the three switch tables. The changes are source structure, not
new behaviour.

- No case returns early. `break` to the single trailing return lets VC9 move the
  `EBX`/`ESI`/`EDI` saves past the state range check.
- `SelectMenuItem` is an in-class, out-of-line member. Callers then treat ECX as
  clobbered and hold the Extra difficulty in EDI.
- The vertical menu lookup also clears its stored id when the animation is gone,
  like the related-script lookups. That is the native `cmp eax,edi` and the zero
  store ahead of the factory call.
- Every confirmation row has its own exit, and the two start rows each repeat
  the start sequence. The compiler merges the shared tails into the native
  layout. The earlier hand-merged `goto` and `sound` variable left too few
  `scene` references: c2 then kept the constant `10h` in BL across the highlight
  loops and spilled `scene`, which grew the function by 140 bytes.
- The second highlight loop is a plain `for`; VC9 strength-reduces it to the
  native two-induction form.
- The animation services take the stored word as `const AnimationVmId &`.
  Constructing a temporary changes the argument register rotation.

`ExitMain` keeps one `goto`, from the cancel key into the Quit row.

## Title options page (4411D0)

The complete 860-byte five-state owner now has natural C++ source in
TitleOptionsPage.cpp: opens script 1 at layer 23, resets selection,
navigates the five rows and dispatches VM selection events, tests sound
on each new 60-frame multiple, adjusts both signed volume bytes in
five-point steps with native clamping, restores defaults 100/80/0,
and routes exit/joystick after a ten-frame closing delay. The first
cancel selects the exit row; the next cancels the menu. The two display
owners at 441530 and 4426B0 are explicit unresolved logical interfaces
in this initial graph. The title frame uses the real page rather than
the earlier boundary declaration.

Fresh selected cold linked candidate 824/native860, all 54 candidate
external fields role-bound against 54 native, six local fields.
Two consolidated pressed-input loads and a duplicated selection-event/
highlight path account for the field multiplicity differences.
Strict complete-size guard rejects the candidate; no exact credit.


## Complete options display owners (441530 and 4426B0)

TitleOptionsDisplay.cpp supplies both actual page dependencies. The
4476-byte highlight owner walks the root VM registry and related
draw chain for the five menu rows, notifying and executing paired
scripts below/above the cursor. The first volume's eight related
scripts receive event 30 when the selection is below that row; the
second volume receives event 30 or 31 when the selection is below or
above it. The selected row is not re-notified. Registry and root IDs
are reloaded at the native callback boundaries. The last five scripts
in the above-second-row branch use the actual lookup service, matching
the original distinction between inline and out-of-line root lookup.

The 3836-byte volume application owner publishes the signed music byte,
enqueues opcode 8 with the actual SetVol text, publishes the effect
volume byte and writes attenuation. The native nonzero-effect branch
uses the published music volume in the fourth-power gain formula;
zero effect volume yields -10000. The two volume displays bind twelve
digit sprites through the existing animation file/VM owner, with the
two sprite bases 2Ch/37h, and independently control both copies of
the hundreds/tens visibility bit at thresholds 10 and 100. Related
script IDs are resolved again using the captured renderer, preserving
the original unchecked mandatory-VM accesses.

The initial VC9 cold primary linked context with real animation lookup,
sprite binding, VM execution (normal COFF), sound queue and the actual
options page/independent caller yielded:
highlight 4883/native4476 bytes with exactly 61/61 external fields
role-bound; apply 4169/native3836, 115/115 candidate fields vs110 native
(five additional lookup calls). Both strict size guards reject; no
exact credit. The main frame and options page recipes now include the
real display bodies; their revised primary comparisons are pending.
No original game runtime claim.

### Join the final visible tens lookup

For volumes 10–99 and at least 100, native keeps distinct related-script
walks for the last tens digit but shares the renderer-ID lookup and bit-set
continuation. The music paths join at `00442FF6`/`00442FF8`; the effects
paths have the analogous final join. Keep the below-ten clear separate.
Resolve the last related VM on each path, then read its ID and apply the
shared visibility store using the already captured renderer.

The complete cold `ApplyTitleOptions` owner moves from 4,169 to
**4,122/3,836 bytes** and from five to two extra lookup calls. All 36
related-script comparisons remain, with all 110 native linked roles and
no unresolved operand. Sharing the entire lookup shrinks the owner to
3,989/3,836 but drops two native related walks. A direct ID-returning loop
also changes their schedule; an additional real joystick root does not
restore the sprite binder's private argument order. None of those controls
replaces the selected source. `HighlightTitleOptions` retains its 4,883-byte
extent and 61 linked roles. The options page and title dispatcher cold
review remain nonexact at 828/860 and 1,100/1,184 bytes. The focused real-CRT
options fixture checks both volume groups across 9/10 and 99/100 in
addition to the normal page flow.

### Exact title animation-slot query

The original 26-byte slot query has the private EAX scene/ECX slot
contract. The logical slot-before-scene declaration (as in the existing
FindTitleAnimationSlotScript owner) recovers that assignment. Constructing
a temporary from an integer ID still schedules the renderer load before
the ID push. Using the actual four-byte AnimationVmId value array
instead recovers the native EDX load/push followed by renderer reload.
Fresh selected cold strict linked replay accepts all 26 bytes and two
external fields. The other two linked leaves (45-byte document teardown
and 12-byte clear-flag reader) remain exact in that same cold graph.
The 12-byte gameplay-frame COFF owner also passes fresh selected replay.
Three natural loop rewrites of the separate menu-move owner were tested
in its existing receipt-bound caller graph: all 128/native121 bytes,
96 positional differences versus the maintained 121/40. None adopted.

The focused options-page fixture now passes on VC9 i386 with the real CRT.
It exercises all five option rows, both duplicated volume-digit groups,
leading-digit visibility, attenuation, event ordering, volume clamping,
periodic sound preview, defaults, cancel and joystick-subpage routing.
The maintained lookup, sprite binding, animation events, timer predicate
and selection stack are executed; device audio, VM allocation and script
execution remain test observation boundaries. No original-game runtime or
exact code generation claim follows from the fixture.


### Integrated options page and source behavior fixture

The options page was freshly cold-built with both actual display
owners in its support graph: 828/native860 bytes, all 54 observed
external fields role-bound and six local fields. The original shared
highlight tail is structurally observable; a natural common-tail
trial emitted 808/native860 with 52 mapped fields (no extra calls,
two consolidated pressed-input loads still missing). Since the
extent diverged further, the readable retained 828-byte source was
left unchanged. No exact claim for either candidate.

`scripts/repo-python scripts/test-title-options-page.py` compiles and
runs the actual options state machine and both display owners,
menu stack and state setters, timer predicate, animation registry
lookup, event notification and real sprite binding on VC9 i386/CRT.
It checks all five highlight rows in ordered callback/execution
sequence; twelve digit bindings, visibility thresholds 0/5/50/80/100,
attenuation -10000/-313/0, volume command order, opening delay,
signed-volume clamping, periodic sound preview, defaults, two-step
cancel, and joystick/main page handoff. The first fixture run exposed
a test expectation at a new frame-zero multiple; the fixture now
explicitly separates movement from the periodic preview frame.
Rendering allocation, script execution and audio commands are
observation boundaries; original-game equivalence remains open.
The title frame's expanded graph still needs a revised primary
comparison, separate from this cold options-page result.

## Difficulty selection page (2026-12-11)

The complete five-state owner at 444C80 (1604 bytes) is maintained in
TitleDifficultyPage.cpp. The entry captures normal/Extra root slot 131/132,
creates the exit animation and script 110, restores the selected difficulty,
and checks all six character/shot records for each relevant clear-count
indicator. Related-script lookup and flag-bit clear preserve the native
embedded-node traversal. Navigation and cancel/confirm send the real
animation events and menu sounds. The confirmed transition at frame 14
retains the chosen rank, pushes the selection and initializes the saved
character index; cancel at frame 6 restores the normal rank or the saved
pre-Extra difficulty and releases the exit animation.

The selected cold compilation was interrupted before the last support
object and receipt. That object was compiled and the newly produced
primary and twelve supports linked in a resumed diagnostic: full owner
1588/native1604, 64/64 candidate external fields mapped versus 66 native,
six local fields. The missing external occurrences are a workspace and
pressed-input reload. The title dispatcher now calls the real page owner.
No exact credit or original-game runtime claim; no assembly or padding.

The focused difficulty-page fixture runs ordinary VC9 i386/CRT code
with the real menu-selection stack, timer setters, slot creation/retirement,
renderer lookup, script lookup, event and both flag-bit owners. It verifies
all four normal-rank indicators across six shot records, the Extra
indicator, opening and exit thresholds, movement and selection events,
normal/Extra confirmation, saved character handoff and cancellation
restoring the pre-Extra rank. It independently checks both flag operations
on root/related VMs, marker-gated propagation, missing and zero IDs.
Animation allocation, VM interpretation and audio remain fixture observation
boundaries. No original-game runtime equivalence is claimed.

## Character selection page

The 1892-byte owner 4452D0 is now sourced as UpdateTitleState6 in
TitleCharacterPage.cpp. All five states are reconstructed: Extra
availability from each pair of stored clear-flag bytes, exclusion-list
updates and the native ordered fallback choice, script 111/143 creation,
rank-specific clear indicators from six actual shot records, cursor and
confirm/cancel events. The confirmation sends events 6 to the selected
portrait/label and scripts 95/96, then events 1 to the other two labels
and three indicators. After 14 frames it saves the character, pushes
the selection and restores the remembered shot only if the character
is unchanged. Otherwise the remembered shot and cursor become zero,
without prematurely publishing the session shot. Cancel after six
frames retires both slots, restores the difficulty page and remembers
the selected character. The title dispatcher calls the actual body.

Incremental linked diagnostic using freshly compiled primary/probe,
fresh flag-bit object from the previous selected cold and unchanged
difficulty-page supports: complete 1764/native1892 candidate, 70/70
candidate external fields vs 76 native, six local fields. Remaining
reference-count gaps are rank, saved-shot, input and character reloads.
No cold receipt, no exact claim, and no runtime equivalence claim.

## Shot selection page

The complete 1396-byte owner 445A40 is maintained as UpdateTitleState7.
Five states recover normal/Extra animation banks (175..177/178..180),
per-shot Extra exclusions, clear-count indicators, script 112, cursor
events, confirmation and one-second normal music fade. Practice mode
retains the shot and opens the stage selector at frame 10; the native
frame-40 fallback is retained as well. Normal/Extra game start uses the
stage asset table at index 1/7, both stage variant cells, and runtime
mode 7. Cancel saves the shot, retires the root and script 112, and
returns to character selection with the restored selection stack.

The incremental context reused unchanged character/stage-page support
objects and compiled the primary and independent probe; full linked
candidate 1272/native1396 bytes, 79/79 mapped external candidate
fields vs 83 native, six local fields. Remaining reference-count gaps
are two character and two rank reloads. No cold receipt, no exact
claim or original-game runtime claim. The main title dispatcher now
uses the real shot page, along with the difficulty and character pages.

## Music room page

The 2588-byte owner 449360 is now maintained as UpdateTitleState13.
The four native states load musiccmt.txt and parse each @ record
(filename, title and eight comments) with the existing mutable line
readers; allocate the eight comment VMs and two title rows per opening
frame; format known and obscured titles; manage ten-row visibility,
position tweening and selection notifications; progressively reveal
the eight comments; implement the unheard-track two-confirmation
prompt and sound-command routing; free the comment buffer and retire
animations on exit; restore title music and the saved selection.
The original @ skip without a separate byte-count decrement, entry-zero
heard flag write, failure/exit pop sequence, and unchecked native indexes
are preserved. Original resource string/table ownership remains open.

The new layout has compile-time offset checks for the 20 track IDs,
eight comment IDs, filename/title/comment arrays and scroll offset.
Incremental selected PE/MAP/PDB diagnostic compiled the primary and
actual parser, direct-event, tween, resource and text providers, reusing
existing support objects. Complete candidate 2248/native2588; 79
candidate external fields mapped, five local fields. Native has 85
external occurrences; consolidated input/sound/filename references and
two timer-setter calls in place of native inline resets remain. This is
nonexact; no cold receipt or original-game runtime equivalence claim.
The title dispatcher now calls the actual music page body.

The focused music-room source fixture passes on VC9 i386 with a real CRT.
Twelve synthetic tracks exercise the actual mutable comment readers,
opening row and comment VM sequences, ten-row scroll window, locked title
and two-confirmation prompt, progressive comment reveal, music requests,
entry-zero heard flag, exit retirement and both selection-stack pops.
The resource-load failure path is checked separately. Allocation, text
rendering, tween positioning, resource and audio services are fixture
observation boundaries, while lookup, animation events, slot helpers
and menu state/selection services use maintained bodies. The loader
fixture provides readable trailing storage because the native @ skip
does not decrement the remaining count separately. This is not an
original-game runtime equivalence or malformed-input safety claim.

The actual music-room caller context retains the existing 89-byte
ReadTitleMusicCommentLine candidate and the 59-byte skip body. Three
new ordinary newline-test/advance loop variants produced 95 or 105
bytes and regressed the positional comparison; the maintained reader
is unchanged and remains nonexact.

## Character-to-shot integrated fixture

The selected VC9 i386 real-CRT fixture now exercises both maintained
selection pages together with the actual selection stack/timer setters,
VM lookup, related-script lookup, slot creation/retirement, events and
flag-bit helpers. It verifies paired clear indicators, all nine
character confirmation events, same-character shot restoration and
changed-character reset without early session publication, practice
handoff at frame 10, normal and Extra game handoff at frame 40, Extra
character/shot exclusions, and both cancel/retirement paths. Animation
allocation, VM execution, audio and scene-transition services are
observation boundaries; original-game runtime equivalence is not claimed.
The earlier incremental machine-code frontiers remain nonexact.

Two further comment reader loop trials using a shared conditional
remaining-byte store recovered the instruction ordering locally but
expanded the full owner to 94/105 bytes; they were not retained.

## Score history and card list (2026-12-11)

UpdateTitleState10 at 4470C0 (2656 bytes) now has all four states
in TitleHistoryPage.cpp. It manages six shots, five card categories,
the score-summary/card-page selection, thirteen opening animation
allocations including the optional exit overlay, category and shot
cursor events, ten text-row VMs, page wrap and the native ordered
category refresh before the new page-count publication. The special
keyboard path preserves the Win32-to-DirectInput letter mapping,
pressed-edge snapshots, unsigned twelve-key progress, timeout and
real stored-flag initializer. Cancellation retires the native banks
and row animations before returning to the main page.

RefreshTitleCardPage at 447B20 (750 bytes) is maintained in its own
source. It scans the existing 113-entry category table, counts the
filtered page offset, obtains names from combined card records and
clear/attempt counts from the selected shot, space-pads names to
42 bytes, formats revealed/unknown/blank rows and publishes the
actual displayed row count. The 90h card layout and combined
record offset use the existing SessionDistortionRecord fields.
The native valid-input assumptions and unresolved resource data
obligations are retained.

The incremental PE/MAP/PDB graph uses the actual two new owners and
independent keyboard, renderer, factory and category inputs. The
full history primary candidate is 2444/native2656: all 160 external
reference occurrences match by role and all five local fields are
accounted for. The card support contribution is 696/native750,
16/16 mapped external candidate fields vs 17 native (one workspace
reload consolidated). Indexed global displacements are included in
both manifests, including the -2 byte keyboard-array addend. The
separate card primary recipe is declared but not cold-built. Neither
owner is exact; no cold receipt or original-game runtime claim.
The title dispatcher now calls the actual history page.

History data now have maintained definitions in TitleHistoryData.cpp:
the complete signed category table (113 entries with the native
irregular omissions and Extra tail), both format strings (including
the Japanese CP932 unknown-card placeholders), the twelve-key lookup
table and the zero-initialized keyboard snapshots/progress cells.
These are ordinary data definitions, not target instruction bytes.
The target table/string contents were checked against the locked PE.
Relinking the selected history graph with the real data instead of
diagnostic data anchors retains 2444/2656 and all 160 external roles,
plus the 696/750 refresh contribution with 16/16 mapped external
fields. Original external data obligations for these named cells are
therefore removed from this graph; no cold receipt or exact claim.

A focused VC9 i386 real-CRT fixture passes both maintained owners and
data, actual category count, menu state/selection, animation lookup,
slot/event helpers, keyboard snapshot and stored-flag initialization.
Coverage includes 113-card category distribution, revealed and hidden
row labels, 42-byte name padding, selected-shot statistics, category
and shot changes, partial-page blank rows, wrapping, delayed cancel,
Win32 conversion and DirectInput edge detection, held/wrong-key
behavior, timeout and actual flag initialization. Allocation, sprite
text rendering, VM execution and audio are observation boundaries.
The fixture is not an original-game runtime or malformed-input test.

The category-count leaf 40D840/25 is freshly strict exact in its
expanded selected primary context, using the actual history caller
and the maintained category table rather than an anchor for that
data. The complete 113-byte category table and 48-byte keyboard
lookup table were also compared directly at their linked public
symbols against the locked target; both match. The leaf already
had exact credit, so this strengthens provenance without increasing
the exact-function count.

## Result-name and replay-save pages

The remaining title page owners 4480C0 and 4489E0, each 1484 bytes,
are now maintained as UpdateTitleState14 and UpdateTitleState15.
The first recovers result music and overlay creation, selected shot
and rank decorations, the native temporary stage-eight score insertion,
rank/no-rank paths, the 91-cell character grid and eight-character
editing/confirmation, score and last-name publication, and the timed
transition to replay saving. The second opens all 25 native replay
slots, timestamps the active payload, preserves its stage-eight tag,
edits the name, deletes/replaces/reloads the chosen replay via the
actual existing providers, and retires the replay owner and slots on
the delayed exit. It clears all 100 pointer cells, as in the target.
The source preserves explicit destructor then operator-delete order
at the two native cleanup sites. Ordinary shared name-grid helpers
and checked field projections preserve the common name layout.
The alphabet, blank name, result music filename and replay-slot format
now have actual C++ definitions.

Selected incremental PE/MAP/PDB link includes both owners and real
score insertion, timer, replay load/save/delete, destructor, animation
and sound providers. High-score primary contribution 1432/native1484,
69 mapped candidate external fields vs 70 native, five local fields.
Replay-save support contribution 1392/native1484, 73 mapped candidate
external fields vs 74 native, six local fields. Both missing roles
are one consolidated alphabet reference. Explicit destruction removed
the initial generated deleting-destructor call from the replay candidate.
No cold receipt or exact credit; separate replay-save primary recipe
is registered but not cold-built. The title dispatcher now has actual
source bodies for every one of its nontrivial page handlers. The
expanded dispatcher itself still requires a selected link check.

The focused result/replay source fixture passes on VC9 i386 with a
real CRT. It executes the maintained score insertion, timer, selection
stack, character data, VM lookup/events, slot helpers, replay factory,
input-channel lifetime and replay destructor/delete wrapper. It checks
qualifying and nonqualifying scores, stage-eight rank insertion and
completion rate, name restoration and editing (including full length,
backspace and wrap), score/last-name publication, all 25 slot reads,
overwrite/save/reload, timestamp and variant, cancel and cleanup of
the active replay and all slot cells. Disk parsing/serialization,
VM allocation/execution and music/audio remain fixture observation
boundaries. No original-game runtime equivalence is claimed.

Keeping the character writes within the two actual cursor branches,
rather than passing an already loaded character to a shared append
helper, restores both native alphabet occurrences. Recompiled and
relinked selected candidates remain 1432/1484 and 1392/1484, now
with all 70 and 74 native external reference occurrences respectively
and five/six local fields. Both real-CRT page examples pass again.
This is a reference-structure improvement, not an exact match.

## Complete selected title dispatcher integration

The final selected graph after the result-page branch refinement
links the actual twelve page owners (main/options/joystick/difficulty/
character/shot/practice/history/replay/music/result/replay-save).
The primary UpdateTitleScene contribution is 1100/native1184 bytes,
79/79 mapped external candidate occurrences vs 81 native and 17
local fields. The two remaining reference-count gaps are one menu-page
setter and one main-page call merged by code generation. This is an
incremental graph, reusing previously compiled compatible support
objects; it has no cold receipt. Transitive resource, rendering and
other unresolved boundaries remain diagnostic anchors, not executable
game implementations. No whole-game or exact-dispatch claim.

All four new name-entry constants were checked at their actual linked
public symbols: alphabet (92 bytes including terminator), blank name
(9), result music path (16) and replay-slot format (14) are byte-exact.
The selected replay-delete leaf at 43B7C0/18 also remains strictly exact
in a fresh primary graph with the actual replay-save caller and real
destructor/input lifetime providers; both fields and all bytes match.
This strengthens existing exact provenance without adding another
exact function. The focused integrated page fixture passes.

## Title menu state data ownership

TitleMenuState.cpp now defines the eight shared menu/return/demo integer
cells and the 256-byte practice keyboard snapshot, with initial zero
values checked from the initialized PE data or zero-filled virtual data.
The selected integrated dispatcher graph uses the real definitions for
all nine symbols rather than diagnostic address anchors. The same header
is used by the runtime return-to-title transition and six title pages.
The resumed selected link retains the 1100/1184-byte primary candidate,
79/79 external candidate roles and 17 local fields. No cold receipt.
Three alternative ordinary demo/entry control-flow forms produced
1100, 1100 and 1072 bytes, without improving the two merged native
call occurrences; those trials were not retained.

A selected VC9 i386 real-CRT fixture now runs the maintained title
dispatcher and actual TitleMenuState definitions. It checks initial
data, all four entry choices, four document marks and ASCII transition
retirement, first-entry flags, demo-return difficulty restoration,
the five-frame music delay, 1800-frame idle threshold, low-word input
reset, all three demo filenames and index wrap, stage/payload handoff,
all twelve page-call routes, the three common dummy-music paths and
both unit/scaled timer advancement. The actual replay factory,
destructor/input lifetime, menu state/selection, document marking,
animation lookup/events, music filename request and dummy-music
owner execute. Disk reading, page dispatch observation and sound
command delivery remain test boundaries; individual page fixtures
are maintained separately. This is not full game execution.

Music-room data now have maintained definitions in TitleMusicData.cpp:
the comment filename, eleven full-width question marks in the hidden
track format, and the eight-line CP932 spoiler-warning pointer table
(including the repeated wide blank). The selected linked image was
checked at the actual public symbols and through all eight table
pointers. Every string including its terminator matches the target;
the repeated blank pointer also agrees. The fixture now uses these
actual strings instead of English stand-ins and passes. The selected
incremental music owner remains 2248/native2588, 79 mapped candidate
external fields and five local fields; no exact credit.

A selected music-room structure refinement retained variable resource and
sound inputs in the actual caller probe, then restored the native inline
opening/closing timer resets and separate locked-track sound-command
branches. The intermediate complete candidates were 2280, 2332 and
2352 bytes respectively against native 2588. The retained source has
83/83 mapped external candidate occurrences vs 85 native, five local
fields, and no extra external roles. The remaining occurrence gaps are
one animation-time scale reload and one repeat-input read. This is an
incremental link result without cold receipt, not exact credit. The
real-CRT music fixture passes with the actual CP932 strings.

## Independent opening-state owner

The previously omitted owner at 43FCB0 spans 292 bytes through 43FDD3:
83 decoded instructions covering 271 code bytes, one alignment byte
and a five-entry dispatch table. There are nine INT3 bytes before and
twelve after the extent. The complete PE raw absolute-pointer scan
and text REL32 candidate scan found no external entry or interior
references. Authorship and original naming remain indeterminate.
UpdateTitleOpeningPage recovers the real slot 99/106 creation, vertical
animation file/ID, selection reset, opening delay, combined input
mask, ordered event/sound/state sequence and delayed return to page 1.
State 3 is a no-op. The independently maintained owner is deliberately
not attached to the main dispatcher without caller evidence.

Fresh selected cold produces a complete 280-byte primary contribution
vs native 292; all thirteen external occurrences and six local fields
are accounted for in the full diagnostic. Strict size comparison
rejects the candidate; no exact credit. No explicit alignment or
embedded instruction bytes were added.

The opening-state focused VC9 i386 real-CRT fixture passes all five
states, existing-root creation suppression, signed selection clamp,
opening/exit thresholds, input gating and the actual event/timer/slot
helpers. Allocation, audio and VM interpretation are observation
boundaries; there is no original-game runtime claim.
The already accepted SkipTitleMusicCommentLine owner 449D80/59
remains strictly exact after a fresh selected primary build with
the actual music-room caller, real warning data and independent
cursor inputs. This strengthens the existing match without adding
exact-function credit.

## Main-menu control-flow refinement

The main title page 43FDE0/5092 now preserves the native shared
cancel-to-exit and confirm exit sound/state tail, instead of compiling
two extra external calls. The four following-row passes advance the
native script index (starting at selected-row offset +12, with the
paired script at index -8). Selected incremental comparisons gave
5356 bytes for the shared exit alone, 5364 for the script-index loops
alone, and 5328 for their combination, down from 5392. An independent
clamp-branch trial regressed to 5428 and was not retained.
The final maintained source was rebuilt and linked: 130/130 external
candidate occurrences mapped versus 132 native, 24 local fields, no
extra external roles. Remaining occurrence gaps are one repeat-input
read and one difficulty-cell reload. The real-CRT main page examples
pass again. No cold receipt or exact credit.

## Exact title drawing dispatcher

DrawTitleScene at 43FC00/140 is now strict exact. A reduced actual
initializer/drawing graph preserves the five real drawing owners and
real name-entry constants. Independently compiling the score drawing
TU restores the native stack argument at +2Bh; independently compiling
the stage drawing TU restores the stack argument at +5Bh. The replay
drawing owner retains its genuine private EDI receiver in LTCG.
No source instruction changes, explicit padding or fake interfaces
are required. A fresh selected primary cold build binds all five
external calls, the local table reference and eight local dispatch
destinations at the native offsets, with zero differences over all
140 bytes. Separate score/stage page owners retain their existing
frontiers; this is not acceptance of the complete drawing graph.

## Real stage and score drawing data

TitleDrawingData.cpp now owns the complete ten-entry stage-name table
and six format strings shared by practice and score-history drawing.
Every linked string and each of the ten pointed-to stage labels were
compared with the locked target, including trailing spaces and NULs.
The reduced accepted drawing dispatcher context includes these real
definitions and its fresh selected cold comparison still matches all
140 bytes and fourteen linked fields.

A real-CRT test links the actual practice and score drawing owners
and the actual ASCII text queue and format provider. It exercises six
stage rows, distinct primary/secondary record selection, locked and
unlocked colors, confirmation blink, pre-opening suppression, ten
score rows and three trailing statistics, page suppression and style
restoration. All cases pass. No GPU rendering or original-game
runtime equivalence is claimed.

A reduced experimental practice-drawing graph with the actual
normal-COFF dispatcher caller, actual formatter and real drawing
data yields 411/native411 bytes. The remaining non-address differences
are the two SIB operand encodings at +139/+258; each corresponds to
the transposed pair of primary/secondary global load instructions.
Flat and nested pair index expressions retain these differences,
while treating the cells as separate globals produces 406 bytes
and regresses the layout. The original source is retained; no exact
credit for the practice drawing owner.

## Real replay drawing data and text requests

TitleReplayDrawingData.cpp owns the six player labels, ten difficulty
labels, ten replay-stage labels, four replay format pointers, three
editor formats, stage value format and user filename scratch cell.
All pointer targets and public strings were checked against the
locked target. The actual drawing dispatcher and reduced replay-list
context now use the real data; the fresh selected dispatcher cold
build remains exact at 140 bytes with all fourteen fields. The
historical shared name-drawing primary context is unchanged.

The focused real-CRT replay drawing fixture exercises the maintained
replay-list and replay-name drawing sources and real ASCII queue:
normal/user slots, missing slots, actual metadata and next-stage
values, opening interpolation, selected row colors, 91 editor cells,
cursor position, and style reset. The test passes. It does not run
the original executable or GPU rendering.

The reduced replay-list candidate with actual data and normal-COFF
score/stage providers is 1215/native1180. Explicit slot-pointer
induction retains 1215; cursor byte-offset induction yields 1216;
the combined trial was interrupted during linking. None was retained.
The reduced score-drawing trials restore a public stack receiver but
produce 674/696/696 bytes vs native673 with a different frame layout.
The original drawing bodies remain unchanged. No new exact credit.

## Main-menu actual creation graph and field access

The selected main-menu producer now retains the real LTCG interpreter
and actual related/inherited creation, reset, pool, publication and
binding owners, instead of the previous normal-COFF interpreter
and declaration-only factory dependencies. With the existing source
this changes 5328 to 5324 bytes. SignalAndExecuteAnimationEvent
retains the recovered 129-byte shape in this graph.

Direct access to the title object's selection member instead of
keeping a second reference alias, together with capture of the
difficulty before its normal-game clamp, reduces the complete main
page candidate to 5192/native5092. A registry-first lookup variant
alone yielded 5296; combined with direct selection it regressed to
5212. A first-row do/while trial yielded 5332 with two extra Notify
calls. Those alternatives were not retained. Fresh primary
compilation and selected incremental link using compatible real
support objects confirm all 130 external candidate occurrences
mapped versus 132 native, no extra external roles, and 24 local
fields. Two occurrence gaps remain: repeat input and difficulty
write/reload. The real-CRT main page examples pass. That incremental
checkpoint does not earn exact credit.

## Main-menu repeat reads and difficulty publication

The cold actual creation graph confirms the 5,192/5,092-byte baseline,
missing one directional repeat operand and one actor-difficulty store.
The up and down paths test pressed and repeat independently; retain a
live upward repeat sample instead of reusing the later direction's word.
When the normal/practice difficulty is clamped, publish it before
`SelectMenuItem` and publish the captured value again after the call, as
at `0044108B` and `0044109A`. Do not add a post-call global read.

The selected cold owner is **5,204/5,092** bytes with all 156 decoded field
roles (132 external and 24 local), and no missing or surplus roles. Its
field offsets and bytes still differ. A down-only qualified repeat instead
loses one pressed operand; qualifying confirmation restored both roles at
5,200 bytes but did not model the missing directional read directly. A
qualified low-byte up sample retains the roles without reducing the
extent. The opening and interactive table intervals remain 2,397/2,289
and 1,770/1,720; the Extra setup still merges three native return paths.
At the two opening creates, native reuses its incoming scene-argument home
for both IDs. The candidate uses that home once, allocates a second slot
with its entry `PUSH ECX`, and reads the returned address instead of the
result home. Recover that real factory linkage before tuning the row loops.

The focused VC9/CRT examples pass with a repeat-only navigation step and
normal/practice difficulty clamp coverage. The affected page setter and
selection push/pop exact units cold-replay without differences. No exact
credit is recorded for the large owner.

After restoring all four scene publishers, the selected cold title owner
stays at 5,204/5,092 bytes with the same 156 field roles. Explicit Extra
selection returns improve that interval from 97/126 to 110/126 but leave
one native return folded, increase the whole body to 5,216, and do not
change the opening or interactive sizes. Qualifying the empty-count store
gives the same result. Neither control is selected.

## Read the two opening IDs from their result objects

Name the horizontal and vertical `AnimationVmId` results before publishing
them. Both stores now use the stack results rather than dereferencing the
creator's returned pointer. In the cold actual creation graph the owner
remains 5,204/5,092 bytes with all 156 decoded roles. The role-bound diagnostic
goes from 4,879 to 4,876 differing positions; the strict comparator still
rejects the contribution extent. The horizontal result reuses the incoming
argument home, but the vertical result still uses the extra local slot.
Reusing one named variable caused VC9 to dereference the second call's return
pointer again; qualifying that variable also added a copy and grew the owner.

At `004615A0` the native creator takes layer in EAX, position in ECX, and
file/result/script/flags on the stack, and returns with `RET 10h`. The
selected free-function graph has EAX and ECX reversed and swaps the file and
result slots. A diagnostic file-member creation body with position before
layer recovered both registers and the four stack argument roles in the
actual title graph. The creator remained 363/369 bytes and the caller still
used separate result homes and measured 5,204/5,092. No signature or shared
provider recipe change is selected by this control.

The real VC9/CRT fixture now checks missing, stale and live vertical IDs
against the two registry heads, with a distinct horizontal root each time.

## Join the inlined main-menu registry walks at the found node

Reject ID zero before walking either list. Keep the matching node from the
first list, try the second only on a miss, and obtain the VM through the
common result. This replaces two early returns from the inlined walk; the
call sites that use the separate registry lookup owner are unchanged.

The cold actual creation graph is **5,016/5,092** (was 5,204), with all 156
roles. The opening interval moved from 2,397 to **2,282/2,289** bytes. The
sum of external field offset deviations, paired by role and occurrence,
fell from 10,378 to 4,094. The role-bound byte diagnostic has 4,788 differing
positions. None of these measurements substitutes for the strict comparator,
which still rejects the extent. The two creation calls still do not share
one result home, and the nested interactive dispatch layout remains open.

Walking to a node with the same loop but keeping the positive outer ID test
undershot at 4,984 bytes and made the opening interval 2,249. Separate
found-VM exits compiled to the original extent. Using different spellings of
the same walk for different occurrences was not selected.

The real VC9/CRT fixture drives the late opening update after moving the
horizontal root behind an unrelated entry in the second list. It verifies
the first-list miss, the eventual root notification and both related row
updates. The page setter, selection push/pop and four publishers all
cold-replay with zero differences.

### Check the slot creator against the file-member ABI

The actual main-page graph produces the shared slot helper at `0043EFA0`
with the native EDI scene and ESI slot inputs and plain `RET`, but gives
35/37 bytes. The remaining discrepancy is before the factory call. Routing
the opening calls and the slot helper through the diagnostic file-member
creator gives 37/37 bytes and zero role-bound differences in the slot
helper, including its sole `REL32` at +21 to the actual creator body. The
large caller stays at 5,016/5,092 with all 156 roles.

A second retained-provider control makes the slot helper the primary
object, using the freshly built publisher graph's remaining providers.
It passes the comparator's complete owner and field replay after binding
+21 to the member body, not the convenience wrapper. It is still a warm
control, not a selected cold receipt or an accepted slot match. The member's
ABI is context-sensitive: the actor dispatcher still stacks the layer in
its member control, so the title result does not establish a product-wide
factory ABI.

Splitting the binders in a control (regular as normal COFF, positioned
as LTCG) recovers the regular binder's ECX file and stacked VM/script
inputs. Initializing the returned ID only via the publisher choices
removes the preliminary zero store. Together these give a 367/369-byte
general creator with all 18 fields; the role-bound diagnostic falls from
282 to 110 differing positions, and the slot helper still compares with
zero differences. The positioned binder register and publication/return
layout still diverge. This control does not select a default ID
constructor or a binder partition for the maintained graph.

### Match the slot helper through the actual factory body

`CreateTitleAnimationSlot` and the two main-menu roots call the file member
`SceneAnimationFileView::CreateVmId`. Its implementation is the existing
general creator body; the free function forwards for callers not yet
migrated. This is a source projection of the native inputs, not a claim
about the original class declaration. The slot helper passes its slot as
script, layer 23, null position, and flags zero, then writes the returned
ID into the indexed title bank.

The selected cold `create-title-animation-slot` graph retains the real
main-page caller and the actual allocation/publication/binding graph. The
complete 37-byte primary contribution at `0043EFA0` and its sole linked
field at +21 compare with zero differences. The callee resolves to the
363-byte member implementation, not the 22-byte free-function adapter
or an anchor. EDI/ESI inputs and the plain return are verified in this
graph. The focused main-page VC9/CRT fixture passes with the typed entry,
including returned ID publication and missing, stale and live secondary
roots. The cold main-page owner remains 5,016/5,092 with all 156 roles;
both opening `REL32` roles now name the member. Its strict extent check
still rejects. The general factory's independent cold title context
reproduces 363/369 with all 18 roles; legacy recipes that still call the
adapter have not recovered that private linkage. The seven affected title
fixtures and the scoped cold replay of nine accepted caller/provider
units passed after the member migration.

### Restore the practice and Extra selection publication order

At `0043FE2C`, the state-0 practice path stores the restored choice before
clearing bit `0x10`. The shared selection helper previously let VC9 clear
that bit first. Keep the choice tests and the two ordered stores in the
main-page path. In Extra's delayed transition at `00441002`, save the
old actor difficulty before publishing the two difficulty globals, then
handle zero, positive and negative counts. The negative arm decrements
as a 32-bit word, including wrap at the signed minimum.

The cold actual main-page graph gives **5,044/5,092**, all 156 roles,
and a **2,290/2,289** opening. Strict extent comparison still rejects. Role offset deviation drops
from 4,094 to 1,901; the role-bound diagnostic reports 2,923 differences
instead of 4,788. VC9 still merges the positive and zero Extra exits,
and the opening vertical ID still needs a separate result home. The
real-CRT title fixture passes five Extra count cases, the complete
selection snapshot, both difficulty publications and the existing
practice and main-menu routes. All ten affected accepted units passed
cold replay: the page setter and selection stack pair, the four
publishers, both binders and the actual slot creator.

Reusing the named result object or assigning just its value leaves both
opening result homes. A placement construction control introduced CRT
exception/security references absent from the native owner. An explicit
post-tested related lookup preserves all roles but moves the opening
farther from the native intervals. Do not select these controls.

### Restore the cancel-row branch and the selection call boundary

The back action at `00440A23` reads the live row count after queuing sound
9. A nonzero count at or below row 7 uses `count - 1`; an empty or larger
count selects row 7 directly. Publish the choice on its branch before
signaling the root; this is not a call to the general selector.
The separate route for a current choice of 7 still exits without doing
this assignment. The candidate now has the native count test, compare,
decrement, and store, and retains the two nearby related-VM continuations.
Its zero and above-limit branches still share the row-7 store.

In delayed Normal/Practice, compile the real `SelectMenuItem` as the same
normal-COFF provider used by its accepted unit. The caller now retains
its captured difficulty in EDI across the call, passes the native ECX/EDX
arguments, and publishes the preserved value after the call. A private LTCG
build produced the same provider bytes but let this caller keep the value
in volatile ECX. This is evidence for a call boundary in this context, not
a claim about the original overall TU partition.

The full cold main-page graph remains **5,044/5,092** with all 156 roles
and the **2,290/2,289** opening. Role offset deviation falls from 1,901 to
1,744 and role-bound differences from 2,923 to 2,870. The two post-cancel
root call fields move from 27 bytes early to 10 bytes early. The bound
selector is **33/33** with no differing bytes. The title contribution still fails
the strict extent check; the opening result homes and Extra's combined
exits are unchanged. The VC9/CRT fixture checks all five cancel cases:
zero, one, count equal to the Exit row, count above it, and a negative
count. It observes the selected row, root event, sound, and retained state.
The cold title image leaves the slot helper and its actual file-member
provider unchanged. A separate retained-object factory replay also keeps
its complete 369-byte owner and all 18 fields unchanged. All eleven
scoped cold replays pass: the selector, page setter, selection push/pop,
four publishers, two binders, and slot creator.

The zero-first cancel branches lower role offset deviation to 1,720 but
reorder the zero store and shift the earlier lookup continuations. That
control has 30 more role-bound differing positions than the selected
variant. Combining the cancel change with a shared practice assignment
reaches 5,052 bytes, but also has more differing positions. Retaining VM
locals in both inlined registry walks moved the opening farther from native.
Restricting that control to the late cancel rows leaves the opening unchanged
but worsens the field offsets. Splitting the related-script predicate also
worsens the opening. No registry or practice-path change is selected.

## The options highlight is exact

`HighlightTitleOptions` (`00441530`) now replays all **4,476** bytes and 61
linked fields with zero differences. The earlier 4,883-byte result came from
one helper form, repeated at every inlined lookup:

- The ID lookup returns early (`if (!id) return 0;`) instead of wrapping both
  list walks in `if (id)`. The wrapped form duplicated every found-node exit
  and grew each of the lookups.
- The hidden-row branch is `current < 1`; native reuses the flags of the
  preceding `current > 1` compare.
- The non-inline lookup receives the stored root ID by reference cast, which
  keeps the native `ECX` load.

The general rule is recorded in the knowledge base.

```bash
scripts/repo-python scripts/build-match-unit.py --unit highlight-title-options
scripts/repo-python scripts/compare-linked-function.py --unit highlight-title-options
scripts/repo-python scripts/test-title-options-page.py
```

## The options apply owner is exact

`ApplyTitleOptions` (`004426B0`) now replays all **3,836** bytes with zero
differences. The source changes each follow a native listing shape:

- The effect-volume branch computes the gain first; mute is the `else`.
- The volume display resolves a related script's **ID** directly from the
  related-node walk. Returning a pointer and then testing it added one null
  check per digit and per visibility call.
- Visibility and the final flag store go through `unsigned int &` of the
  flags word, which gives the native `add eax,47Ch` form and keeps the mask
  constants as immediates.
- The sprite binder takes its register arguments only when the animation
  interpreter support object is compiled with LTCG like its callers. The unit
  therefore has its own output directory.

```bash
scripts/repo-python scripts/build-match-unit.py --unit apply-title-options
scripts/repo-python scripts/compare-linked-function.py --unit apply-title-options
```

### Alias-visible globals and the shared factory temporary

The main page stores the clamped Extra difficulty with ordinary assignments.
The earlier `volatile` cast added a second stack home for the two animation
factory results; without it both share the incoming argument slot, as native
does. The link context takes the addresses of the input state, resource flags
and both difficulty globals, as other owners do in the shipping program.
That keeps their loads ordered against scene-relative accesses and removes
the cached input repeat byte. The candidate is 5,076/5,092 bytes with 1,384
aligned instructions. Open: the `EBX`/`ESI`/`EDI` saves stay ahead of the
state switch instead of after the range check, and the delayed difficulty
value stays in `ECX` across the selection call where native uses `EDI`. The
earlier normal-COFF selector no longer applies with the confirmed
`__stdcall` selection signature.

## Exact character page and the factory convention, 2026-12-24

`UpdateTitleState6` (4452D0, 1,892 bytes) replays with zero differences.

- The unit must link the whole animation object graph (relations, VM, pool,
  publishing, script binding, execution). With only the factory linked, LTCG
  passed the factory position in EDI; the target passes it in ECX. The caller
  then swaps the registers that hold the constants 0 and 1. Other title pages
  that link only `SceneAnimationFactory.cpp` are likely to have the same defect.
- The factory wrapper is inlined, so the linked field names `CreateVmId`.
- `SignalAndExecuteAnimationEvent` needs a caller with a varying event, or the
  constant 3 is propagated into it and the callers stop loading EBX.
- Up and down navigation is one `bool` helper, and the confirm case rereads the
  selection and then copies the global: `g_TitleSavedCharacterIndex =
  g_SessionHostPrimarySelection`.

## Exact history page, 2026-12-24

`UpdateTitleState10` (4470C0, 2,656 bytes) replays with zero differences.

- It links the animation object graph plus `probes/title-program-context.cpp`,
  which stands for the other users of the shared services and globals. Without
  them `SetConfigurationMenuPage(menu, 1)` had its constant folded into the
  callee and the input state was cached across calls.
- `RefreshTitleCardPage` keeps its declared `__fastcall` register only when its
  address is taken in the history probe.
- The keyboard mapping in the unlock check is written in letter order. The
  target's swapped G/F, J/I, M/L... stores are the scheduler's doing; source
  written in the target's store order is swapped back into letter order.
- The confirm loop indexes `ids[row]`; a second induction pointer in the source
  changes the order of the two initializations.
