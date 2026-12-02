# Reconstruction checkpoint reference

These bounded subsystem checkpoints were retained from the handoff at the
2026-12-02 transfer. They preserve source contracts, exact/frontier results and
rejected hypotheses; they are not a current task queue or a promise that raw
artifacts remain on disk. Read [the current handoff](RE_HANDOFF.md) for the
latest work and selected replay scope. Ledgers and recipes remain authoritative;
[generated progress](PROGRESS.md) supplies aggregate counts.

Statements such as "next" or "current" describe each recorded checkpoint.
They do not override the transfer status or task selection in RE_HANDOFF.md.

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


## Replay and runtime transfer checkpoint

Retained from the pre-cleanup 2026-12-02 handoff. The following results belong
only to their named source/producer contexts. Topic documents and ledgers take
precedence when later work supersedes them; this section is not an active queue.

Replay menu Update432040/171/all17 and its registered callback432700/10/all1
are complete cold exact. The whole171 bytes include128 code/16 destinations/27
index bytes, all fixed local cases retained. Pause entry432720/299 now has source
but remains299/all19/full27: offset231 sound14 LEA choice plus final snapshots/
return262..295, not an ABI or missing-field repair. Actual bands are0,1..11,
12..19,20..26; larger/default words skip handlers. All52 six-TU real-CRT gate/
map/captured-receiver/reload/timer/exception cases pass. See
[pause/dispatch proof and commands](REPLAY_PAUSE_MENU.md). Select only
open-replay-pause-menu, update-replay-menu and session-replay-owner-update-callback
for their shared19-TU producer. Capture103/all0 and query27/all1 agree in it;
factory176/full11, preparation99/101/full92, end259/full20, timer83/full12 and
sound134/135/full114 remain unchanged. Actual pause caller alone does not close
their frontiers. The new method declarations preserve the old2E0 layout; no
historical lifetime/header cohort replay. Next large state-handler closure can
follow4329A0/3428 (modes1..11), then433BB0/3284 and434900/3240; startup43AE80/
1487, host41D560/1108 and emitter4385B0/1968 also remain independently open.

Render-capture queue4356D0/103/all0 is complete cold exact, with retained native
boundary/origin review and full primary PE/MAP/PDB proof. Preparation435750/101
now has complete source but remains99/native101/all7/full92, native EBP save/
restore and texture-index scheduling open. Explicit index capture plus independent
lookup probe do not resolve that. Same-image actual lookup79/all0 agrees; all14
three-TU real-CRT slot/packet/full-queue/truncation/FPU-control/alias cases pass.
See [contracts and commands](REPLAY_MENU_CAPTURE.md). Select only enqueue-render-capture
and prepare-replay-menu-animation for their shared three-TU producer. Do not
replay historical renderer/menu/binding cohorts. Existing14-TU end-menu results
still use a fixed preparation boundary, not this later source. Actual
caller432720/299 now has complete source above, using preparation and dedicated VM creation;
startup43AE80/1487, host41D560/1108 and emitter4385B0/1968 remain independent.
The adjacent435740/10 texture-index getter is an unaccepted boundary hypothesis.

Replay end menu432850/259 and factory4357C0/176 now have complete source.
Final14-TU cold menu259/all17/full20 remains strict field-layout rejection at
222..254, snapshot scheduling. Actual normal-COFF ScriptBinding restores native
EDI file/RET8 and binder ECX/two-stack-word calls. Ordinary ID value construction
restores publication's temporary extraction/copy, leaving factory176/all11/full11
only0Ch versus10h frame/stack offsets at2/18/62/66/70/74/78/82/98/125/172.
No exact credit, inert local, volatile field or fake ABI. All8 final seven-TU
CRT owner/timer/file/animation/command/global-reload/lock protocols pass.
See [contracts, directed controls and commands](REPLAY_END_MENU.md). Select only
show-replay-end-menu and create-replay-menu-animation for their shared14-TU
producer. Do not rebuild old sound/VM/playback/lifetime cohorts. Actual event102/
all2, lookup79/all0, stop77/all3 and enqueue151/all8 agree; binding223/all5/full208,
publication116/123/all1/full49 and allocation198/200/all6/full186 remain nonexact
in this context. Actual playback391/395/all19/full367 and callback5/8/all1/full7
are unchanged: that provider alone does not restore their ECX frame. Independent
general-factory and file-member controls are excluded and original cold source
fingerprints verified after restoration, without receipt refresh. The
actual432720/299 caller now has source above: PrepareReplayMenuAnimation435750/
101 and4356D0 now have source above. Startup43AE80/1487, host41D560/1108 and
emitter4385B0/1968 remain open.

Playback43B950/395 and its actual callback43C520/8 now have complete ordinary
source. Final two-TU cold reader391/native395/all19/full367 and callback5/native8/
all1/full7 are strict size rejections. Native ECX reservation, EDI save placement
and return paths remain open; do not insert an inert stack word or force ABI.
All18 real-CRT absent-runtime/index/record-count/sentinel/pointer/global-alias/
word-edge cases pass. Playback identifies cursor0/4 and8/C as start/current
record and sample pointers,10 as header and14 as signed index; historical
lifetime names remain physical aliases with an independent typed view here.
See [playback contracts and commands](REPLAY_INPUT_PLAYBACK.md). Select only
read-replay-input-frame and replay-input-playback-callback for this shared
two-TU producer. Historical lifetime/recording cohorts are not replayed.
End-menu service432850/259 now has complete source above and leaves this ECX
frame context unchanged. Startup43AE80/1487 publishes both callbacks and remains a larger source
closure. Host41D560/1108 and emitter4385B0/1968 remain independently unsourced.

