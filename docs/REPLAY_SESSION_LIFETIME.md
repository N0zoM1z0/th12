# Replay session and input lifetime

The verified Japanese 1.00b target was reviewed with local read-only Ghidra and
locked Capstone. Source now supplies the replay destructor used by both the
five-owner dispatcher and the title's 100 replay slots. Reconstructed names
are physical source views; original nominal types, authorship, production TU
partition and the complete recording/playback implementation remain unknown.

The complete input-channel helper (93 bytes), cursor constructor (51) and
cursor destructor (37) now match cold with current primary PE/MAP/PDB ownership
and exhaustive zero-difference linked-field replay. Session destruction now also matches strictly in the selected title
replay-save context documented below.

| Complete native owner | Bytes | Linked fields | Current result |
| --- | ---: | ---: | --- |
| Session destructor `0043B450` | 429 | 38 | Exact |
| Channel cleanup `0043CCD0` | 93 | 1 | Exact |
| Cursor constructor `0043CD40` | 51 | 0 | Exact |
| Cursor destructor `0043CD80` | 37 | 0 | Exact |

## Complete owners and layout

The reviewed owners are session destruction `0043B450..0043B5FC` (429 bytes),
input-channel cleanup `0043CCD0..0043CD2C` (93), cursor construction
`0043CD40..0043CD72` (51), and cursor destruction `0043CD80..0043CDA4` (37).
Every instruction is reachable, terminal returns and adjacent bytes were
checked, and no external interior entry was found. The cursor owners fill
prior inventory gaps; their constructor/destructor callback references occur
in the session factories and the destructor's vector cleanup.

Factories at 43B600 and 43B6F0 allocate 0x2E0 bytes, construct eight cursors at
+A8 with stride 0x24, then clear the whole object. The inline source fixture
constructor preserves that observed member-construction/full-clear form; it
does not reconstruct or claim exactness for either complete factory.

| Offset | Physical member |
| --- | --- |
| 08 / 0C | Update / draw chain elements |
| 18 / 1C | Metadata / payload allocations |
| 20 | Eight independently owned buffer pointers |
| 40 | Eight 12-byte intrusive channel heads |
| A4 | Input chunk count |
| A8 | Eight 0x24-byte cursor objects |
| 1D4 | Auxiliary chain element |

Allocation owner43CBB0 now has complete source with the recovered18B0 input
layout:900 six-byte records, recordEnd1518, byte storage151C and cursor18A0,
then the final12-byte link18A4. Record83 and byte-sample37 appends are exact;
allocation retains nine scheduling differences. See
[preparation and input ownership](REPLAY_SESSION_PREPARATION.md). The small
real-CRT lifetime driver is rerun for this shared-header change, rather than
rebuilding historical source cohorts. Playback now identifies cursor0/4 and8/C
as start/current record and sample pointers. Construction clears the object,
copies each start pointer to its current pointer and establishes link18 as
self/null/null. The historical frame/offset identifiers remain physical aliases
in the lifetime declaration; see [typed playback](REPLAY_INPUT_PLAYBACK.md).

Channel heads are POD links. Chunks and cursors own links with automatic
unlinking destructors. Giving the channel heads that same destructor would
add eight native-absent cleanup operations and change surviving empty nodes.

## Destruction protocol

Session destruction unconditionally calls scalar operator delete on metadata,
without clearing its member, then calls the channel helper for indices 0..7.
It deletes payload and clears its member, then deletes and clears each of the
eight buffers in ascending order. Null allocations still reach operator
delete; these are not conditional C++ delete expressions.

The channel helper saves each next link **before** deleting its current
value. Chunk member destruction reconnects next/previous neighbors and clears
its own two link pointers before allocation release. A node with a null value
survives and traversal continues. The helper neither forcibly resets the head
nor changes chunk count; callers supply a valid channel index.

Next the owner processes update, auxiliary, then draw chain elements. Each
nonnull branch captures its current manager before entering critical section
zero, invokes actual chain removal, and independently retests runtime flag
8000 before leaving and decrementing byte depth. A callback can replace the
next element, manager or flag; source retains these fresh reads.

