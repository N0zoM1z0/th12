# TH12 reconstruction handoff — 2026-12-01

Read [AGENTS.md](../AGENTS.md), this handoff, then the selected topic and ledger
rows. Reconstruction resumed under the operator's current goal, including
explicit progress commit/push authorization and the `gpt-6.1-sol:` prefix.
Keep compiler work serialized at nice10 on one CPU and replay selected units.

## State and authority

[Generated progress](PROGRESS.md) is the count authority. Regenerate it from
the ledgers; do not duplicate totals manually. Source presence, exact codegen,
dependency gates, native-product closure, runtime semantics and portability
are separate. `config/build.toml` is still a skeleton: the reconstructed game
is not runnable. Diagnostic address-anchor images must never be executed as
games. Boundary/origin review covers tracked candidates; executable gaps,
the provisional denominator and indeterminate authorship remain open.

| Fact | Authority |
| --- | --- |
| Native extents and source owners | `config/functions.csv` |
| Boundary / origin review | `config/function-boundaries.csv`, `config/function-origins.csv` |
| Source mappings | `config/implemented.csv`, `config/reccmp-functions.csv` |
| Accepted complete exact units | `config/matches.csv` |
| Compiler profiles, sources and bindings | `config/match-units.toml` |
| Native product status | `config/build.toml` |

## Current counter checkpoint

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

## Current sound-manager checkpoint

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

## Current score/compression checkpoint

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

## Suggested next work after transfer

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

Overlay402030/101 is now complete exact with all11 fields. The actual renderer
and camera graph naturally retains ESI/EDI inputs. It selects camera1, reloads
the renderer after text pass1 and reloads active viewport/device after camera
apply, then publishes index1 after SetViewport. Both focused direct/callback
real-CRT source cases pass. Text pass401790/340 now has complete natural source:
340/all23 with six strict byte differences at24/34/89/221/225/242, from actual
counter/cache stack homes. Six new real-CRT examples pass with actual text pass,
overlay, callbacks and flush. The final cold source keeps the first simple
unsigned-cache/for-local-counter form; early function-scope initialization gives
344/340/full67 (4 extra), separate for initialization and signed cache both
leave340/full6. Do not repeat those forms or invent a slot to conceal differences.

DrawAsciiTextRequest4018F0/1848 now has complete natural source in its own TU.
Retained complete cold primary1840/native1848 binds all63 fields (18 local),
with1588 full differing/missing positions including8 missing; strict size
acceptance rejects it. Early VM-pointer source gives1836/all63/full1719, direct
owner fields/late VM method receiver give1836/all63/full1554. Native font3/4
reread the character after writing pen Y: a targeted overlapping-view control
fails the cached form and passes the retained reread. All focused three-source
real-CRT examples pass, including fonts0..5, high bytes, font5 centering asymmetry,
newline/space advance, NaN filtering, transparent/odd shadow alpha and live
file/text/color/renderer/pen changes. No original-game runtime claim follows.

The real direct sprite setter402390/90 is now complete cold exact with zero
fields and native EAX VM/ECX sprite. Natural chained assignments reproduce four
float temporaries; it changes no file, flags or size. Both boundaries/origin
were independently reviewed. Do not replace it with the distinct file binder392.
The actual complete request graph preserves overlay101/all11/full0 and text
pass340/all23/full6. See [full glyph/request contracts](ASCII_TEXT_REQUEST.md).

