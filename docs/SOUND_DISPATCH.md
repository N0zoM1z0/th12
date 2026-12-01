# Sound dispatch and prepared music

The TH12 sound-command dispatcher and effect path now have natural C++ adapted
from the reviewed target, rather than the earlier TH11 pointer-array effect
implementation. Prepared-music sources supply the actual caller graph. The
tracking ledgers distinguish reviewed boundaries, source presence and canonical
exact credit; original authorship and production TU partition remain unknown.

| TH12 entry | Complete extent | Source owner |
| --- | ---: | --- |
| `0x00453670` | 215 | `FindSoundTrack` |
| `0x00453890` | 69 | `StartPreparedMusicFile` |
| `0x004538E0` | 505 | `LoadPreparedMusic` |
| `0x00453C30` | 154 | `ClosePreparedMusic` |
| `0x00453FA0` | 1292 | `ProcessSoundQueue` |
| `0x004544B0` | 200 | `PlayQueuedSoundEffect` |
| `0x004548A0` | 177 | `MusicStreamingThread` |

## Shared storage and prepared fields

The manager remains rooted at `004CF4E8`. The file-backed start and close paths
independently join the global controller at `004D4754` to manager +526C, and the
stream event at `004D4758` to +5270. These are two views of the same storage.
Modeling them as independent C++ globals hid writes through manager-relative
cleanup and changed load hoisting and callback code generation. The source now
exposes `musicController` and `musicEvent` as manager members. Recipes bind the
manager symbol plus the corresponding member offset.

The filename slots end at +516C, where the separate 256-byte wave archive path
begins. Controller/event fields follow at +526C/+5270. Prepared sources retain
track pointers +1880, loaded buffers +18C0, playback buffers +1900, byte counts
+1940 and playing index +1980, with the soundtrack-record table pointer +1984.
These TH12 offsets replace the inspected TH11 cache layout. Unknown storage is
still explicit; the partial view does not claim the full original owner size.

Lookup extracts the leaf after slash/backslash into the native 128-byte stack
buffer, searches 34h-byte soundtrack records until the empty-name sentinel and
falls back to track index zero when no name matches. File-backed start selects
the track and reconfigures the existing controller's decoder. Its native body
accesses the fixed manager storage and receives only a filename; the maintained
source uses that global operation rather than retaining a speculative manager
formal. Load/start likewise use global manager state, while lookup and cleanup
retain the manager receiver observed in their native bodies.

Cleanup stops music with close-file enabled, requests WM_QUIT, retries the 256 ms
thread wait until WAIT_OBJECT_0, closes thread/event handles and deletes the
polymorphic controller through its actual virtual destructor. The source keeps
the native retry and error behavior.

The file-start trace at `004A2EF4` is `Streming BGM Reopen %d\r\n`, including the
native spelling. The fade trace at `004A3110` is `Sound : Fade Out Stage %d\r\n`.
The prepared-stream algorithm GUID at `0049C11C` contains sixteen zero bytes.
Strings, GUID and manager-relative aliases were checked independently of the
compiled function bodies; this does not grant data-owner credit.

## Dispatcher ownership and behavior

The initial inventory stopped the dispatcher at `0045448B`. Its eight-entry
absolute switch table at `0045448C..004544AB` belongs to the same owner. Traversal
from entry and every case destination covers 1257 executable bytes, with two
RET sites. Three internal alignment bytes and the 32-byte table make the full
1292-byte extent. The following four CC bytes precede the effect helper at
`004544B0`.

All eight incoming interior references in the code-span review come from the
owner's own table; a byte-by-byte table reference query finds only the native
dispatch instruction at `00454006`. No separate inventory owner occupies the
recovered tail. The ledger boundary was repaired without mutating the analyzer
database. The canonical manifest includes the table base and all eight local
case pointers among its exhaustive linked fields.

