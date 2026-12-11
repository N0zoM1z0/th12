# Music streams and sound command entry

This group uses TH11's natural VC9 music-source and producer graphs, with TH12
addresses and an independently recovered manager layout. Boundary, origin,
source presence and exact status remain separate in the tracking ledgers.
This original group covers the owners listed below. Later playback, decoder
and lifecycle reviews are recorded in [MUSIC_PLAYBACK.md](MUSIC_PLAYBACK.md).
Other borrowed graph bodies do not receive credit from their mere presence.

| TH12 entry | Extent | Source owner |
| --- | ---: | --- |
| `0x004300D0` | 123 | `QueueMusicWaveRequest` |
| `0x00454960` | 151 | `EnqueueSoundCommand` |
| `0x00465690` | 272 | `ConfigurePrimarySoundFormat` |
| `0x00465DC0` | 30 | `MusicSoundBaseView` scalar deleting destructor |
| `0x00465DE0` | 353 | `RecreateMusicBuffers` |
| `0x00465F50` | 133 | `MusicSoundBaseView` destructor |
| `0x00466220` | 93 | `RestoreMusicBuffer` |
| `0x00466280` | 100 | `SelectAvailableMusicBuffer` |
| `0x004663E0` | 125 | `SetMusicBufferVolume` |
| `0x00466460` | 129 | `StopMusicStream` |
| `0x004664F0` | 117 | `PauseMusicStream` |
| `0x00466570` | 77 | `ResumeMusicStream` |
| `0x004665C0` | 52 | `ResetMusicBufferPositions` |
| `0x00466B10` | 164 | `OpenMusicDecoderFile` |
| `0x00466BC0` | 130 | `ConfigureMusicDecoder` |
| `0x00466C90` | 223 | `ResetMusicDecoder` |

Each complete native extent, incoming references, calls and neighbors was
reviewed through the local mapped-text-attested frontend. None of these owners
has an external interior entry. The primary-format owner ends immediately
before the following function, without requiring a padding gap. Original
names, authorship and production TU partition remain indeterminate; descriptive
source names and exact code generation do not establish those facts.

## TH12 manager layout

`g_SoundManagerQueue` is rooted at `004CF4E8`. The source view differs materially
from TH11: enabled is +10, thread ID +14, thread handle +18 and the twelve-entry
effect queue begins at +20. Its IDs, counts and 128-pan rows occupy +20, +50
and +80. The track-record pointer is at +1984, followed by unknown storage;
commands begin at +1FEC and sixteen 256-byte filename slots begin at +416C.
Unknown regions are retained explicitly rather than filled with guessed fields.

The native manager dispatcher loads enabled at `004CF4F8`, commands at
`004D14D4`, track records at `004D0E6C` and filenames at `004D3654`.
Its effect loop uses IDs at `004CF508`, counts at `004CF538` and pan rows at
`004CF568` with a 200h row stride. These independent accesses establish the
layout correction before compiling the queue entry. TH11's +610 enabled,
+620 effects and +1F88 command offsets must not be transferred unchanged.

The queue entry searches at most 31 command slots, each 10Ch bytes. It stores
opcode/value, copies the text and clears the step. The music-wave helper copies
the filename, finds its last dot, replaces the following three bytes with `wav`
and enqueues opcode 1. The source retains the observed input preconditions and
copy behavior. These owners do not by themselves reconstruct the dispatcher.

The locking accesses join the previously established runtime at `004CE8E8`:
flags +590, critical section slot 11 at +918 and depth byte at +93B. All eight
queue linked fields name the runtime base plus their reviewed member offsets,
or the exact KERNEL32 IAT slot. The native EAX manager/EDI text convention
emerges from the ordinary four-argument source and producer context.

## Buffer lifecycle and decoder behavior

The sound base is 38h bytes: buffer array +4, byte count +8, decoder +C, buffer
count +10, fade fields +14/+18/+1C, playback settings +20/+24 and active/paused
state +30/+34. Its controller extension is 7Ch bytes, with a 24h buffer
description at +38, device owner +5C, notification stride/event +70/+74 and busy
state +78. The target virtual table at `004A3B1C` points to the 30-byte deleting
entry at `00465DC0`, which calls the physical destructor at `00465F50` and
conditionally deletes storage. That connection identifies the class lifecycle
owner independently of a generic destructor byte shape.