Geometry dispatcher/caller ownership/context remains open. In this graph
BuildAnimationVmQuad is1100/native1141 and receives its third corner on the stack
with RET12, instead of native EBX/RET8. Submission support remains1335/native1320.
Request retains EBX owner/EBP request versus native EBP owner/EDI request and a
different scratch frame. Its canonical geometry graph also has real
AnimationVmRotation.cpp, AnimationGeometryMode.cpp and
probes/animation-geometry-dispatch-context.cpp, absent from the request graph.
A bounded genuine dispatcher/rotation addition now leaves the complete request
1840/all63/full1588, geometry1100/RET12 and submission1335 unchanged. Only the
request primary completed; the remaining planned producers were stopped once
this hypothesis failed, and all probe/recipe edits were restored. All five raw
native call sites agree on ESI VM/EBX third/EDI fourth/two stack corners. Do not
repeat that caller addition alone. The non-inline floor adapter calls remain
a separate source/optimization-context gap.
Canonical /Ob2 and independent SDK-floorf/Ob1 controls both recover geometry
1104/1141/all3/full1094 with native ESI/EBX/EDI/two-stack/RET8, but no native
aligned frame. /fp:strict does not recover it: floor29/full39, rounded1114/
full1037 and unrounded1017/full947 all reject. Geometry-only /Ob2 in the old
request graph gives1110/RET12 and leaves request1840/all63/full1588. A combined
control replacing the old four-unrelated-corner drawing root with
the real array/quad dispatcher also leaves geometry1110/RET12 and complete
request1840/all63/full1588. Thus that extra edge alone is not the cause. All
trial probes/profiles/recipes are discarded; maintained source is unchanged.
Do not repeat the isolated or combined controls. Next reconstruct the actual
immediate variadic caller4020A0/254 (stack request plus256-byte formatting
buffer, live option stamping, direct4018F0 call). The unsourced43DEC0/872 is
also a genuine remaining direct geometry caller. Use source evidence before
any further compiler/TU hypothesis; no ABI/formal-order/alignment workaround.
Preserve the
full1848-byte request extent, including its one alignment byte and15 DWORD
switch targets; do not shrink to the analyzer's1787-byte instruction body.

Select draw-ascii-text-request, bind-ascii-glyph-sprite, draw-ascii-text-pass
and draw-ascii-text-overlay after shared request/glyph/probe edits; they all
use the actual provider graph. Run scripts/test-ascii-text-request.py for new
request semantics. The older fixture-backed drawing/overlay drivers' source
inputs were unchanged and their earlier passing results were not repeated.
No historical callback/camera/renderer cohort replay is required. The preserved
private frontier helper now retains candidate-relative owner-local pointer
fields; bounded existing-image controls give glyph/overlay0, pass6 and request
1588 differences. Maintained Oracle/admission scripts are unchanged.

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
   [renderer dependencies](RENDERER_DEPENDENCIES.md). Roadmap remains R04 C.
   Optional masked duplicate/standard-ABI/vtable scans are conveniences; the
   latest duplicate scan found only40A20E's10-byte shape with an unsupplied
   provider. Curve drawing911 remains unsourced; rectangle278/vector231/
   deceleration279 siblings have complete source with recorded frontiers.

## Practical workflow notes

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

## Important retained contracts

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

## Verification and recovery

Only the original Japanese1.00b `resources/th12.exe` is the target. Use pinned
VC9 RTM15.00.21022.08 and `scripts/repo-python` (Capstone5.0.6). Compiler/Ghidra
work stays serialized at nice10 on one CPU with bounded Java heap; use TH12's
own Wine prefixes and read-only local Ghidra frontend. No REA or sub-agents.
See [shared tools](SHARED_TOOLS.md).

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
```

Missing caches are intentional. Inspect the recipe and cold-build only selected
owners before comparison. Example for the current nonexact compression graph:

```bash
scripts/repo-python scripts/build-match-unit.py --unit compress-replay-data --unit save-score-workspace
scripts/repo-python scripts/compare-linked-function.py --unit compress-replay-data
scripts/repo-python scripts/compare-linked-function.py --unit save-score-workspace
# Include after reader/common-header changes:
scripts/repo-python scripts/build-match-unit.py --unit read-score-workspace
scripts/repo-python scripts/compare-linked-function.py --unit read-score-workspace
```

Those three comparisons currently reject the documented frontiers; do not
interpret successful compilation as exactness. For an already accepted owner,
use `replay-exact-units.py --unit NAME` to produce a fresh strict replay.
Ordinary documentation edits require diff review and lightweight CI, not full
compiler replay. Oracle infrastructure changes additionally require full CI.

Final selected cold producers completed before cleanup. Target/tool identity,
lightweight CI, generated progress and diff checks passed. No full-cohort replay
or Oracle infrastructure change was needed for this transfer.

## Storage and transfer

Complete successful/failed `build/` families, their receipts and logs, private
compression experiments and Python bytecode caches are removed after terminal
verification. No compiler, analyzer or test job is left running at transfer.
Source/recipe checkpoints, useful findings and historical acceptance stay in
Git. Do not regenerate the historical cohort to populate caches or refresh a
receipt without a producer run.

Preserved: canonical/private game inputs and manuals, immutable tools and both
TH12 Wine prefixes, `ghidra-project/`, operational `.analysis/factory-runtime/`
and the small `.analysis/helpers/` conveniences. Most local tool storage belongs
to the two preserved Wine prefixes. See [artifact retention](RE_ARTIFACTS.md).
Never use `git clean -fdx`.
