# Prepared-music preload and record-table lifetimes

LoadPreparedMusic004538E0 owns the complete505-byte extent through453AD8.
Target-attested read-only review confirms no external interior entry and seven
following INT3 bytes before StartPreparedMusic. Boundary review does not resolve
original authorship, nominal types or production TU partition. Native receives
EAX filename and a stack index, returns0/-1 in EAX and uses RET4.

## Cache, file and lock contracts

The manager is global4CF4E8. If loaded[index] at+18C0 is nonnull and the supplied
filename equals the slot at+416C+index*100h, return0 immediately. Otherwise copy
the filename first, including when memory mode is disabled or device owner+10
is null; either condition then returns0. Free/null an existing loaded allocation,
but do not clear the playback alias or other metadata on this path.

Trace with4A2F10, whose spelling is `Streming BGM PreLoad %d\r\n`, through the
real RET-only TraceSoundQueue454B00. If runtime flags+590 contain8000h, enter
critical slot2 at+840 and increment its byte depth+932. Open the distinct archive
pathname manager+516C with GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING and
FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN. The per-slot filename is not
the archive path.

INVALID_HANDLE_VALUE traces4A2F2C (`error : bgmfile is not find %s\r\n`) with that
archive path, conditionally leaves slot2 inline, decrements its byte depth and
returns-1. There is no common scoped-lock cleanup substituted for this path.

FindSoundTrack453670 receives the supplied filename and actual manager. Keep
the selected index, rather than a captured record pointer, across subsequent
external calls. The table pointer at manager+1984 is read for the selected
record's data offset+10 before SetFilePointer, re-read for storedBytes+14 before
malloc, re-read before ReadFile and re-read after the runtime-section leave
before caching the selected record. Those are distinct native reads.

Allocation failure closes the handle, traces the same missing-file message,
calls the real generic LeaveRuntimeCriticalSection431800 with runtime and index2,
then returns-1. Success reads the current stored byte count into the allocation,
closes the handle, calls that same generic leave and publishes loaded+18C0,
playback+1900, record+1880 and cached record's stored byte count+1940. Seek/read/
close results and short transfers are unchecked; no new bounds, fallback track
validation, allocation-length snapshot or zero guard is added.

The critical helper has real runtime and index inputs, native EDI/ESI and plain
RET. A graph containing only slot2 callers specializes that index away. The
preload probe therefore preserves independent runtime/index inputs in a separate
meaningful operation while forwarding the actual prepared-music graph. The
source provider is maintained RuntimeCritical.cpp, not a borrowed stub or a fake
ABI declaration.

## Evidence and selected comparison scope

The reviewed manifest has45 actual linked fields: manager/runtime fields,
both trace literals and actual logger calls, real lookup/leave callees, scalar
malloc/free and Win32 IAT fields. DebugTraces.cpp stays normal support to keep
the native RET-only calls present. The diagnostic anchor executable is never
run as a game.

The existing source initially captured a record pointer across all those calls.
Its complete cold candidate is467/native505,42/native45 fields and341 full
differing/missing positions, including38 missing bytes. All candidate fields
are role-bound; no mask or matching prefix is used. The runtime leave support
is32/native37, all1 field and25 full differences because the index is specialized
to2. Those observations grant no exact credit.

Independent generic lock inputs recover481/505,42/native45 fields and201 full
differing/missing positions including24 missing. Every byte before+302 is now
identical. Runtime leave support recovers its complete37-byte size and one
field, but still differs at+31: the scale-one base/index registers in the depth
byte decrement's SIB are commuted. Preserve that one-byte frontier rather than
accepting an equivalent instruction as exact or adding register controls.

Fresh table expressions at all four native read windows recover505/505 and all
45 fields, with54 complete differences beginning at+336. Native uses EAX for
the allocation length, a moffs EAX table load before ReadFile and a late index
read in the final publication sequence. A small ordinary PreparedTrackBytes
accessor, used independently before malloc and ReadFile as in TH10's analogous
source, restores that temporary schedule. Strict cold comparison then passes
the complete505-byte primary PE/MAP/PDB contribution with all45 actual fields
and zero differences. No register declaration, fake formal, padding or Oracle
change is involved. Runtime leave37/all1 still has its independent one-byte
SIB frontier; it is not accepted with the parent.

Final selected canonical cold comparisons also preserve startup277/all29,
memory creation665/all11 and streaming-thread177/all7 with zero differences.
The505-byte preload primary is accepted in matches.csv. Its graph retains
complete zero-difference lookup215/all4, file initialization214/all11, file
creation713/all15, close154/all4 and stop129/all1 support owners as well.

The narrower historical startup/memory roots still specialize runtime leave to
slot2: their helper is32/37/all1/full25 and preload support is491/505/all45/full269,
including14 missing bytes. These observations are not new primary acceptance
or regressions of the canonical277/665/177 owners. Preserve the generic inputs
in the505-byte canonical recipe rather than treating different whole-program
contexts as interchangeable or weakening their field/size checks.

TH10's analogous PreloadBgm uses fresh indexed format-table expressions around
its external calls too. This is an ownership/read-lifetime clue, not permission
to transplant its older compiler profile or offsets. TH12 keeps pinned VC9 RTM
and its own archive, trace and lock contracts.

```bash
scripts/repo-python scripts/build-match-unit.py --unit load-prepared-music
scripts/repo-python scripts/compare-linked-function.py --unit load-prepared-music
```

After preload source edits, also select the actual affected music startup,
memory creation and streaming-thread contexts. Preserve the complete existing
support owners, and do not cold replay a historical cohort merely because the
graph contains shared headers. Fixed native callees and complete primary
PE/MAP/PDB ownership remain mandatory. Source presence, support diagnostics and
exact parent bytes do not close native product or playback runtime.
