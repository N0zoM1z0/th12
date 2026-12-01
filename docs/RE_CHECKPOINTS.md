# Reconstruction checkpoint reference

These bounded subsystem checkpoints were retained from the handoff at the
2026-12-02 transfer. They preserve source contracts, exact/frontier results and
rejected hypotheses; they are not a current task queue or a promise that raw
artifacts remain on disk. Read [the current handoff](RE_HANDOFF.md) for the
latest work and selected replay scope. Ledgers and recipes remain authoritative;
[generated progress](PROGRESS.md) supplies aggregate counts.

## Counter checkpoint

`UpdateSessionHostLives` and `UpdateSessionHostBombs` now cold-compare their
complete210/213-byte primary PE/MAP/PDB owners with zero differences and
exhaustive empty linked-field lists. Capture the fragment VM before calculating
the short event, then callback, advance index and publish the event. Both units
are accepted in the ledgers. No shared header or historical cohort changed.
See [the counter finding](KNOWLEDGE_BASE.md#host-counters-and-quantized-reference-input).
The adjacent `ResetSessionBombStock`00422F60/37 is also now complete exact,
with all four actual linked fields. Its variable settings input naturally uses
EAX; it resets passed storage but refreshes using global stock/fragment fields.
Replay `reset-session-bomb-stock` after edits to its separate TU. Remaining
stock acquisition/fragment updates now have complete source in
`SessionStockAcquisition.cpp`, with four frontier units. Current complete results:
life76/76/all7/full36, life fragments61/64/all5/full58 (3 missing), bomb56/56/all5/
one byte at+20, bomb fragments112/112/all9/one byte at+51. Both bomb gaps are the
actual sound provider's ECX-versus-native-EDX input; neither is accepted exact.
The fragment owner must use the entry stock snapshot. `/Ob2` and shared inline
award variants gave109/112 and were discarded; `/Ob1` is retained. The real
event/VM/factory graph restores the life owner size and private event inputs,
but its ESI shrink-wrap and the life-fragment scratch frame remain open.
Select all four `grant-session-life`, `add-session-life-fragments`,
`grant-session-bomb`, `add-session-bomb-fragments` units after TU edits. See
[stock contracts and complete results](KNOWLEDGE_BASE.md#stock-acquisition-and-fragment-exchange-owners).

## Sound-manager checkpoint

`StopSoundManager`00453030/173 is complete normal-COFF exact with all13
relocations. `ResetSoundManagerEffects`00453CD0/187 is complete primary
PE/MAP/PDB exact with all6 fields and the real normal-COFF stop provider. Worker
wait predicates, global-versus-passed manager storage, signed setting bytes and
all float rounding points are preserved. Select only `stop-sound-manager` or
`reset-sound-manager-effects` after changes to their separate TUs; when the
stop provider changes select both. No historical sound/VM cohort was rebuilt.
See [the exact contracts](KNOWLEDGE_BASE.md#exact-sound-manager-worker-stop-and-effects-reset).
The wave-chunk finder453620/71 is also complete exact with its actual strncmp
field and native ECX/EAX/EDI/stack inputs from four meaningful source arguments.
Select `find-sound-wave-chunk` after TU edits. It preserves unchecked chunk
stepping, output-before-compare and the real caller window (header length-12).
The effect loader454580 is now complete exact:796/796 and all39 fixed linked
fields. Parser71/all1 and log211/all12 support remain completely zero-difference
in this producer. Retain the parser's four meaningful source inputs in
**data/output-size/remaining/tag** order; its native ABI stays ECX/EAX/EDI plus
stack tag, and both real loader calls now match. The earlier source order kept
the callee exact but left12 caller bytes; a saved-length decrement trial gave
777/796 and was discarded. Preserve the single data pointer capture and fresh
descriptor/index after free. See [loader contracts](SOUND_EFFECT_LOADING.md).
Select `load-sound-effect` after its TU edits, and also `find-sound-wave-chunk`
after parser source edits. Both selected canonical owners passed fresh cold
comparisons after the source-order correction. Setup453120/791 now has complete
source and a `setup-sound-manager` frontier:787/791, all28 fields bound,284 full
differing/missing positions including4 missing. Actual loader796/all39,
finder71/all1, logger211/all12 and normal primary-format272/all3 support owners
remain completely zero-difference in this graph. Passed/global storage and
the distinct failure cleanup paths are preserved. Initialization scheduling,
filename temporaries and cold-block order remain open. Failed descriptor,
loop, real-formal-order and TH10 device-helper trials are recorded in
[setup contracts and comparisons](SOUND_MANAGER_SETUP.md); retain VC9 profiles.
Setup and worker now supply one another's actual context: select both
`setup-sound-manager` and `sound-manager-thread` after edits to either TU or
`probes/sound-manager-thread-context.cpp`; also select `start-sound-manager`
after startup/callback declaration edits. See [worker contracts](SOUND_MANAGER_THREAD.md).
The next resource owner, `ReleaseSoundManager`453500/275, is now complete exact
with all25 fields. Ordinary inline release/delete of the captured owner restores
the native capture-after-null-test boundary; direct manual forms gave274/275/
all25/full81 with1 missing. Actual close-prepared154/all4 and stream-stop129/
all1 support remain completely zero-difference. Preserve the unconditional
record/60-buffer/49-data phases, owner-conditional16 loaded-music slots at+18C0,
unguarded silence Stop, stale playback aliases and timer1 argument. Select only
`release-sound-manager` after its separate TU edits. See
[release order, ownership and comparison](SOUND_MANAGER_RELEASE.md).

`SoundManagerThread`4530E0..453118 is now a reviewed57-byte/14-instruction
inventory/source owner and complete primary PE/MAP/PDB exact with all7 fields.
Three preceding/seven following INT3 bytes, both loop edges, actual CreateThread
address reference and no external interior entry were independently reviewed;
origin remains indeterminate. The worker consumes no formal/result, ignores
Setup's result, waits Sleep(1) while global stop state is0, then writes finished1
and plain RET. Startup now explicitly casts this no-argument/void callback;
its canonical normal-COFF66/all8 and full linked support body remain exact.
Both selected graphs retain worker57/all7, loader796/all39, finder71/all1,
log211/all12 and normal primary-format272/all3 complete zero-difference.
Actual worker context leaves Setup787/791/all28/full284 unchanged. Keep callback
execution/thread-exit status separate from these static results. The provisional
inventory was extended for this real previously omitted owner; use generated
progress for totals. Do not manufacture a DWORD result or unused argument.
Natural manager-member Setup and inline failure-delete follow-ups both gave
the identical complete787/791/all28/full284 frontier with the actual worker and
all exact support preserved. Both were discarded; final source/probe/recipe
bytes are exactly the cold-verified worker checkpoint. See setup trial notes;
do not repeat them or rebuild unrelated caches.

File-music initialization4537B0/214 is now complete exact with all11 fields
in `initialize-file-music-stream`.
The actual CreateFileMusicStream4657A0/713 is now complete primary PE/MAP/PDB
exact with all15 fields including its real owner-qualified EH static. An
ordinary local16-notification count and captured buffer length across COM calls
recover the native checked allocation and full713 bytes from675/713/all15/
full636 including38 missing. Bind VC9's actual scalar operator symbols for its
POD-array lowering; do not substitute array-symbol aliases. Both native
boundaries were rechecked read-only and indeterminate origin is preserved.

The caller's direct receiver expression removes the earlier owner spill
(233/214/all11/full224 ->222/214/all11/full29). Separate owner/device guards,
as observed natively and in TH10, then restore early failure and the final
status epilogue, recovering complete214/all11 exactness. Both new canonical
owners pass selected cold strict comparisons with fixed private conventions.
Select `initialize-file-music-stream` and `create-file-music-stream` after edits
to this actual caller/creator graph.
Decoder-open164/all5, close154/all4, streaming-thread177/all7 and stream-stop129/
all1 support remain complete zero-difference. Constructor48/all2 still has27
full differences; its native input labels are corrected to EDX self/EAX decoder/
ECX bytes from actual465A0F. Base constructor116/119 and refill569/570 remain
open. See [full file-music lifetimes and results](FILE_MUSIC_STREAM.md).
The actual parent loader thread42E9B0 now has complete source and a
337/native340/all35 frontier; its three stack-home instructions remain open.
See [loader contracts and scoped comparisons](GAMEPLAY_DOCUMENT_LOADING.md).
Whole-game playback remains open.
The next concrete constructor48 read boundary is post-base-call: native
captures stack stride into ECX before zeroing four state fields, then publishes
vtable and stride. Candidate reads stride later into EAX and publishes stride
before vtable. Inspect an ordinary early stride snapshot in that constructor;
select its `music-controller-constructor` unit plus both file producer units
after shared MusicStream.cpp edits. Keep all48 bytes and corrected actual input
roles; do not force a register or count equal sizes as acceptance.
Constructor stride snapshot and a full natural member-initializer list both
leave48/all2/full27 unchanged. Natural refill/reader member forms and unsigned
parenthesized/byte-pointer clamp variants likewise leave the complete playback
frontiers unchanged. They were discarded and all source/probe/recipe bytes
restored exactly to the verified file-path checkpoint. See
[register/caller exclusions](MUSIC_PLAYBACK.md#receiver-and-reader-register-follow-up).
Native base119's three extra bytes are its EBX save/move/restore protocol for
refill, versus candidate116's pushed stack receiver. Native reader192 uses
ESI decoder/EAX count and two stack pointers/RET8; candidate160 additionally
uses EDX destination/EBX output and RET. Recover that actual frame/protocol
without fake ABI declarations or volatile spills; do not repeat the above
forms.

Memory startup453AE0/277 and its actual CreateMemoryMusicStream465AA0/665 now
have complete native-bound recipes and source mappings. Startup is complete
exact277/all29, including its external file-mode tail jump. Typed cache fields
at+1880/+18C0/+1900/+1940/+1980 restore the native late byte-count read and remove
the getter version's EBP save/restore (280/277/all29/full269 ->277/all29/full0).
Preserve the fresh cached-record argument after CreateThread, wrapped duration
calculation, late owner receiver and partial event/thread publication on failure.

Memory creation is complete exact665/all11 including its actual owner-qualified
EH static. Share the ordinary inline memory-bind operation with the standalone
43-byte entry; the original wrapper call gave649/665 plus an extra unmatched
field. Preserve local count16, the buffer-length snapshot across COM, partial
decoder initialization and native failure lifetimes. Source reuse does not add
the file path's close-on-stop setup. See [the full memory contracts and selected
replay scope](MEMORY_MUSIC_STREAM.md). Select both new units after this context
changes, plus the binding/file/thread providers actually affected by an edit.
Do not repeat unrelated historical cohorts. Constructor/base/refill/reader
private-protocol gaps remain separate.

Preload4538E0/505 now has a complete source mapping and45-field recipe, with
strict complete cold zero differences. Native receives EAX name plus stack
index/RET4. Preserve distinct archive/filename storage, copy-before-disable,
unchecked I/O, partial cache states and inline-open-failure versus generic
allocation/success unlock paths. Retain track index and reload global record
table+1984 at offset, allocation length, read length and final publication reads.
The small ordinary PreparedTrackBytes accessor, independently called before
malloc and ReadFile, restores the final native temporary schedule, following
TH10's analogous source clue while retaining TH12's own VC9 profile.

Initial467/505/42fields/full341 -> generic lock inputs481/505/42/full201 with
all bytes before+302 exact -> fresh table expressions505/505/all45/full54 ->
size accessor505/all45/full0. The new probe keeps meaningful independent runtime
and index inputs to maintained RuntimeCritical.cpp, preventing slot2 pruning;
no unused formal or register directive is involved. Runtime leave431800/37
still has one commuted scale-one SIB byte at+31 and receives no exact credit.
See [preload contracts and selected scope](PREPARED_MUSIC_PRELOAD.md). Select
`load-prepared-music`, `start-prepared-music`, `create-memory-music-stream` and
`music-streaming-thread` after this actual preload/context change.
All four selected canonical comparisons pass, and preload505/all45 is accepted.
Historical startup/memory roots still give preload support491/505/all45/full269
and specialized runtime32/37/all1/full25; preserve the independent generic lock
operation in the505-byte canonical context. Do not confuse those support views
with its accepted primary or regressions of startup277/memory665/thread177.

The meaningful renderer-owned acquisition member is now complete exact:
Acquire45FE60/124/all8, gameplay loader42E8F0/89/all10, actual script extension
412DD0/238/all5 and title initializer43F3D0/275/all15 all pass independent cold
primary PE/MAP/PDB comparisons. The receiver reads its own document slots and
is forwarded to BeginLoad; the global inline entry delegates to it. LTCG
naturally recovers EAX renderer/ECX slot/EBX filename, with no unused formal,
register forcing or layout change. Bounded actual-source examples also check
cached and miss acquisition through a second renderer while preserving global
slots. See [receiver ownership](ANIMATION_ACQUISITION_OWNER.md).

The retained do/while preserves native wait ordering. Earlier free-function
124/full69, gameplay89/full2 and filename-first89/full16 trials are historical.
BeginLoad remains450/454/all20/full281 and receives no exact credit. Before
the separate logger correction, the stage resource context was replayed once:
297/297/all11/full165 and strict field-position rejection; do not rebuild its96-support-TU graph merely to fill caches.

A targeted native logger audit finds four frontier bindings across host startup,
host-state and two actor-file initialization contexts incorrectly naming
AppendErrorLog207/464300 at the actual plain AppendLog211/464220 destination.
Both failure paths in host-state share that plain log. Actual source and fixed
binding are corrected together; no accepted recipe contained that mismatch.
Keep semantic callee identity separate from a fixed-address manifest. Host
startup339/all15 and actor-file startup248/all11 in the host context now pass
complete cold exact comparisons. State loading restores334/334/all21 but keeps
36 full differing positions and strict field-position rejection. Its remaining
cache/index/workspace/score scheduling is documented in
[the state topic](SESSION_HOST_STATE.md). Selected source examples and preserved
existing exact owners are recorded in the receiver finding. All eight affected
real-CRT source drivers pass, including independent-renderer cached/miss cases
and both state-failure error-flag sentinels. The six new canonical units are
accepted; generated progress is current. Rebuild only the selected context when
its disposable artifacts have been removed.

Loader thread42E9B0..42EB03 is now separately inventoried/reviewed340 bytes with
indeterminate origin and a maintained source mapping. Attested read-only span
plus canonical recursive CFG cover97 instructions/340 code bytes, fifteen calls, thirteen local
branches and two RETs. Five preceding/twelve following INT3 bytes; full-PE pointer,
fixed-control and neighbor-control review find no external interior entry.
Startup pointer fields42EBD3/42EBDC reference entry. It reaches file-music
initialization at42EAC1. ASCII initialization401090/391 now has a meaningful
member source: slot2, plain-log failure, three chains4/69/45 and actual VM reset/
sprite0/62h binding. A meaningful AnimationDocumentView::BindSprite(VM,index)
now closes the complete391/all18 primary with zero differences and exact acceptance. It uses
its own data/busy/sprites and changes no layout. The legacy global entry
delegates inline. Both native index-before-VM preparations recover naturally;
canonical binding392/all1 and factory69/all5 remain complete exact. Preserve
TH12's lack of a VM-file write. See [binding ownership](SPRITE_BINDING_OWNER.md).

A raw entry scan finds another real caller: omitted factory401400..401444,
now independently reviewed/inventoried69 bytes/28 instructions with five calls,
two RETs and indeterminate origin. Its complete cold primary69/all5/full0 is
accepted. Actual host automatic VM arrays retain standard VM constructor107
and ASCII constructor115 support, removing the first graph's factory71/69
and extra EDI save/restore. The new bounded real-CRT source driver passes
failure preservation, independent owner/current-global separation, actual
reset/bind/chain behavior, busy binding failures ignored, and both factory
outcomes/owned cleanup. Whole-owner constructor clearing still overwrites VM
sprite defaults. See [ASCII contracts and evidence](ASCII_INITIALIZATION.md).

The drawing callbacks4014D0/9 and4014E0/7 remain complete normal-COFF exact;
only the new caller graph compiled them as actual support, without replaying
historical canonical owners. Select their two canonical units only after actual
shared source/header changes. Overlay402030/101 now has complete exact source
with all11 linked fields. Text pass401790/340 now has complete source/all23
fields and six real counter/cache stack-home differences; no exact credit. See
[pass contracts](ASCII_TEXT_DRAWING.md) and [overlay proof](ASCII_DRAW_CALLBACKS.md).
The thread now has complete natural source and all35 native linked fields.
Its retained shared conditional failure block gives337/native340, all35 fields
role-bound,323 full differing/missing positions including3 missing. Native
PUSH ECX+0 and POP ECX+195/+338 are absent; all94 remaining instruction/operand
records align in a separate structural diagnostic. Strict size acceptance
rejects it, with no exact entry added. Source declares the observed no-formal/
status0 body; startup explicitly converts its address to the CRT callback type.
The original nominal type and thread runtime behavior remain unproved. Final
six real-CRT source examples pass. Startup238/all10 and both10-byte/one-field
callbacks retain complete cold exactness. Update/draw manifests now exhaustively
bind all6/all4 fields; their complete frontiers are83/83/full50 and99/109/full89
(10 missing). The independent117-byte creator context was not replayed because
its producer inputs did not change. See
[full loader/document contracts and trials](GAMEPLAY_DOCUMENT_LOADING.md).

## Score/compression checkpoint

The complete compressor0044C3F0 now has maintained source in
`ReplayCompression.cpp` and a frontier recipe `compress-replay-data` rooted at
the actual score saver. It is no longer declaration-only. No new exact unit
was accepted at this checkpoint; `matches.csv` is unchanged.

| Owner | Candidate / native bytes | Complete current result |
| --- | --- | --- |
| Compressor0044C3F0 | 793 / 795 | All27 fields bound;435 differing/missing positions, including2 missing |
| Score saver0043D2E0 | 637 / 639 | 36/native37 fields;224 differing/missing positions, including2 missing |
| Score reader0043D140 | 388 / 405 | All8 fields;286 differing/missing positions, including17 missing |
| Record initializer0043CE00 | 169 / 169 | All5 fields;18 differences, stage-versus-name induction |
| Metadata0043CEB0 | 215 / 215 | Accepted exact, all16 fields |
| Constructor0043CF90 | 132 / 132 | Accepted exact, all6 fields |
| Factory0043D050 | 96 / 96 | Accepted exact, all5 fields including actual EH static |

The three nonexact primaries above are rejected by strict comparison. Complete
role-bound diagnostics retain candidate-relative local destinations and all
actual external bindings; matching sizes or prefixes grant no exact credit.

Final cold compressor support extents are completely zero-difference: reset52/
4fields, search416/19, delete79/7, splice80/8, replace134/15 and predecessor49/3.
Actual saver support checksum79/0fields, gather284/3, open180/17, write88/8 and
error-log207/11 also compare completely. Reader-support metadata, constructor
and factory remain zero-difference. Support diagnostics do not add primary
acceptance. Historical helper profiles/recipes were preserved.

Search has two meaningful logical source arguments, `__stdcall` position and
output pointer. Linked inputs are EDX plus one stack pointer (RET4); incoming
ECX is not a formal. Splice/replace likewise have ordinary two-argument source
signatures, separately from their linked ESI/EDX and EAX/EDX conventions. The
ledger's former fake unused search parameter and empty private signatures
were corrected. Do not reintroduce them to select registers.

The compressor preserves allocation failure state, integer EOF distinct from
FFh, an8192-byte ring,18-byte lookahead, real tree deletion/replacement and the
native omission of a final partial-byte flush. Full format/state/boundary and
failed-profile notes: [compression](REPLAY_COMPRESSION.md). Register allocation,
stack/longest-match layout and packing schedule remain open. Discarded direct
helper/inlining/type/loop variants are documented; do not repeat them blindly.

The historical `SaveReplayRecording` name describes score serialization here.
Keep the **actual reader** in its producer: it preserves both real checksum
lengths and all first411 native bytes. Without it, the complete saver has309
rather than224 differences. Remaining I/O caches WriteFile's IAT in ESI instead
of native direct IAT calls with ESI payload length. Explicit write blocks do
not close it. SharedFile support-only `/Ob2` must not replace its historical
primary profiles. Reader guards/do-while/EH-only variants do not close its
shared-exit and argument-scheduling frontier.

Workspace allocation is1EDFCh: prefix8, **seven**45F4h records and448h metadata
at1E9B4h. The older six-iteration flag initializer is not the allocation count.
The seventh record's role and logical name capacity remain unproved; copying
nine name bytes does not prove either. Preserve ignored short writes, repeated
close/unlock and unchecked native parsing. See
[workspace contracts](SCORE_RECORDING_WORKSPACE.md).