Actual input recorder43B7E0/368 now has complete source; separately reviewed
registered callback43C510/7/all1 is cold exact. Final six-TU recorder is369/
native368/all24/full225, strict size rejection. Double FPS temporary restores
the whole native sampling block; float379 source does not bind native double
constant256. Ordinary nested-count/local-chunk control369/all24/full224 is
discarded and the retained original cold fingerprints verify without refresh.
Actual same-image repeat137/all0 and append83/all0 still agree; allocation150/
all2 retains its9 differences. All20 real-CRT input/repeat/sample/rollover/
exception cases pass. See [recording contracts and commands](REPLAY_INPUT_RECORDING.md).
Select only record-replay-input-frame and replay-input-recording-callback for
their shared six-TU producer after edits. No historical source cohort replay.
Actual playback43B950/395 now has source above; startup43AE80/1487
publishes this callback and remains a larger source closure. The independent
host41D560/1108 and emitter4385B0/1968 dependencies remain unsourced.

Replay preparation43C590/415, input allocation43CBB0/150 and both append owners
now have complete ordinary source. The selected four-TU cold producer proves
record43C9B0/83/all0 and independently boundary/origin-reviewed sample43CA10/37/
all0 exact. Preparation411/native415/all25/full378 and allocation150/all2/full9
remain strict rejections. Allocation now preserves native EBX owner/EDI stage/
RET; only stack cleanup versus cursor-store ordering at45..53 differs. The
ordinary record-end field-pointer spelling is retained; /EHs primary control
does not change results and is discarded. No fabricated ABI/frame fix follows.
See [preparation contracts, source protocols and commands](REPLAY_SESSION_PREPARATION.md).
Select only prepare-runtime-session-replay, allocate-replay-input-chunk,
append-replay-input-record and append-replay-input-sample for their shared
producer. Do not replay historical shared-header cohorts. Same-image actual
channel93/all1 and cursor51/37 still agree; quantized setter110/all2 retains52
differences. Playback reads cursor+10, runtime gate is Main+564, and snapshot
ownership/global reloads remain distinct. Actual recorder43B7E0/368 now has source
above, using record append and block allocation; larger allocator
callers43AE80/1487 and43BC10/1856 remain unsourced. Host suspension41D560/1108
and emitter refresh4385B0/1968 are still independent source dependencies.
All14 recording/playback/global-reload/exception and append real-CRT cases pass;
the existing small four-TU replay lifetime driver also passes with the shared
chunk-layout change. Historical replay cohorts are not rebuilt.

Runtime score/extend420E70/276 now has complete ordinary source and two scoped
cold contexts: independent17-TU and actual-caller33-TU. Both give268/native276/
all19/full258, eight missing bytes and strict size rejection; their normalized
candidate bytes are identical. Source preserves equal-score step, signed pursuit,
high-score0/84-to88 publication and native flag4/test, then one threshold grant
and a fresh index increment after callbacks. All22 four-TU real-CRT score/stock/UI
cases pass, with full settings/three-host shadows and redzones. See
[contracts, data obligations and commands](RUNTIME_SESSION_SCORE.md).
Select only update-runtime-session-score and update-runtime-session-score-caller-context
after score/probe changes. The canonical runtime Update17-TU recipe is not replayed
for this separate caller control.

The first262/276/all18 source is excluded; ordinary += and branch-specific index
reads restore all19 fields, but cached-score accumulation and register-save/copy
differences remain. Outer event-domain probe control changes neither score268
nor dispatcher828/bounds check; it is discarded with original cold provenance
verified, not refreshed. Same-image caller remains989/all101/full528, exact
node68/all2/callback10/all1, life76/all7/full36, dispatcher828/960/all40/full901,
sound134/135/all9/full114 and host lives210/all0 zero. Actual VM execution context
can instead restore dispatcher884/960/all42/eleven factory sites; provider/TU
ownership remains open. Both indexed bases begin1000000000, but complete data
bounds/valid index domains are unaccepted. No score exact credit is granted.
Replay preparation43C590/415 now has source above; host suspension41D560/1108
and emitter refresh4385B0/1968 remain independent source closures.

Runtime session Update4227C0/989 now has complete ordinary source, plus exact
node clearing421BF0/68/all2 and registered callback422BD0/10/all1. The callback
fills an independently reviewed inventory gap, with actual startup publication
422012. A separate78h physical projection preserves the existing lifetime owner.
The selected17-TU cold Update is989/all101/full528 and fails strict field-layout
comparison; natural EBP/aligned50h frame, private EDI receiver and first145 bytes
agree. Required-chain ordinary member993/989/all101/full774 is excluded, and
retained source provenance verifies against its original cold producer without
receipt refresh. All22 update and empty/mutable node-list real-CRT cases pass.
See [complete contracts and scoped commands](RUNTIME_SESSION_UPDATE.md).
Select only update-runtime-session, clear-session-owned-nodes and
runtime-session-update-callback for their one shared producer after primary
changes. No historical runtime-session/lifetime cohort replay is needed.

The actual caller does not close ECX preservation: same-image reset322/324/all10/
full264, emitter cleanup78/all2/full2 and reference suspension29/31/all2/full29
remain unchanged. Actual owner suspension30, mode30, worker Stop101/all3,
event102/all2, release66/all2, host lives210 and timer Set59/all1 fully agree;
Advance83/all4 retains12 differences. Score/extend420E70/276 is now supplied above;
replay preparation43C590/415 now also has source. Host suspension41D560/1108 and
emitter refresh4385B0/1968 remain open. Native frame differences remain open; do not insert
an inert stack word or force private registers.