Primary sound setup selects PCM stereo, 44,100 Hz, 16 bits, block alignment 4
and 176,400 bytes per second. Buffer recreation releases old buffers/storage,
creates replacements from the controller description and installs sixteen
notifications at stride * (index + 1) - 1. Its QueryInterface GUID bytes at
`0049981C` decode to `b0210783-89cd-11d0-af08-00a0c925cd16`.

Buffer restoration preserves the native double Restore call per loop and the
10 ms sleep after the first call returns the lost-buffer code. A buffer that
was already usable returns S_FALSE; a restored buffer returns S_OK and sets the
optional output flag. Selection scans for a non-playing buffer and falls back
to rand() modulo the buffer count when all are playing.

Stop clears active/paused, stops and rewinds every buffer, clears fading, and
optionally closes the decoder file when closeOnStop equals 1. Pause saves the
current file position and may close the handle; resume reconfigures the decoder
at that saved position and restarts buffer zero using saved playback flags.
The volume owner uses the native quadratic gain calculation, double 100.0 at
`004A3CE8`, integer conversion helper `004931E0`, and the -10000 mute path.
The music-volume global is at `004D477C`.

The 9Ch decoder view retains remaining bytes +8, data size +2C, close/memory
modes +78/+7C, memory pointers +80/+84, memory size +88, file +8C, record +90,
filename +94 and saved position +98. The 34h track record places data offset at
+10, loop start +18, data length +1C and PCM format fields at +20.

File reset adds the archive offset at `004D4760`; looped reset adds the positive
loop start and subtracts it from remaining length. Explicit nonzero offsets
are archive-relative positions. Memory reset adjusts cursor/size directly.
File opening uses the observed sharing/sequential-read flags and retains the
native return/error behavior. Trace strings were checked including terminators:
`Streaming File Open %s\r\n` at `004A3AD8`, and `%s %d %d\n` at `004A3AF4`.
Their target trace callee `00466E90` is a single RET and a separate exact owner (`TraceMusicStream`, `src/DebugTraces.cpp`).

## Acceptance and remaining graph

The canonical linked recipes require complete primary-source PDB contributions,
PE/MAP/PDB identity, source/header/tool/producer receipts and every decoded
linked field. Replay binds actual TH12 imports, security cookie/check helper,
allocation functions, data members, GUID, virtual table and callees. There are
no assembly owners, fake ABI parameters or target instruction arrays.

The constructors and refill/read/update paths now have independent reviewed
source mappings and explicit codegen frontiers; the controller deleting entry,
fades and several decoder/device interfaces pass full comparison. See
[MUSIC_PLAYBACK.md](MUSIC_PLAYBACK.md). Device factories and ambiguous small
lookalikes remain uncredited producer bodies. The TH12 dispatcher/effect
record adaptation, shared controller/event storage, worker and prepared music
entry paths are covered in [SOUND_DISPATCH.md](SOUND_DISPATCH.md). Ledger status
determines each new owner's exact credit. The scalar deleting entry's MAP
aliases share one complete physical owner and are counted once.

Private evidence lives in `.analysis/music/`: complete target reviews,
manager-layout queries, literal/GUID checks, cold build logs and canonical
reports. Current diagnostic contexts are `build/match-linked/MusicStream`,
`SoundQueue` and `MusicWaveRequest`. They are non-runnable producer graphs;
original/reconstructed audio playback and whole-product linkage remain open.


## Session music fade request at 00430270

The reviewed 80-byte owner receives a float duration in seconds and adjusts
it using the actual animation time scale at4B2ED0. Zero (including signed
zero) or scale greater than1 leaves the duration unchanged; otherwise the
duration is divided by scale, including the unordered branch. The float
result is rounded to its stack home before CRT truncation to integer. The
owner enqueues opcode5 with the existing global sound manager and an empty
string, then returns0. The actual sound queue processor converts that integer
seconds value to60Hz fade frames. Direct native references were found in
00411420, 0041FCC0 and00445A40.

The first local-scale candidate was84 bytes. A nested ordinary conditional
retains the native80-byte extent and all five exact-offset linked fields,
including real queue provider and CRT conversion. Fresh selected cold
comparison rejects21 positional bytes at17..37, owing to equivalent but
differently ordered floating selection blocks. No exact credit or
original runtime parity is claimed. No artificial padding or assembly.
