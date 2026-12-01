# Sound-manager resource release

`ReleaseSoundManager` supplies the complete275-byte owner00453500..00453612.
The existing canonical-byte boundary review accounts for94 instructions, no
internal alignment and no external interior reference; origin remains
indeterminate. Native has no arguments, returns EAX zero and uses plain RET.
The logical free-function declaration does not establish an original class name.

## Ownership and order

All storage belongs to the global manager at004CF4E8. Preserve this order:

1. If the soundtrack-record pointer at+1984 is nonnull, free it and clear it.
2. Walk sixty24-byte effect records at+1988. Release each nonnull COM buffer at
   record+0 and clear that slot. Other record fields remain untouched.
3. Walk forty-nine raw effect-data pointers at+1F28 through+1FE8 inclusive.
   Free each nonnull allocation and clear that slot. The endpoint is+1FEC,
   which is also the command queue's start; it is not another data pointer.
4. Test the device-owner pointer at+10. If null, return0 immediately. The earlier
   three cleanup phases still run on this path; the following phases do not.
5. Call KillTimer(window at+C,1), ignoring its result. Setup calls
   SetTimer(window,0,250,NULL); preserve these observed arguments independently.
6. Call the real154-byte ClosePreparedMusic with the global manager in native
   ESI. Its own worker wait/controller cleanup remains a separate owner.
7. Clear the borrowed device pointer at+0, then call Stop on the silence buffer
   at+8 **without** adding a null guard. Re-read+8; release and clear it if nonnull.
8. Re-read the music controller at+526C; delete it virtually and clear the slot
   if nonnull, even though ClosePreparedMusic may already have cleared it.
9. Re-read the device owner at+10. If nonnull, release/null its current device,
   delete the four-byte owner and clear the manager's+10 slot.
10. Walk sixteen loaded-music allocations at+18C0 through+18FC inclusive.
    Free and clear nonnull pointers, then return0.

The final sixteen pointers are the owning loaded buffers used by
LoadPreparedMusic, not the playback aliases at+1900. Cached track pointers,
playback aliases, cached byte counts and the playing index are left alone.
The owning record table is freed before these buffers. Do not infer a whole
manager reset or repair those remaining pointers in this native owner.

The observed teardown caller at0044FB9E first writes global stop state2,
calls StopSoundManager at0044FBA4, then calls this release owner at0044FBA9.
Release itself does not stop or join the setup/data workers. Its return value
is not consumed by that caller. Caller/context reconstruction and runtime
thread/audio behavior remain separate from this static contract.

## Selected comparison

The new recipe supplies the real music-close/dispatch/stream graph and its
independent inputs. It retains the actual `_free`, scalar delete, KillTimer and
ClosePreparedMusic bindings and all25 decoded native linked-field roles.
The linked anchor image must never be run as a game.

The selected cold primary PE/MAP/PDB owner now compares all275 bytes and all25
fields with zero differences and is accepted exact. The real music-close154/
all4 and stream-stop129/all1 support owners also compare completely with zero
differences in this producer. This adds no separate support acceptance and
does not close the native product or runtime audio behavior.

Writing release/delete directly in the parent gave274/275, all25 fields bound
and81 complete differing/missing positions including1 missing. Moving the
local owner capture inside the null test left that complete result unchanged.
An ordinary inline `DeleteDeviceOwner(owner)` operation preserves the actual
object snapshot throughout release/null/delete and lets the compiler place its
save after the parent's null test, matching native. No fake parameter, register
declaration, padding or target-byte source is involved. Keep the parent reload
after virtual music-controller deletion and this deletion lifetime boundary.

```bash
scripts/repo-python scripts/build-match-unit.py --unit release-sound-manager
scripts/repo-python scripts/compare-linked-function.py --unit release-sound-manager
```

Only this new unit is selected after edits to its separate TU. If an actual
provider's source changes, replay that provider's canonical unit as well and
check its complete extent in this graph. Historical shared-header cohorts and
deleted caches need not be rebuilt.
