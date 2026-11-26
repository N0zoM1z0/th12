# Runtime session lifetime

The original Japanese 1.00b owner at `422290` is now maintained as
`DestroyRuntimeSession` in `RuntimeSessionLifetime.cpp`. This closes source
presence for the last declared top-level cleanup in the five-owner dispatcher.
It does not close the lower subsystems or produce a runnable game. The existing
name `SecondaryDialogueSessionView` is provisional: the reviewed factory at
`422700` allocates `78h`, and this destructor uses chain pointers at `8`/`C`.
The earlier flag query through `self+8` follows the update chain, not a proven
separate dialogue-state object. Nominal identity and origin remain unknown.

The subsequent [actor-file checkpoint](SESSION_ACTOR_FILES.md) replaces4096D0
with its actual owner and2001 automatic VM-bearing record lifetimes, plus
startup/reset/factory/release sources. The session calls that real C++ destructor
and frees its captured allocation. The remaining lower-boundary table is
historical for this entry as well as the other later checkpoints.

The subsequent [retained-pool checkpoint](SESSION_RETAINED_POOL.md) also replaces
425A00 with an actual paired-VM record array and typed destructor. The retention
branch keeps its exact raw clear; the current source driver exercises both
deletion and retention with complete pool allocations. Five lower cleanup
services remained open at that checkpoint. The subsequent
[lower-cleanup checkpoint](SESSION_LOWER_CLEANUP.md) now sources all five, plus
settings adjustment422D70/90. List231, three-chain267 and file193 are exact;
the two VM owners and settings helper retain complete nonexact comparisons.
The integrated session is now1140/1135 with all116 candidate fields bound.

The later [child-lifetime reconstruction](SESSION_CHILD_LIFETIMES.md) implements
distortion cleanup, the25-replay owner and retention preparation. Their earlier
boundary table below is historical for those three entries; nine other service
bodies remained open at that checkpoint. Its integrated session candidate was
1139/1135 with
all116 candidate fields source-bound, after adding actual child bodies. Earlier
1138-byte results describe the prior context.

The later [host/references review](SESSION_HOST_LIFETIMES.md) provides actual
host and references destructors, leaving seven top-level lower cleanup services
open. Field6CE4 is now identified as a retained-file pointer. Earlier candidate
sizes below belong to their named historical contexts; recent handoff/ledgers
and frozen reports govern current comparison results.

## Reviewed owners and comparison

| Source owner | Native address / complete bytes | Native linked fields |
| --- | --- | --- |
| Session cleanup | `422290` / 1135 | 116 |
| Transition overlay | `411B80` / 88 | 2 |
| Stop session sound effects | `423020` / 77 | 3 |
| Register continue | `4230A0` / 26 | 0 |

Read-only target-attested Ghidra review and full Capstone decoding cover the
owners, reachable exits and adjacent boundaries. Session cleanup has 308
reachable instructions. These are maintained views of observed behavior;
boundary review does not establish original authorship. The target has no base
relocation directory: native absolute-address fields were reviewed from decoded
operands, including the sound-record end pointer. Numeric member offsets and
the large `memset` length are not image pointers.

Cold complete PE/MAP/PDB comparison accepts continue26 and sound-stop77 with
zero differences and all three linked fields. Overlay is 83/88: its two fields
are inventoried, but the actual VM factory currently chooses file in EAX and
a different hidden-result/stack layout; native uses layer in EAX and position
in ECX. Full session cleanup is 1138/1135; all 116 candidate fields bind to
reviewed symbols, but size, private lower receivers, branch layout and register
allocation remain nonexact. Neither frontier receives exact credit. Adding actual sound queue source also changes the outer shutdown candidate
from the earlier 431-byte context to 439/431: its receiver becomes stack-passed
and queue-call placement changes. All 35 fields remain source-bound. It stays
nonexact. The source-bound field inventory does not relax the canonical size/offset guards.

## Exit modes and resource retention

Cleanup first saves replay recording, ignoring its return value, restores the
animation time scale to 1, clears resource bits 0/1 and resets cells `4B450C`
and `4B4508`. The mode is at main-runtime offset `558h`.