The eight command cases implement preparation, staged start/stop, worker
shutdown, fade setup, pause/resume and volume updates. Removal shifts 10Ch-byte
commands and advances the cursor with the shift; a repeated command scan does
not reset that cursor. The source preserves those step/cursor rules and the
runtime lock at slot 11.

After commands, twelve sound-effect slots use IDs, counts and 128-pan rows from
the manager's +20/+50/+80 queue. Negative counts save whether the buffer was
playing and then stop it; nonnegative counts compute a wrapping integer pan
sum, divide only for a positive count, clear the count and invoke the effect
playback helper. Records are 24 bytes rooted at manager +1988 (`004D0E70`),
rather than a separate array of buffer pointers.

The effect record contains buffer +0, definition pointer +8, saved pan +10 and
saved playing state +14. The definition supplies a signed volume at +8 and
playback flags at +C. Playback stops/rewinds the buffer, sets and stores pan,
uses the native cubic sound-effect gain curve or -10000 mute value, and plays
with those definition flags. No default playback flag or separate volume table
is substituted for those observed fields.

## Streaming worker and comparison scope

The WINAPI worker waits on the manager's stream-event cell and the message
queue. It updates an active controller under the observed busy flag, drains
messages and recognizes WM_QUIT. Its callback parameter slot is required by
CreateThread even though this body does not use its value. It is an ordinary
callback signature, without an artificial register parameter.

The new sound-dispatch graph contains the actual prepared-file/start/load/close
and track-lookup callees plus the existing music-stream source. Independent
manager inputs keep the genuinely receiver-based lookup and cleanup operations
visible; global-only operations use their reviewed fixed storage. Other
prepared producer bodies receive no mapping or exact credit merely because
they participate in this graph.

Four complete owners pass canonical zero-difference comparison: track lookup,
file-backed prepared start, prepared cleanup and the streaming worker. The
storage correction moves the worker from the earlier 167-byte candidate to the
complete native 177-byte body, with all seven decoded linked fields bound.

Subsequent selected work also closes the complete505-byte prepared preload,
with all45 fields and its fresh record-table read windows. See
[preload lifetimes](PREPARED_MUSIC_PRELOAD.md) and
[memory startup/construction](MEMORY_MUSIC_STREAM.md) for their separate
canonical results and the still-open runtime-helper/playback dependencies.

The dispatcher remains a source-present frontier: the frozen producer owns
1408 bytes versus the complete 1292-byte TH12 target. Callee argument placement,
control-flow scheduling and temporary allocation remain different. The effect
helper owns 200 bytes but schedules the global volume test before the saved-pan
store, while TH12 stores pan first. This moves the first volume linkage field
from target offset 50 to candidate offset 47, so exhaustive-field replay rejects
the owner. Equal size grants no credit. Keep the reviewed native manifests and
recover the original producer context rather than accepting either mismatch.

The controller/event aliases are independently established by receiver-relative
accesses. A separate xref query found only absolute volume-cell writes, so the
current source retains the volume globals separately; it does not extend the
manager view into those cells based only on address proximity.

Canonical comparisons require complete primary-source PDB contributions,
PE/MAP/PDB identity, every decoded linkage field, and current
source/header/tool/producer receipts. A matching contribution size or a masked
diagnostic cannot promote a frontier. All affected existing music/audio units
are cold rebuilt after the header/storage changes. Private reviews, CFG/table
checks, data bindings, compiler logs and canonical reports are under
`.analysis/sound-dispatch/`. These producer images remain non-runnable; audible
playback, full audio-data ownership and whole-product linkage remain open.

## Shared request producers

The zero-pan/positioned producers and queued/immediate stop owner are maintained
in [SOUND_ENQUEUE.md](SOUND_ENQUEUE.md). They use this same manager and24-byte
effect records. Descriptor+0A from a20-byte stride is saved to runtime+4, not pan.
Negative all-stop traverses60 records without clearing the request queue. These
producer contexts do not change or automatically replay the existing dispatch
and playback contexts documented above.
