# Music playback and decoder owner review

Existing natural TH11-derived music bodies now have independent TH12 owner,
boundary, field-binding and origin review. This extends [MUSIC_AUDIO.md](MUSIC_AUDIO.md)
and [SOUND_DISPATCH.md](SOUND_DISPATCH.md). The playback producer uses independent
dynamic inputs; decoder reads are reached through their actual native refill and
update callers. This graph is a compile/comparison artifact, not a runnable game.

| TH12 entry | Complete extent | Source owner | Status |
| --- | ---: | --- | --- |
| `00465640` | 66 | InitializeSoundDevice | Exact |
| `00465D40` | 119 | MusicSoundBaseView constructor | Frontier |
| `00465FE0` | 570 | RefillMusicBuffer | Frontier |
| `004662F0` | 19 | MusicSoundBaseView::GetBuffer (index 0 propagated) | Exact |
| `00466310` | 49 | QueryMusicBufferInterface | Exact |
| `00466350` | 133 | PlayMusicStream | Frontier |
| `00466600` | 78 | IsAnyMusicBufferPlaying | Exact |
| `00466650` | 48 | MusicControllerView constructor | Frontier |
| `00466680` | 36 | MusicControllerView scalar deleting destructor | Exact |
| `004666C0` | 70 | StepMusicFadeMode1 | Exact |
| `00466710` | 51 | StepMusicFadeMode2 | Exact |
| `00466750` | 51 | StepMusicFadeMode3 | Exact |
| `00466790` | 57 | StepMusicFadeMode4 | Exact |
| `004667D0` | 543 | UpdateMusicStream | Frontier |
| `004669F0` | 223 | ResetMusicPosition | Frontier |
| `00466C50` | 43 | BindMusicDecoderMemory | Exact |
| `00466D70` | 192 | ReadMusicDecoder | Frontier |
| `00466E30` | 32 | CloseMusicDecoder | Exact |
| `00466E60` | 16 | ConfigureControllerMusicDecoder | Exact |
| `00466E70` | 26 | SaveMusicDecoderPosition | Exact |

## Inventory gaps and boundary evidence

Eleven of these complete helpers were absent from the initial function inventory.
Bounded read-only disassembly closes their `.text` gaps without creating analyzer
functions or rerunning auto-analysis. Each candidate is checked against every
existing tracked extent to avoid adding an overlapping owner. Complete native
CFG traversal, returns/tail calls, adjacent bytes and incoming references are
recorded separately from source and exact status.

The device initializer has one misleading analyzer DATA reference:
`0049F1FC -> 00465653`. The source bytes are ASCII `SVF\0` in the CRT locale table;
the preceding name pointer selects `swedish-finland`. The apparent destination
is the final immediate byte of `MOV DWORD PTR [ESI],0` at `0046564E`, not an
independent function entry. The reference is retained in the read-only database
and explained in the boundary ledger. It is not masked out of code comparison.

The smallest initializer, release and getter lookalikes remain uncredited.
Their short patterns match multiple physical owners; proximity alone does not
establish a native class or caller role. The maintained names describe reviewed
operations. Original authorship, nominal class names and production TU partition
remain indeterminate, including for byte-exact helpers.

## Accepted interfaces, fades and decoder operations

Device initialization releases an existing device, calls DSOUND ordinal 11,
sets cooperative level 2 and invokes primary-format setup. The native thunk at
`0046C6B0` jumps to the actual DSOUND IAT slot. The local Win32 runtime provider
independently exports `DirectSoundCreate8` as ordinal 11. The source retains
native HRESULT failure returns and ignores primary-format failure before
returning S_OK. This establishes the call binding, not whole-runtime equivalence.

Buffer-interface query validates the buffer array and unsigned index, clears the
output and calls QueryInterface. Its bound GUID at `004997DC` is
`279afa86-4981-11ce-a521-0020af0be560`. Playing-state query skips null slots,
initializes each status to zero, ignores GetStatus's HRESULT and ORs status bit
one over every buffer. It does not stop at the first playing buffer.

Each fade helper checks its exact mode, decrements the remaining count and
returns one when that fade completes. Mode one stops buffer zero on completion;
the other three do not. While active, the native signed division follows a
wrapping 32-bit product of remaining count and its scale, divided by initial
count. The four scale/offset pairs are 5000/-5000, -5000/0, -1000/0 and
1000/-1000. The helpers call the already accepted volume owner at `004663E0`.
No new saturation or zero-duration handling is substituted.

Memory binding stores record, length, start/cursor and memory-mode one, then
returns E_NOTIMPL. This is the native result even after those stores. Close only
closes when closeOnStop equals one, writes INVALID_HANDLE_VALUE and returns S_OK.
The controller wrapper forwards through decoder +C to the accepted configure
owner. Position saving uses SetFilePointer with FILE_CURRENT and stores the
returned value at decoder +98, preserving the native error behavior.

The controller vtable at `004A3B24` points to the complete 36-byte deleting entry.
That entry writes the controller vtable, calls the accepted base destructor at
`00465F50`, and conditionally calls scalar delete at `0046CA4F`. Scalar and array
delete can share that native address, but the source field must resolve through
the actual scalar-delete symbol. The full owner passes canonical comparison;
no RTTI or virtual-table data-owner credit is inferred.

