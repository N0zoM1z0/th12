# Memory-backed music startup and construction

The native StartPreparedMusic00453AE0/277 and CreateMemoryMusicStream00465AA0/
665 boundaries were rechecked read-only against the attested Japanese1.00b
target. Neither has an external interior entry. The creator includes657 code
bytes and eight internal compiler-alignment bytes; compare all665 bytes.
Original nominal classes, authorship and production TU remain indeterminate.
Source presence, exact code generation, dependency closure and runtime behavior
remain separate.

## Startup reads and publication

StartPreparedMusic receives the index in EDI, returns0/-1 in EAX and has plain
RET. Check global manager+10, runtime byte+1E3 and borrowed device+0 separately.
If runtime+200 bit10h is clear, tailcall the actual69-byte file starter with the
filename at manager+416C+index*100h. This external tail jump is an actual REL32
field, not a local branch or ignored displacement.

For memory mode, require the loaded slot at manager+18C0+index*4, then trace
with the format at4A2F70 and actual logger454B00. The cache view has four
sixteen-entry arrays: record pointers+1880, loaded-data pointers+18C0,
playback-data pointers+1900 and byte lengths+1940, followed by playing index
at+1980. Source uses ordinary typed fields with compile-time offset checks.
These physical fields do not establish the original nominal cache type.

Read the current record first for unsigned WORD block alignment+2C and DWORD
sample rate+24. Calculate low32-bit `(rate * alignment * 4U) / 16U`; multiplication
wraps before unsigned division. CreateEventA with four zero inputs and publish
manager+5270. Create the real MusicStreamingThread004548A0 with runtime+58 as
context, manager+14 as thread-ID output and zero flags; publish handle+18.
Round notification bytes down by subtracting their unsigned remainder modulo
cached alignment, without inventing an alignment-zero guard.

After those API calls, read the cached record again for the creator argument.
Also read current playback data, byte length, event and device-owner+10. This
differs from file initialization, which passes its earlier record snapshot.
Pass controller output+526C, algorithm GUID49C11C and the rounded notification
stride. A negative creation HRESULT returns-1 and retains partial event/thread
state. Success writes playing index+1980 and returns0. No handle validation or
uniform failure cleanup is added.

The initial startup source gave281/277 bytes. Separate guards, wrapped arithmetic,
the late receiver and fresh record argument gave280/277, all29 fields bound but
269 full differing/extra positions including three extra bytes. The remaining
candidate held an early byte-length read in EBP. Replacing offset getter
expressions with the observed typed cache fields restores the late native read,
removes that save/restore and gives complete277/all29 zero differences. This is
a source ownership/read-lifetime finding, not a register or padding directive.

## Creator and failure lifetimes

The logical member takes output, data, byte length, record, GUID, notification
stride and event. Native receives ECX output and EDX data, with receiver, length,
record, GUID16, stride and event on the stack; it returns HRESULT in EAX with
RET24h. Every source formal has a real use. A null owner device returns800401F0h.

Allocate the9Ch decoder with its existing partial constructor, then bind record,
memory length, start/cursor and memoryMode1 inline. The binding operation returns
E_NOTIMPL, which this creator ignores. It is shared with the independent43-byte
BindMusicDecoderMemory entry; preserve that entry and its return contract.
The memory path does not initialize file or close-on-stop as the file path does.
Do not borrow the file creator's additional setup or failure cleanup.

Use an ordinary local notification count16. Compute and retain
`bufferBytes = notificationBytes * notificationCount` with low32-bit arithmetic.
Zero the36-byte description, set size36, flags18188h, that byte length, algorithm
and the decoder record's format at+20. Keep the computed length across the COM
calls for the later controller constructor; the exposed description can change.

CreateSoundBuffer or notification-interface QueryInterface failure returns
E_FAIL with earlier decoder/buffer resources retained. Allocate sixteen8-byte
positions through VC9's actual scalar operator-new lowering, including its
checked size multiplication. Null positions returns E_OUTOFMEMORY. Fill offsets
with `stride * (index + 1) - 1` and copy the supplied event. A negative
SetNotificationPositions result releases/nulls the notification interface,
deletes positions and returns E_FAIL. Success performs the same interface and
array cleanup before allocating the7Ch controller.

Construct with buffer, captured buffer length, decoder and stride. Publish the
pointer, copy the current full description to controller+38, then publish owner
at+5C, event+74 and busy0 at+78. No allocation-null guard is added to those stores.
The actual owner-qualified EH static at496E0B and scalar allocation/deallocation
symbols are mandatory bindings, as in the file creator. No missing-symbol alias
or arbitrary handler anchor is used.

The first memory creator candidate gave649/665 and contained an extra call to
the public memory-binding wrapper, so it could not even satisfy exhaustive
field normalization. An ordinary shared inline BindDecoderMemory operation,
following existing ResetDecoder/RestoreBuffer source patterns, removes that
call while retaining the standalone43-byte entry. Together with the local
notification count and captured byte length, the creator gives665/all11 exact.

## Selected verification and remaining dependencies

The memory-start root adds one meaningful index path to the existing independent
file/music inputs. Actual creation, startup, streaming, decoder and close
providers remain linked; debug traces remain normal support. These diagnostic
anchor images must never be run as games.

```bash
scripts/repo-python scripts/build-match-unit.py --unit start-prepared-music \
  --unit create-memory-music-stream
scripts/repo-python scripts/compare-linked-function.py --unit start-prepared-music
scripts/repo-python scripts/compare-linked-function.py --unit create-memory-music-stream
```

Select both after changes to this caller/creator context. Changes to the shared
binding operation additionally select `bind-music-decoder-memory`; creator
changes also select the actual affected `initialize-file-music-stream`,
`create-file-music-stream` and `music-streaming-thread` contexts. Do not replay
the historical music cohort merely because these bodies share a TU.

Both new primary contexts also preserve these complete support diagnostics:

| Existing owner | Bytes | Actual fields | Full differences |
| --- | ---: | ---: | ---: |
| Memory binding | 43 | 0 | 0 |
| File initialization | 214 | 11 | 0 |
| File creation | 713 | 15 | 0 |
| Decoder file open | 164 | 5 | 0 |
| Prepared music close | 154 | 4 | 0 |
| Streaming thread | 177 | 7 | 0 |
| Stream stop | 129 | 1 | 0 |

Those support observations do not create additional primary acceptance.
Final selected cold strict comparisons pass the two new primaries665/all11 and
277/all29, plus existing binding43/all0, file initialization214/all11, file
creation713/all15 and streaming-thread177/all7. The two new owners are accepted
in matches.csv. No historical full-cohort replay or Oracle change was involved.

Controller constructor48/all2 still has27 full differences; base constructor
116/119, refill569/570 and reader160/192 remain frontiers with their documented
private-protocol differences. Exact parents retain fixed native callee bindings;
they do not close those callees, whole-game playback or native-product runtime.
See [file stream construction](FILE_MUSIC_STREAM.md) and
[playback protocol frontiers](MUSIC_PLAYBACK.md).