The tail clears global 004B4518 only when it still equals this allocation.
C++ then destroys all eight cursor members in reverse order through the native
vector-destructor iterator contract. Each cursor unlinks itself without
freeing its value. The owner does not release its own allocation; its calling
C++ delete expression handles that captured allocation separately.

## Candidate compiler context

The session primary uses VC9 RTM `/O2 /Ob1 /Gy /MT /EHs /GL`. Title,
dispatcher and outer-shutdown caller contexts also use `/EHs`, while their
actual worker and worker-lifetime support TUs retain `/EHsc`; the title's
worker-constructor support retains `/Ob2`. Input/cursor, ending and worker
primary contexts retain `/EHsc`. The explicit per-TU recipes are authoritative.
These are bounded candidate contexts, not recovered original production flags
or TU partition.

Uniform `/EHsc` lets LTCG remove the replay exception frame and emit a 370-byte
owner with an EAX receiver. Separating helper source alone does not restore the
frame. Overriding only replay support with `/EHs` is also insufficient in the
title context: it still calls replay through EAX and grows to 441 bytes.
Uniform `/EHs` restores the native replay stack receiver/RET4 but makes the
worker stop potentially throwing and leaves an extra eight-byte exception-state
store in the 448-byte title destructor. Keeping worker support on its prior
`/EHsc` profile removes that extra store: title returns to its complete 440-byte
extent and original two operand differences, with its three exact owners
unchanged. No explicit fake ABI declaration is used to pin the replay receiver.

The cursor member destructor naturally invokes its owned link destructor.
Clearing both link pointers uses an ordinary chained assignment; the complete
native comparisons still include both resulting store instructions. No
register declarations, artificial return values or padding are introduced.

The complete session comparison resolves all 38 fields and finds only bytes
80/82 and 103/104 different: candidate loads/pushes payload through ECX and
buffer values through EDX, while native uses EAX for both. Size equality and
these near matches grant no exact credit. Existing eight affected exact owners
retain zero differences after linking actual replay source. The title destructor
still has its two exit-ID operand differences, the dispatcher remains 139/141,
and the outer full-extent diagnostic still differs only in its first 12 bytes.

The cursor member destructor naturally invokes its owned link destructor.
Clearing both link pointers uses an ordinary chained assignment; the complete
native comparisons still include both resulting store instructions. No
register declarations, artificial return values or padding are introduced.

## Validation and limits

`scripts/test-replay-session-lifetime.py` builds actual maintained lifetime and
chain sources into an owned VC9 i386 executable with the real CRT. Bounded
critical-section callbacks exercise manager snapshots, fresh later fields,
independent lock-flag retests, conditional global clearing, all eight buffers,
channels zero/seven, a surviving null-value node, preserved chunk count,
placement-construction guards and automatic cursor-array unlinking. The title
and dispatcher drivers also use actual replay destruction now. The dispatcher now also uses actual gameplay/ASCII lifetime. Secondary-session
cleanup, startup/recording services and external APIs use explicit fixtures.

Diagnostic address-anchor PEs are never executed. These source examples do
not establish original/reconstructed game runtime equivalence. Full native
product ownership, original build context and the remaining replay methods
are open. Current recipes, cold complete comparison results and exact ledger
entries govern codegen acceptance independently of these semantic findings.

## December 11 selected destructor closure

The longstanding complete 429-byte owner with four non-address
operand differences now matches strictly. The smaller actual
title replay-save caller graph uses the real input lifetime and
chain-removal providers with the pinned /EHs profile. It first
reproduced the four differences at offsets 80, 82, 103 and 104.
Ordinary local capture of the payload and each channel buffer
before scalar operator delete retains EAX for both loads/pushes.
The ownership order, unconditional null deletion and subsequent
member clearing remain unchanged. Shared release-cell and pointer
traversal trials did not improve the four bytes.

Fresh selected primary cold compilation and strict PE/MAP/PDB
comparison pass the complete 429-byte owner, all 38 linked fields
(including the source-owned EH handler) and zero differences.
This adds canonical exact credit for the destructor, not for
unresolved transitive game boundaries. No assembly or padding.
The historical wider caller graphs are not all cold-replayed.