ScriptViewer update40EE80/1228 now has complete ordinary source and full native
comparison. The selected cold body binds all78 fields and differs only at36
positions601..639 in spawn-parameter/name scheduling; no exact credit. Selection
pointer helpers and a typed16-byte tail restore all other bytes. Capture-name
54-difference, inline initialization36-difference and vector1244/1228 controls
are excluded. Its registered callback40F650/5 is complete exact, all1 field.
Independent cold owner suspension40E810/30/all0, runtime mode40F720/30/all0 and
worker start464CB0/56/all2 are also complete exact. Actual Stop101/all3 agrees;
name cleanup83/all2 remains zero in the update image. Reference suspension
40EA10 stays29/native31/all2/full29, missing native ECX save/restore. The other
calls are in now-sourced4227C0 above, whose real context leaves it unchanged. See
[update contracts, source protocols and selected commands](SCRIPT_VIEWER_UPDATE.md).
Only update-script-viewer and script-viewer-update-callback share the47-TU
producer; the four new services have their own three small producers. No old
header cohort is replayed for the new member declaration. The20-case CRT driver
covers enumeration discrepancies and table replacement, physical input overlay,
selection/global reloads, spawn/release order, captured pool and worker states.
The actual79-TU CreateSecondaryActor412990 graph has now been cold-tested:
Update1228/all78/full304, strict field-layout rejection; actual factory610/native582,
callback5/all1 zero. It does not close the spawn block. Keep the unchanged canonical
47-TU recipes and their historical results; the alternate graph is separately
retained as update-script-viewer-with-factory and needs its own future cold build
before comparison. No new receipt is claimed for the separated path. Reset436100/324
and cleanup435900/78 now have complete source and a separate selected context;
see [reference reset](SESSION_REFERENCES_RESET.md). Host suspension41D560/1108
and emitter refresh4385B0/1968 remain concrete unsourced dependencies.

Reference reset's final selected11-TU cold context gives cleanup78/all2/full2
(only47/48: EAX versus native ECX second-ID load/push) and reset322/native324/
all10/full264 including two missing bytes. Reset lacks native ECX entry/exit
preservation and differs in UI argument scheduling. Actual same-image event102/
all2, release66/all2 and life counter210/all0 fully agree. Increasing-index plus
pointer progression closes cleanup's latch and initialization order; using its
existing second-ID member leaves the final two bytes unchanged. Do not force
registers or insert a stack word. Select only reset-session-references and
clear-session-reference-emitter-animations after edits, then run their three-TU
CRT driver. The actual989-byte caller4227C0 is now supplied above and leaves
these frontiers unchanged; host41D560 and emitter4385B0 remain larger open owners.
An additional bounded inventory follow-up is the cleanup/constructor gap:
435950/11,435960/11 and435970/11 return references+988/+9A0/+9AC;435980/19
updates flag2 using native EAX owner/ECX input. These are unaccepted entry
hypotheses, not constructor padding. See the knowledge-base gap note before
boundary/origin/source work; direct entry callers are not yet found.

ScriptViewer Draw40F350/768 now has complete source; its registered callback
40F660/10 is complete exact, all1 field and every byte. Actual chain-element
address/context publication restores EDI preservation; direct-only callers give8/
10 and are excluded. Final Draw768/all59/full408 is strict field-layout rejection:
separate4+4 cursor-argument cleanup shifts later blocks by3, with different return
scheduling, despite equal total extent. The final void/int preview helper controls
have the same diagnostics; do not repeat them alone. All thirteen real-CRT state,
ASCII/master/selection reload, color, rounding and renderer protocols pass. The
late-renderer source control fails at the expected exit42. Final same-image actual
small formatter103/all4, ordinary formatter80/all4 and queue207/all0 fully agree.
See [drawing contracts and scoped commands](SCRIPT_VIEWER_DRAWING.md). Select
only draw-script-viewer and script-viewer-draw-callback for one shared producer.
Update40EE80/1228 and callback40F650/5 now have source as above; the callback
is exact. Their real caller graph can inform the remaining draw frontier. Startup's separate frame
frontier remains open; its historical producer need not replay for this new TU.