| Entry mode | Action after showing the transition overlay |
| --- | --- |
| 10, 11 | Set resource bit 0 only if next/current Stage variants agree |
| 12 | Set resource bit 1, selecting retention |
| 4, 16 | No additional resource bit |
| 14 | If variants differ, register a continue and set bit 3; always set bit 0 |
| Other | No overlay |

Every overlay path reloads mode afterwards. Variant comparisons also read the
current cells after that callback. Without bit 1, replay is deleted unless the
reloaded mode is 15 or 16. Primary Stage, secondary Stage and the eight following
owners are then destroyed in native order. Each cleanup frees its captured
allocation, even if the cleanup publishes a replacement. Later owner cells are
read only when their turn arrives.

With bit 1, cleanup calls `41DBC0`, deletes secondary Stage, then reloads primary
Stage into the secondary cell. It resumes update/draw chain pointers at `8`/`C`
for owners in `4B4510` and `4B43C8`; replay resumes auxiliary `1D4` and draw `C`,
leaving its update chain alone. Resuming clears only chain flag 2. These owner
pointers are dereferenced unconditionally, as in the target. The pool in
`4B44F0` has its range `[14, 666FD4)` cleared, then words `666FD8` and `666FE0`
zeroed. The intervening words survive. This is an observed prefix, not a claim
about the full allocation or original record type.

Resource bits 0/3 select actual secondary-master precleanup; otherwise the
master is conditionally destroyed and its captured allocation freed. Three more
owner cells follow. Session update/draw removal captures the chain manager
before entering its critical section, reloads the draw pointer after update
removal, and independently retests the lock flag before leaving. The session
global is cleared after both removals.

## Overlay, audio and final status

The overlay helper captures the ASCII owner, reuses a nonzero VM ID at `18FBC`,
and otherwise creates script `12h`, layer `17h`, flags 0 from its file at `18FB4`.
Position is `(480,392,0)` for this caller. Publication writes the captured ASCII
owner even if the factory replaces its global. Both fields remain primitive
words/pointers, so naming them does not add member construction.

Only when `(resourceFlags & 22h) == 0`, cleanup enqueues command 4 if main-runtime
byte `200h` contains bit `10h`, otherwise command 3; value is 0 and text is
`"dummy"`. Sound stopping runs even when queue submission is skipped.

The stop helper writes only effect-queue `ids[0] = -1`, then visits exactly 60
24-byte runtime records beginning at queue offset `1988h`. It clears each
`wasPlaying` before testing the buffer, ignores `GetStatus`'s HRESULT, retains
status bit 0, and reloads the record's buffer for `Stop`. A callback replacement
therefore receives the stop. No new null guard or HRESULT recovery is invented.

After audio callbacks, cleanup freshly reads resource bit 0 to write main-runtime
color `9C0h`: 0 when set, otherwise `FF000000h`. The new partial projection reaches
this offset without claiming the old `MainRuntimeView` is a complete allocation.
Tests use larger aliased backing. Cell `4CE55C` is a status word: ending cleanup
writes 0 and session cleanup writes 1. The prior pointer declaration is corrected
to `unsigned int`; no pointer ownership follows from it.

The continue helper increments the signed 32-bit count at `settings+84h` and clamps values
at least 10 to 9. It does not clamp negative counts to zero. The settings view
projects existing storage at `4B0C40`, not another independent global allocation.

## Lower boundaries and compiler context

Actual Stage, replay, master, ASCII, animation factory, sound queue and their
maintained dependencies participate in linked contexts. Private calling
conventions must come from real body/caller context. All twelve cleanup/retention
services in the table now have maintained source.
The five final lower owners are documented in
[lower session cleanup](SESSION_LOWER_CLEANUP.md). Its settings helper still
depends on the unreconstructed event dispatcher420F90; the list element
release remains a real virtual call. No dummy register arguments or fake ABI
declarations are supplied.