The later [file-stream creator review](FILE_MUSIC_STREAM.md) corrects the
constructor's native input labels: EDX self, EAX decoder and ECX buffer bytes,
with buffer/notification stride on the stack and RET8. Its four logical source
arguments are unchanged; physical labels do not grant constructor exactness.

## Reviewed playback source and retained frontiers

Refill restores and locks a buffer, resets the decoder, reads into the locked
region and pads a short non-looping read with native silence (128 for 8-bit PCM,
zero otherwise). Its looping path repeatedly resets and reads until filled.
Native restoration retains the existing double Restore call and 10 ms delay.
Failure paths retain their original returns and cleanup behavior.

Playback selects/restores a buffer, refills a restored buffer, resets positions,
clears fades, updates volume/play state and starts looping playback. Update
checks the write window, restores/refills when required, locks the next region,
loops short reads or fills silence, advances play progress with wrap handling
and updates the next-write offset. Reset clears progress and silence state,
restores/refills if needed, resets the decoder and rewinds the first buffer.

Decoder read supports memory and file modes. Memory reads check cursor, clear an
optional read count, clamp to the remaining memory range, copy and advance the
cursor. File reads require a non-null file, destination and count output, subtract
the clamped request from remaining bytes before ReadFile, ignore its BOOL result
and report the transferred count. The complete 192-byte native boundary and its
two actual callers are reviewed; no shortened source contribution is accepted.

The frozen primary-source contributions remain nonexact for these owners:

| Owner | Candidate / native bytes | Concrete remaining difference |
| --- | ---: | --- |
| Refill | 569 / 570 | Complete-owner codegen and private call context |
| Play | 132 / 133 | Complete-owner scheduling |
| Update | 544 / 543 | Complete-owner scheduling |
| Reset | 220 / 223 | Complete-owner frame/register context |
| Decoder read | 160 / 192 | Private argument placement and spills |
| Base constructor | 116 / 119 | Allocation/caller specialization |
| Controller constructor | 48 / 48 | Vtable field at candidate +38 versus native +35 |
| First buffer | 19 / 19 | Branch arrangement leaves thirteen byte differences |

The base constructor's native callers specialize buffer count to one. The
controller constructor independently establishes extension fields +60/+64/+68/
+6C and notification stride +70. Equal size does not accept its moved vtable
store. Likewise, the first-buffer helper has no linked fields, so its thirteen
differences cannot be explained by address rebinding or accepted as a slice.

## Receiver and reader register follow-up

The file-construction graph exposes an upstream dependency behind the smaller
constructor gaps. An ordinary post-base stride snapshot is optimized away:
controller48/all2/full27 is unchanged. A natural refill member likewise leaves
the complete canonical results unchanged: refill569/570/all8/full536,
base116/119/all3/full94, controller48/all2/full27, play132/133/all5/full18,
update544/543/all6/full444 and reset220/223/all4/full174. These are diagnostics,
not exact acceptance. The interface trial is discarded when it provides no
code-generation improvement; do not force a receiver register.

Native base119 saves EBX, moves its ESI receiver into EBX before refill and
restores EBX. Candidate base116 instead pushes that receiver as a third stack
argument. The complete three-byte size gap is this actual calling protocol,
not missing allocation padding or a guessed shorter constructor boundary.

The native192-byte reader takes ESI decoder and EAX requested bytes, with
destination/read-output pointers on the stack and RET8. The canonical160-byte
candidate instead takes those pointers in EDX/EBX and uses RET. Its output
pointer occupies the register the native refill uses for its persistent
receiver. Native reader needs EBX/EBP scratch values in its memory-range check,
then reloads the output pointer after memcpy. The candidate reuses its computed
end address and holds that output in EBX. Recover the reader's complete code
and actual protocol before changing caller bindings or accepting equal sizes.

The reader's natural member form also leaves all these complete results
unchanged, including reader160/192/all2/full185. Separate trials of TH10's
parenthesized `size - (cursor - start)` unsigned clamp and ordinary byte-pointer
range/difference expressions canonicalize to that same complete result.
Replacing all five derived field assignments with a normal member initializer
list likewise leaves controller48/all2/full27 unchanged. These interface,
expression and initialization variants were discarded; source/probe/recipe
bytes are restored exactly to the verified file-path checkpoint. Accepted
thread177/file-init214/file-create713 owners were preserved in the interface
trial graphs. No new exact credit follows from these exclusions.

The concrete open issue is the reader's two extra register parameters and its
frame/register allocation, with the resulting refill receiver and caller
protocols. Do not repeat the discarded forms, infer a new compiler profile from
matching sizes, or force the desired registers. Keep unsigned32-bit wrap,
both native callers and complete source/producer comparisons separate from
original nominal source/type hypotheses. Fake formals, volatile spills and
hand-written stack/register controls remain disallowed.

## Comparison scope

Every exact owner passes cold complete primary-source public PDB ownership,
PE/MAP/PDB identity, current source/header/tool/producer receipts and exhaustive
linked-field replay. These are independent owners even though their natural
bodies were previously present only as uncredited producer support. Existing
accepted source and producer inputs are unchanged. No Oracle implementation was
modified. Private span/CFG/data reviews, cold logs and canonical reports are in
`.analysis/music-decoder/`; current images are under `build/match-linked/MusicPlayback`
and `GetBuffer`. Audible playback, decoder runtime validation and whole-game
linkage remain open.