Small-font formatter401720/103 is now complete exact, all4 fields/every byte,
in its first selected cold context. Same-image actual queue207/all0 and ordinary
formatter80/all4 agree. Preserve unconditional requests[count-1].font=1 after
QueueText: full-capacity rejection still stamps the last existing slot. The three-source
real-CRT mixed-varargs/count/option/capacity protocols pass. See
[queue contracts and scoped commands](ASCII_TEXT_QUEUE.md#small-font-formatter401720).
Select only format-small-ascii-text for this new TU. The actual Draw40F350/768
caller and callback now have source as above; its full native EDI receiver is
preserved, with the remaining draw scheduling frontier explicitly rejected.
Update callback40F650 is5 bytes (tail40EE80), not7. No historical header cohort needs replay for the new member declaration.


Viewer construction40EA30/155, registration40EAD0/195 and factory40EDF0/68
are now complete exact, all4/10/5 fields and every byte. The same selected cold
primary image preserves name cleanup40E850/83/all2 and parent40EBA0/462/all47.
Real worker, selector3C/114/1EC and VM2C8 construction precede the790h clear,
flag2 and publication. Registration shares the existing table4AEBF0/slot4B452C,
resets stage globals, preserves OR3 flags and priorities5/46, and publishes chains
after actual registration. Allocation exceptions preserve the native partially
published owner. All five new real-CRT creation protocols pass; the seven
cleanup/reload/member/unwind protocols pass with actual parent construction.
Full parent handler27/all3, FuncInfo36, map16, worker/VM thunks11/14 and actual
worker16/all2, VM34/all1, Stop101/all3 and VM constructor107/all1 agree.
See [creation proof and scoped commands](SCRIPT_VIEWER_CREATION.md) and
[lifetime proof](SCRIPT_VIEWER_LIFETIME.md). Select only these five units for one
shared producer after its primary/header changes; no historical cohort replay.
The drawing owner and callback now have source as above; the callback is exact.
The update and its tail40F650/5 now have source as above; the tail is exact.
Startup's separate frame frontier below remains open.

Script-viewer startup40ED80/111 and its loader40ED70/10 now have complete
ordinary source and a shared selected cold context with all seven actual
factory/selection graphs. Startup109/111/all11/full102 and loader8/10/all1/full8
are strict size rejections. Full normalized instruction sequences differ only
by absent entry PUSH ECX/exit POP ECX in each. Native preserves incoming ECX;
the cause must not be assumed to be inert padding. No exact credit. All nine real-CRT
order/reload/selection/failure-return/exception cases pass. Removing seven factory
probe callers, actual _beginthreadex callback escape and ordinary member form
leave the frontier unchanged; member normalized code is identical. Reference
initializer1568/1557/all43/full1502 and factory150/151/all7/full122 also remain
unchanged. See [startup contracts and scoped commands](SCRIPT_VIEWER_STARTUP.md).
Select only initialize-script-viewer-managers and load-script-viewer-managers
for its shared producer. The790h name cleanup and destruction are now exact
as described above.
The actual constructor, registration and factory are now exact in the separate
shared lifetime context above. Investigate the real update/draw owners before
frame/profile tuning; no inert stack slot is valid.

Owner43c4 construction406850/47, registration406880/173 and factory406B20/105
are now complete exact, all3/6/7 exhaustive fields and every byte, in one cold
primary ownership TU. The constructor fills a recovered inventory gap after
independent boundary/origin review. Real timers and VM4C precede the524h clear,
flag2 and publication. OR3 chain flags and priorities17/35 differ from nearby
owners. Same-image actual VM107/all1 agrees; the full destructor stays482/all45/
full27. See [creation contracts](SESSION_OWNER_43C4_CREATION.md). Select only
construct-session-owner-43c4, initialize-session-owner-43c4 and
create-session-owner-43c4 for the single shared producer, then its CRT driver.
The now-sourced caller40ED80/111 is the script-viewer manager startup, corroborated
by TH10's ScriptViewer::InitializeManagers: selected filename34/114, program
subroutine count into selection1EC, moves1/-1 and state30=1. Its complete cold
result is above; callback406BB0/7, draw facade406BC0/6 and
update406CE0/232 remain next-work candidates rather than accepted units.

Reference startup435AE0/1557 and factory436410/151 now have complete source.
Initialize is an ordinary member of the actual C59Ch owner. Selector50/54 and
power90/94 fields project the same existing settings object, with a shared error
exit and actual factory-only initializer edge. Current cold initializer1568/
1557/all43/full1502 (11 extra) and factory150/151/all7/full122 (1 missing) are
strict size rejections. Native EDI/RET versus stack/RET4 remains the initializer
frontier; factory cookie-frame/receiver layout also differs. No exact credit.
The full same-image constructor266/all10 and its EH/member/helper closure agree.
Factory FuncInfo36/map8/cleanup11 agree, but handler27 differs at6/9 after all3
fields bind. The nine-source real-CRT driver passes cache/load/failure/delete,
selector mutation, fixed-point truncation/wrap, all boxes, pre-bind bytes, busy
binding, both timer states and new failure. See
[startup contracts and bounded controls](SESSION_REFERENCES_INITIALIZATION.md).
Select only initialize-session-references and create-session-references for one
shared producer; run the scoped CRT driver. No historical header cohort is
replayed for the declaration-only owning-header change. TH10's derived vector
arithmetic value-type control exchanges two x87 operand loads only; factory
normalized code is identical and the receiver/frame frontier remains. The real
40ED80/111 startup caller now has source but leaves this frontier unchanged;
its406B20/105 factory is exact as described above.
Constructor-TU free nonthrowing visibility removes mixed-context destructor EH
stores, returning417/native415/all32/full143; slot-pointer/helper controls do not
close the two-byte address-materialization difference. No control is retained.
Private ABI/profile forcing remains excluded.

Configuration loader437680/162 is now complete exact on its first scoped cold
build: all5 fields/every byte, including14 internal alignment bytes. Ordinary
source with the actual resource loader naturally gives ESI owner/EAX filename.
The real-CRT driver passes failure/empty/two-group/signed-sentinel/four-table
fixup and byte-preservation examples. TH10's typed fixup pattern was consulted;
TH12 retains its own268h group location and behavior. See
[configuration contracts](SECONDARY_SHOT_CONFIGURATION.md). Select only
load-secondary-shot-configuration after loader/header/root changes. The next
owner remains initializer435AE0 and factory436410; their actual configuration
dependency now has source and complete exact codegen.

Reference drawing437600/84 and registered callbacks437660/7,437670/10 now have
complete source. Update facade7/all1 is complete exact normal COFF; its actual
stack/RET4 service436BA0/2652 remains unsourced. Both callback inventory gaps
have full canonical boundary/reference and indeterminate-origin review. The
drawing graph supplies the actual VM drawing providers and preserves the
renderer snapshot before VM offset writes. Drawing and its callback share one
primary source/image, so select both for one cold producer; update-only changes
select session-references-update-callback. See
[drawing contracts](SESSION_REFERENCES_DRAWING.md) and the retained
[initializer/factory observations](SESSION_REFERENCES_INITIALIZATION.md).
Current drawing84/native84/all5/full50 is strict field rejection; callback5/
native10/all1/full10 is strict size rejection. Source-level early renderer
capture is byte-identical under VC9; no volatile/register forcing was added.
The full actual drawing providers restore the correct EAX VM/stack renderer
service edge, but the owner remains ECX rather than native EAX. Source the
actual initializer/chain graph next; do not repeat the small provider controls
or capture hoist alone.
The current three-source CRT drawing/callback driver passes, including the
explicit renderer-read observation; one old late-read source control fails
with expected exit42. These bounded source protocols do not close the remaining
codegen or original-game runtime gates. Generated families are removed after
terminal verification; cold-build only the next selected owner.

The immediate ASCII formatter now has complete exact source. Its real caller
graph restores the request renderer's native0Ch local frame and reduces its
full diagnostic differences; the request remains nonexact. This is the current
checkpoint, superseding the earlier1588-difference request context.

| Native owner | Current complete comparison |
| --- | --- |
| FormatAndDrawAsciiText4020A0/254 | Exact, all4 fields and every byte |
| BindAsciiGlyphSprite402390/90 | Exact, exhaustive empty field list |
| DrawAsciiTextOverlay402030/101 | Exact, all11 fields and every byte |
| DrawAsciiTextPass401790/340 | All23 fields; six differences at24/34/89/221/225/242 |
| DrawAsciiTextRequest4018F0/1848 | Candidate1840, all63 fields (18 local),1351 differing/missing positions including8 missing; strict size rejection |

The earlier five selected cold producers completed. Their formatter driver
passed; the current three-source grouped/immediate real-CRT driver also passes; unchanged request/pass/overlay fixture sources were
not rerun. Source presence, lower rendering and original-game runtime remain
separate. See [immediate contracts](ASCII_IMMEDIATE_TEXT.md) and
[request details](ASCII_TEXT_REQUEST.md). No profile or ABI workaround was kept.

The grouped-number caller4021A0/245 now has complete source and its own scoped
recipe. Cold245/native245/all10/full148 remains nonexact: strict field offsets
reject candidate104h locals and million-branch-only EBX save versus native110h
locals and entry/exit EBX save. The real immediate/request/geometry graph does
not change its body; isolated260-byte buffer spelling only gives108h locals and
was discarded. Real-CRT grouped/immediate source examples pass. Preserve signed
thresholds, exact formats and the native>=1e9 uninitialized-buffer path. See
[grouped contracts](ASCII_IMMEDIATE_TEXT.md#grouped-number-caller).
43DEC0/872 now has complete popup drawing source: cold primary854/native872,
all21 candidate fields bound against22 native, full777 including18 missing;
strict size guard rejects it. The actual13-slot/80Ch owner preserves the10-slot
publisher distinction, fractional spacing, age/marker glyph selection, signed
squared-distance alpha and reference snapshot/reload. The real reference writer/
caller context is the next question; this graph reads but does not write4B4514.
The update body43DE10/162 and its callback43E230/7 are also recovered inventory
gaps. Updater cold162/all5 differs only at104/106 (slow-clock FPU operand loads);
ordinary operand exchange and += are byte-identical and excluded. Callback cold7/
all1 is complete exact, with genuine ECX-to-EAX43DE10 tail binding. The new
real-CRT source driver covers all13 slots, independent/aliased scales, strict
near-one thresholds, signed truncation,60/61 expiry and integer wrap. See
[update contracts](ACTOR_POPUP_UPDATE.md). Update/helper/root changes select only
update-actor-instruction-popups and actor-popup-update-callback. No historical
timer or ASCII cohort was replayed.

A bounded tracked-extent write scan identifies the real4B4514 writer at435A8C:
constructor4359A0 clearsC59Ch storage before publication;436270 clears the pointer
on destruction. The actual registered drawing edge now exposes/calls fastcall
43E240 and links its exact normal-COFF source; drawing854/all21/full777 and
callback7/all1 are unchanged. One bounded /GL callback-provider control also
produces identical complete drawing bytes and a zero-difference7/all1 support
facade. The maintained normal recipe/family were restored and verified. Do not
repeat the partition switch alone. Popup initializer43DB40/230 is now complete
exact: first cold primary/all9 and every byte agree. Real callbacks/priorities
15/43, ASCII file publication, VM Reset and explicit VM-file/sprite196 binding
are preserved. Its source driver passes using real chain/VM/binding sources and
explicit allocation/callback fixtures, including busy binding failure. Both
support callbacks stay7/all1/full0; the update support still has its two104/106
differences. Select only initialize-actor-instruction-popups after initializer/
root edits. See [initializer contracts](ACTOR_POPUP_INITIALIZATION.md).

Creator43DD50/117 is now complete exact, all7 exhaustive fields/every byte.
The actual80Ch owner constructs VM18 and13 popup members, clears the complete
allocation, sets flag2 and publishes before unchanged Initialize; native
failure/delete semantics remain ordinary C++. In this same cold graph the
actual initializer230/all9, VM constructor107/all1, parent273/all23 and its
full EH/member cleanup closure also agree. Creation source examples pass;
all three current creation/lower/session real-CRT drivers pass. Creation-only
changes select create-actor-instruction-popups; see
[creation contracts](ACTOR_POPUP_CREATION.md).

Parent43DC30/273 is now complete exact in its scoped lower ownership graph:
all23 fields/every byte, stack receiver/RET4, full handler27/all3, FuncInfo36,
unwind map8, ECX member18 cleanup11/all1 and actual VM destructor34/all1 agree.
The real CRT free nonthrowing contract removes the extra EH-state store;
actual Stage8+3 VM arrays preserve the required destructor address escape.
The old PrefixView spelling now owns the complete80Ch allocation; temporary
derived storage is removed. All three exact siblings remain zero-difference.
Other owner406930 now has an isolated real settings/event graph:482/native482/
all45/full27, still strict field rejection. Its native EAX-settings/EBX-amount
inputs are restored; ID/manager scheduling remains open.
Both release adapters remain28/all3/full0; session teardown remains1140/1135/
all116/full1078 with5 extra. Shared lower-source changes select its five owners,
both releases, creation and destroy-runtime-session, rather than historical
header cohorts. See [lower contracts and EH closure](SESSION_LOWER_CLEANUP.md).
The earlier creation graph's209-byte private-EBX parent had no EH frame.
Keeping the actual registration/runtime callers under/EHs, alongside the
lower TU's true free contract and Stage array address escapes, restores that
frame and closes the creator117/all7. The creator itself remains/EHsc; this
does not prove the original TU partition. The next substantive owners include
the5072-byte425C20 caller. Item power
pickup426FF0/189 now has complete ordinary member source: cold185/native189/
all16/full149 with4 missing; strict size rejection. Its real settings return use,
score/power alias identity, wrap/caps, popup/emitter/sound ordering and late
reloads are retained. Its real-CRT item/settings driver passes, with explicit
external boundaries; paired406930 remains482/all45/full27. Free/member forms
share this frontier; do not repeat that
switch alone. Native pickup/settings both preserve ECX and share425C20's actual
calls; source that caller before inventing a spill. See
[item pickup contracts](SECONDARY_ITEM_POWER_PICKUP.md).
For the reference object, AAC is a shifted actor-pointer lookup projection; actual
78h timer-bearing records start atA58. Preserve that distinction when recovering
members; see [reference construction observations](ACTOR_POPUP_DRAWING.md).

Reference constructor4359A0/266 is now complete exact, all10 fields/every byte.
Its existing lifetime type owns the fullC59Ch allocation: two VMs,256 shots,
eight emitter groups and129 constructed area-sized positions. The allocator's
128-slot domain is preserved separately. Real member constructors generate the
pre-clear operations; the body only clears/publishes. Complete EH handler27/
all3, FuncInfo36, two-state map16, ECX VM14/4C8 thunks11/14, VM107/all1, VM34/
all1, separate pair constructors3/3 and vector iterator33/all0 also agree.
The actual Stage arrays retain the address-taken VM interfaces. The generic
references destructor remains417/native415/all32/full143 with2 extra; its
release remains28/all3/full0. Session remains1140/1135/all116/full1078 with5
extra. Scoped changes select constructor, references destructor/release and
destroy-runtime-session; no historical header cohort is replayed. See
[full owner and commands](SESSION_REFERENCES_CONSTRUCTION.md). Initializer435AE0
and factory436410 now have source with open codegen frontiers. Drawing includes this actual source
publisher and Stage address escapes, without a guessed global write: cold854/
native872/all21-vs22/full777 with18 missing remains nonexact. Same-image support
constructor266/all10, full EH/member/helper closure and callback7/all1 are all
zero-difference. Keep that genuine graph; do not repeat adding the constructor
alone as a proposed load/frame solution. See [drawing context](ACTOR_POPUP_DRAWING.md).
The focused construction, existing host/references and session real-CRT drivers
all pass. Raw generated families remain disposable; rebuild only the next
selected unit when its cache has been removed.

The previously untracked draw callback43E240/7 is now reviewed and complete exact
normal COFF with its sole actual43DEC0/RET4 relocation. See
[popup contracts and selective replay](ACTOR_POPUP_DRAWING.md). Popup-only changes
select draw-actor-instruction-popups; callback-only changes select
actor-popup-drawing-callback. Shared popup declarations select both. Original
ASCII contexts were not modified or replayed for these separate TUs.
Preserve the request's full1848-byte code/alignment/table extent. Avoid further
profile/probe permutations already excluded in the topic documents.

After shared immediate/request/glyph/probe changes select these five contexts
and draw-grouped-ascii-number. Grouped-only changes select only the new unit;
do not replay unrelated historical header cohorts. The request and
pass comparisons reject their documented frontiers.

```bash
scripts/repo-python scripts/build-match-unit.py --unit format-and-draw-ascii-text \
  --unit draw-ascii-text-request --unit bind-ascii-glyph-sprite \
  --unit draw-ascii-text-pass --unit draw-ascii-text-overlay \
  --unit draw-grouped-ascii-number
scripts/repo-python scripts/compare-linked-function.py --unit format-and-draw-ascii-text
scripts/repo-python scripts/compare-linked-function.py --unit draw-ascii-text-request
scripts/repo-python scripts/compare-linked-function.py --unit bind-ascii-glyph-sprite
scripts/repo-python scripts/compare-linked-function.py --unit draw-ascii-text-pass
scripts/repo-python scripts/compare-linked-function.py --unit draw-ascii-text-overlay
scripts/repo-python scripts/compare-linked-function.py --unit draw-grouped-ascii-number
scripts/repo-python scripts/test-ascii-immediate-text.py
```

Use the request/pass/overlay source drivers only after changes to their actual
inputs. The obsolete, unreferenced ascii-text-overlay-context.cpp probe was
removed; the five recipes use ascii-text-request-context.cpp / entry@68.

## Earlier transfer navigation and operational reference

These suggestions describe the earlier transfer state. Words such as "next"
and "current" below are historical, not instructions to resume an old package.
Use RE_HANDOFF.md for the next operator's starting point and selected unit scope.

The file-owned binding recovery is complete in the selected canonical scopes:
ASCII391/all18, binding392/all1 and factory69/all5 all pass complete cold primary
comparisons. The four direct caller frontiers remain menu2399/2439/all61,
host event828/960/40-vs42 fields, host execution884/960/all42 and VM13744/12992/
421-vs435 fields; all strict complete-size guards reject them. Basic menu/event
binding support remains392/full0; real execution graphs retain399/392/all1/
full359 with stack-file/RET4. One bounded cold exact prior-source VM replay
produces the same399-byte binding body, zero old/new body differences, and the
same VM size/field counts. This is an existing context frontier; do not label
it a member-interface regression or give it exact credit. All four direct
consumer real-CRT drivers pass, including actual member/facade file preservation,
UV/matrix, script/callback and lifetime assertions. Lightweight CI and generated
progress checks pass. Generated families may be absent after cleanup; cold-build
only the selected affected context before its next comparison.

GameplaySceneLoadThread now has a337/340/all35 source frontier isolated to its
three native stack-home instructions. Recover real original caller/member/TU
context before changing the no-formal declaration; TH10's finalizer-owner stack
home is only an analogy. Do not add an unused parameter, inert local or padding
solely for those bytes, or repeat the rejected early-return/shared-label forms.
The affected startup update83/full50 still needs its actual surface receiver
protocol and native loading-state publication order. CaptureRuntimeSurfaces has
meaningful receiver fields and five real callers; use that evidence instead of
register declarations. A bounded natural runtime capture member with an inline
facade has now been excluded:198/194/all3/full181 (4 extra), unchanged startup
update83/all6/full50 and draw99/109/all4/full89, with all three existing exact
startup/callback owners preserved. It was discarded and the prior source/
header/recipe bytes restored. Do not repeat that spelling alone.

The ASCII checkpoint and its five-unit replay scope below are historical;
the current handoff no longer selects ASCII as its latest work package. The older1588-difference request graph, scalar-counter
trials and rejected geometry caller/profile controls are historical, not current
results. Their source/context evidence remains in
[request contracts](ASCII_TEXT_REQUEST.md), [pass contracts](ASCII_TEXT_DRAWING.md)
and [geometry controls](ANIMATION_DRAWING.md#bounded-floor-inlining-controls).
Do not repeat them or add inert stack/register/alignment workarounds.

Worker-only changes select gameplay-scene-load-thread and its focused
scripts/test-gameplay-loader.py. The shared loading header or startup TU selects
initialize-gameplay-scene, gameplay-scene-update-callback,
gameplay-scene-draw-callback, update-gameplay-scene-loading and
draw-gameplay-scene-loading. Their recipes share one startup context. Do not
select the separate creator117 recipe unless its own inputs change.

A binding interface edit selects canonical bind-animation-sprite, the two ASCII
units and only its direct consumer contexts: apply-menu-joystick-bindings,
dispatch-session-host-event, dispatch-session-host-event-execution-context and
execute-animation-vm. Their source drivers are the corresponding four direct
consumer examples; do not replay a historical rendering cohort for a member
declaration or refill missing comparison caches.

For changes only to the separate new ASCII TU/root, select its two units:

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-ascii-scene \
  --unit create-ascii-scene
scripts/repo-python scripts/compare-linked-function.py --unit initialize-ascii-scene
scripts/repo-python scripts/compare-linked-function.py --unit create-ascii-scene
scripts/repo-python scripts/test-ascii-initialization.py
```

State-loader334's36 scheduling differences are a bounded alternative. Retain
its actual plain logger and receiver protocol. Do not repeat rejected free-
acquisition parameter permutations or refill missing comparison caches.

1. **Score/compression:** recover the remaining real source/context scheduling,
   then compare complete owners. Compressor source changes select
   `compress-replay-data` and `save-score-workspace`; reader or common
   file/compression-header changes also select `read-score-workspace`. No need
   to replay the historical tree-helper cohort just because the new graph uses
   those sources. Preserve the three exact workspace owners when changing
   their shared TU.
2. **Title drawing:** acquisition124 and initializer275 are now complete exact
   after meaningful renderer ownership recovery. Read
   [receiver evidence](ANIMATION_ACQUISITION_OWNER.md).
   Current drawing frontiers: dispatch140/all14/full60 (missing score stack
   argument); score644/native673/all30/full643; replay1212/native1180/all51/
   full1096; stage411/all19/six operand differences at127/133/139/246/252/258;
   score-name848/native847/all40/full628. Replay-name932/all49 and update/draw
   thunks43FC90/43FCA0 (7 bytes each) are exact. Both name owners share a TU:
   select both after edits. Main updater43F760/1184 is unsupplied. See
   [title lifetime](TITLE_SCENE_LIFETIME.md).
3. **Small standard-ABI frontiers:** rectangle contact has four operand-load
   differences; memory Seek needs native save/shared-exit layout. Life/bomb
   counter displays are now exact; adjacent stock updates remain open. Quantized
   setters/00412570 need the real integer/FPU/refresh-store context. Failed algebra/helper forms are in
   [the knowledge base](KNOWLEDGE_BASE.md); do not invent volatile spills or ABI.
4. **Sound:** QueueMenuSound00453D90 takes native EDX, current ECX, and is
   134/native135 with its own loop/address differences. It is the remaining
   callee gap in both279-byte deceleration slots, the bounce driver and the new
   bomb acquisition/fragment owners. A private shared queue body for zero and
   variable pan still gives134/135/all9/full114 after inlining; it was discarded.
   Do not repeat discarded loop/signature/shared-body variants. See the
   knowledge-base sound audit.
5. **Record update:**004099E0/1586 dispatches0040B670–0040C480 with private
   EDX/EAX/EDI inputs. Recover them in the actual caller with409350,40D6E0,
   exact409900, source-only437810 (`SecondaryContactRectangle.cpp`, no unit)
   and inline `CreateSceneAnimationVmId`. VM Notify's inline form is in
   `SceneAnimationVm.hpp`.
6. **Actor/renderer:** seven nonexact callbacks remain after exact Track.
   Follow [callback results](ACTOR_INSTRUCTION_HOOKS.md),
   [laser construction](LASER_CONSTRUCTION.md) and
   [renderer dependencies](RENDERER_DEPENDENCIES.md). R04 C remained open at that checkpoint; this does not select current work.
   Optional masked duplicate/standard-ABI/vtable scans are conveniences; the
   latest duplicate scan found only40A20E's10-byte shape with an unsupplied
   provider. Curve drawing911 remains unsourced; rectangle278/vector231/
   deceleration279 siblings have complete source with recorded frontiers.

### Historical workflow notes

- New units start with `frontier = true`. `validate-tracking.py` requires every
  non-frontier unit to be in `matches.csv`.
- A linked comparison needs the inventory row to name the unit's source first.
  It also needs every linkage symbol to be a real source symbol, not an anchor
  name: map anchors back through `link-aliases.rsp`.
- Never edit a source, probe, header or manifest that a running build or replay
  reads. The builder aborts with "inputs changed during cold compilation".
- Put new definitions in new TUs when existing exact contexts link the symbol
  as an unresolved anchor. Defining it inside such a context changes that
  context (LTCG may inline or re-ABI the callee).
- Private callee ABIs (EAX/ECX/EDX/ESI/EBX arguments, constant-propagated
  priorities) come from the callee's real link context. Include its real callers
  or independent probe callers; a sole probe caller invites constant propagation.
- If CPU0 is saturated, restrict the parent launch to another single allowed
  CPU; the wrapper inherits that affinity. Keep nice10 and serialized builds.
- Link `AngleMath.cpp` as a normal (non-`/GL`) support object when a unit binds
  `__real` pi constants; under `/GL` LTCG reuses AngleMath's internal `kPi`.

Optional private helpers (ignored, not maintained tools) are kept in
`.analysis/helpers/`. Run them from the repository root with
`scripts/repo-python`:

| Helper | Purpose |
| --- | --- |
| `tdis.py` | Disassemble native addresses |
| `xref.py` | List callers and references |
| `dupes.py` | Masked duplicate-body scan |
| `abi2.py` | CFG standard-ABI scan |
| `vtables.py` | Table and vtable slot scan |
| `lnkdis.py UNIT` | Linked candidate disassembly, decoded fields, raw diff |
| `frontier.py UNIT` | Complete diagnostics preserving candidate-relative owner-local fields; not acceptance |
| `objdis.py`, `objcmp.py`, `expdis.py` | COFF candidate views |
| `setsource.py`, `setlinks.py`, `setrelocs.py`, `accept.py` | Ledger and recipe editing; run `accept.py` only after a zero-difference compare |
| `batch.sh UNIT...` | Build and compare, logging to `build/diag-*` |

They are conveniences, not acceptance authority. Linkage-edit helpers infer
targets at offsets and are unsafe when instruction layouts differ. Review native
and candidate instructions before saving fields; equal sizes do not establish
matching field offsets.

### Retained cross-subsystem contracts

- Callback members receive the state in ECX. VC9 verifies four-byte member
  pointers, 1774h state/27B8h actor sizes and observed table runs at 4AF0FC/
  4AF118/4AF120. Original nominal declarations/full data bounds remain unproved.
- Vector 4CE8D0 and pair 4CE8DC are distinct; both 19-byte pair reset owners
  remain exact. Do not merge their symbols or initializers.
- List services 428670/428750 save next+8 before virtual calls. Callback split/
  scatter instead reload the global owner and follow its live cursor after
  Transition. These are different native iteration contracts.
- The polar primitive writes only XY. Unestablished third stack components in
  ring/contact/laser callbacks must not be replaced with invented zero Z.
- Canonical score values/format/table placement and laser descriptors remain
  data obligations. Synthetic test inputs are not canonical data owners.
- RTTI names the runtime worker `ThreadInf` (`RuntimeWorkerView` in source); the
  worker start is inlined in the gameplay startup and out of line at 00464CB0.
- Several referenced code addresses lie outside the provisional inventory:
  - shot table entry 0043A810
  - `bad_alloc` destructor 0044D2A0
  - unreferenced accessor-shaped0044C3E0/4 immediately before the compressor;
    semantic owner remains unknown (not22 bytes of preceding padding)