| Global cell / operation | Native callee | Observed receiver |
| --- | --- | --- |
| `4B4510` | `431ED0` | EAX |
| `4B43E4` | `41DC50` | stack |
| `4B4514` | `436270` | stack |
| `4B43C8` | `4096D0` | stack |
| `4B44F0` | `425A00` | stack |
| `4B44F4` | `4280D0` | EBX |
| `4B4524` | `43DC30` | stack |
| `4B4534` | `44A120` | EBX |
| Retention preparation | `41DBC0` | none |
| `4B43D4` | `40FA30` | EAX |
| `4B43C4` | `406930` | stack |
| `4B43CC` | `40D9C0` | EAX |

The factory context includes an existing genuinely dynamic alternate-row probe
so the real VM factory retains all five logical inputs. The real sound queue
body and its dynamic probe supply its private receiver/text convention. These
are diagnostic entry contexts, not invented production reachability. Master
precleanup remains a normal-COFF support provider as in its existing recipe.
Original TU partition, flags and link order remain open.

The session/helper, dispatcher and outer-shutdown producers link the actual
session body and its maintained dependencies. Independently reviewed exact
owner contexts for ending, worker, title, replay, ASCII and gameplay retain
their prior dependency boundaries and are cold-rebuilt after the header/type
changes. Adding the entire new graph to the ending producer changed its private
EBX receiver to a stack receiver and grew parent cleanup from 405 to 413 bytes;
child cleanup remained exact178. That integrated diagnostic receives no exact
credit and is retained with its compact receipt/report. The controlled-context
cold comparison restores complete parent405/child178 with all 40 fields and
zero differences. This comparison is separate from full product closure; an
exact owner does not promise the same bytes under an arbitrary larger LTCG graph.

## Verification and next work

`scripts/test-runtime-session-lifetime.py` builds an owned real-CRT VC9 i386
executable with actual session/helpers, Stage, replay, master, VM, document and
chain sources. Recording, overlay allocation, queue submission and host event
dispatch remain explicit fixtures. It checks captured allocation release,
later owner publication, manager/draw replacement, buffer replacement after a
failed status call, mode/variant reload, overlay publication, retention range
and chain-bit boundaries, continue saturation and late color selection. The
older dispatcher driver retains its explicit session-boundary fixture; this
new driver exercises the actual session body. Neither executes an anchor PE
or establishes original/reconstructed game equivalence.

Final replay covers all 25 selected complete owners across the affected
contexts: the two new helpers and all 17 earlier exact owners have zero
differences. Title destruction remains 440/440 with differences at 358/363;
replay destruction remains 429/429 with differences at 80/82/103/104. Session,
overlay and both caller frontiers retain their complete-size rejection. Both
source/CRT drivers and lightweight public CI pass. The final receipt audit
finds every configured family current, without missing or stale inputs.
Superseded support objects and reproducible fixture executables were removed;
all configured current native comparison members and receipts remain together.

Evidence remains under `.analysis/runtime-session-lifetime/`: native review,
full candidate decoding, current receipt-bound comparisons and source-test logs.
Continue with actual lower owner bodies and genuine caller/TU evidence for their
private receivers. Preserve the documented unguarded paths and replay-save
failure behavior when reconstructing them.

A bounded read-only follow-up reviewed three lower bodies to make the next work
concrete. Owner cleanup `431ED0/216` removes update/draw chains, deletes exactly
25 replay pointers starting at `204h`, then unconditionally clears `4B4510`.
Retention preparation `41DBC0/129` loads `4B43E4` without a guard, destroys its
captured child at `6D30` through private-ESI `41CD90`, frees that captured child
and clears the field. Unless resource bits 0/3 are set, it releases renderer
slot `4B512C`, clears retained-file pointer `6CE4`, frees `6D34` if nonzero and clears that
pointer again unconditionally. Distortion cleanup `40D9C0/215` releases IDs at
`14`/`18`/`1C` through the already maintained `ReleaseSecondaryAnimation`, clearing
each after its call, then removes update/draw chains and clears `4B43CC`.
Ghidra's inferred fastcall parameters for these bodies are not authoritative:
the reviewed entry instructions use EAX or the globals described here. These
findings establish useful next owners, not additional source or exact credit.
