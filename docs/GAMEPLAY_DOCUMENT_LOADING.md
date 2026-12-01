# Gameplay document loading and worker boundaries

Current checkpoint: the complete89-byte/ten-field primary is exact after
recovering the meaningful renderer-owned acquisition member. Acquisition124/8,
script extension238/5 and title initialization275/15 independently pass their
complete cold primary comparisons. BeginLoad remains450/454/all20/full281.
See [the receiver and fixed bindings](ANIMATION_ACQUISITION_OWNER.md). Earlier
free-function results below are retained as historical diagnostics.

LoadGameplayDocuments0042E8F0 owns89 bytes through42E948. Read-only target-attested
review confirms its complete boundary, no external interior entry and seven
following INT3 bytes before ReleaseGameplayDocuments. Its actual caller is the
gameplay loader thread. There are no source inputs; return0 means both loads
succeeded and-1 means either failed. Original authorship and TU remain open.

## Front and bullet documents

AcquireAnimationDocument receives slot5 and `front.anm` at49FCE4. Failure calls
the real AppendLog464220 with global runtime log4B0EC8 and shared broken-data
message49F434, then returns-1. Success acquires slot6 and `bullet.anm` at49F69C.
Its failure logs the distinct bullet-data message49F6A8 and returns-1. Both
acquisitions must succeed before returning0. The first document is not released if the
second acquisition fails. There is no invented filename argument, cleanup or
error-flag write through AppendErrorLog.

The reviewed native manifest has ten fields: four literal references, two
runtime-log references, two Acquire calls and two AppendLog calls. Native
Acquire uses ECX slot and EBX filename. Its own124-byte reconstruction and
BeginLoad454-byte dependency remain separate from this caller's89 bytes.

The new source graph keeps actual animation/resource/script providers, a real
independent renderer input to BeginLoad and independent log/format/value inputs.
No native callee is replaced by a fake ABI prototype or inert return. The
address-anchor image is never executed as a game.

```bash
scripts/repo-python scripts/build-match-unit.py --unit load-gameplay-documents
scripts/repo-python scripts/compare-linked-function.py --unit load-gameplay-documents
```

Select this separate owner after its source/root changes. Actual acquisition
source changes also select the affected acquisition/BeginLoad and real caller
contexts; do not replay unrelated historical animation cohorts.

The first cold complete primary is89/89, all10 fields and two full differences
at+6/+48. Both are actual slot-input opcodes: source Acquire takes EAX index,
where native requires ECX. Its real support owner remains129/native124 with
nine/native-eight fields; BeginLoad remains450/native454. The caller receives
no exact credit for equal size or the other87 matching bytes. Independent log
inputs retain the real211-byte logger and its generic receiver convention.

TH10's corresponding preload owner uses an ordinary do/while with a stop test
before Sleep and busy test afterward. This also matches TH12's native CFG.
That source change recovers Acquire's complete124-byte size and eight fields,
with69 full differences remaining in its renderer/index entry/register layout.
BeginLoad stays450/454/all20/full281, and the new caller stays89/all10/full2.
The actual logger remains211/all12/full0. Equal sizes are still not acceptance.

A bounded filename-first real-parameter-order trial after that loop correction
leaves Acquire124/all8/full69 and worsens the caller to89/all10/full16. It is
discarded, restoring every affected source/probe/recipe byte exactly to the
index-first checkpoint. The retained loop uses ordinary source control flow;
no register constraint, new formal, padding or Oracle change is involved.
TH10's counterpart is a renderer member. Actual renderer ownership/TU context,
rather than more free-function parameter permutations, is the next ABI evidence
to recover. Original nominal classes remain hypotheses.

The preceding free-function checkpoint gave these complete primary results:
document loader89/all10/full2, acquisition124/all8/full69, BeginLoad450/454/all20/
full281, actual script extension238/all5/full1, host initialization339/all15/
full2 and existing exact host factory150/all7/full0. Strict comparison continues
to reject the five frontiers; only the previously accepted factory passes.
The four contexts were built once per final selected scope, with no historical
animation/resource cohort replay and no Oracle changes.

## Previously omitted loader thread

GameplaySceneLoadThread0042E9B0..0042EB03 is now a separately reviewed340-byte
inventory owner. The analyzer had only a label, not a function. Its read-only
explicit-span review preserves the database; independent canonical recursive
CFG reaches all97 instructions/340 code bytes, fifteen direct calls, thirteen
local branches and two plain RETs, with no skipped code. Five preceding and
twelve following INT3 bytes separate its neighbors. Full-PE absolute-pointer,
fixed REL32 and bounded canonical neighbor-control scans find no external
interior entry. Actual initialization fields42EBD3 and42EBDC both reference its
entry. This inventory/boundary finding grants no exact credit; the new source
mapping is recorded separately below. Origin remains indeterminate.

The worker captures global gameplay scene4B44F8. Acquire slot1 `sig.anm`, store
the file at scene+4E8, set mask2 in the draw-chain flags and sign stage+4EC to1.
Allocate the18FC4h ASCII scene, call its actual constructor and initialization,
and delete it on initialization failure. Do not add an allocation-null guard
before initialization where native calls it unconditionally. Failure of the
sign file, ASCII setup or later text file writes runtime mode3 at+558, sets
mask2 in the update-chain flags and returns0, preserving earlier partial state.

After successful ASCII setup, write text stage+4F0 to1, acquire slot0 `text.anm`
and publish it at runtime+588. Load `../../bgm/thbgm.fmt` with null size output
and archive mode0 into sound manager+1984. A null result logs the distinct BGM
initialization failure but continues. ResetSoundManagerEffects receives the
actual manager. If `thbgm.dat` exists, bit10h clear selects exact file-music
initialization4537B0. The bit is settings+200, not ordinary flags+590.
Memory mode instead copies the ten-byte pathname including
its terminator into manager+516C. If absent, both operations are skipped.

Finally call this89-byte document loader and ignore its result, set mask2 in the
update-chain flags, call the exact void workspace factory43D050,
then return0. No cleanup policy or failure return is inferred from those ignored
results. The native thread reads no formal argument and uses RET. Maintained
source now declares a no-argument unsigned-stdcall worker with explicit status0; startup
converts its address explicitly to the CRT callback type. This models observed
input/result instructions, not the original nominal callback declaration or
proof of thread-exit/runtime portability.

ASCII initialization401090/391 is now complete exact with all18 fields through
the meaningful file-owned sprite binding member. It acquires slot2, registers
three chains and resets/binds the two VMs with indices0 and62h. See
[the ASCII checkpoint](ASCII_INITIALIZATION.md). Source reconstruction, codegen
acceptance and runnable native-game closure remain separate.

ASCII startup's update callback4014B0/22 already has an exact source owner.
Its two drawing destinations are now separately inventoried/reviewed and
complete normal-COFF exact:4014D0/9 forwards context and selector0 to401790/RET8;
4014E0/7 forwards context to402030/RET4. Each binds its actual sole REL32 and
forwards EAX without manufacturing a result. See
[their boundary and ABI contracts](ASCII_DRAW_CALLBACKS.md). The101-byte overlay
now has complete exact source with all11 fields. The340-byte text pass now has
complete source/all23 fields with six real stack-displacement differences; its
request renderer1848 now has complete source/all63 fields and a1840-byte
frontier, with exact90-byte sprite binding. Both0/1 selectors are actual native
uses. See [request contracts and selected scope](ASCII_TEXT_REQUEST.md). The actual
immediate formatter4020A0/254 is also complete exact; its live stamping and
queue-independent drawing are documented in [immediate contracts](ASCII_IMMEDIATE_TEXT.md).

## Loader source and bounded cold follow-up

`GameplaySceneLoading.cpp` now reconstructs the complete worker. The shared
loading-tail view moved into `GameplaySceneLoading.hpp` without changing its
layout. A separate runtime prefix identifies settings+200, mode+558 and text
file+588. The worker captures the global scene once, but rereads its chain
pointers after resource/document calls; it does not reacquire the global scene.
ASCII initialization failure deletes the allocated owner before logging, while
later text failure retains it. No additional cleanup or status propagation is
introduced for music reset, file-music initialization or front/bullet loading.
The final update-chain pause precedes the score-workspace factory.

The `gameplay-scene-load-thread` recipe uses actual ASCII/VM/animation/log,
resource/archive, effects-reset/file-music and score-workspace providers with
independent existing context inputs. The complete native manifest binds all35
fields, including fifteen calls and the three loads/three stores of the
fixed10-byte pathname copy. Its48 support sources are a diagnostic compilation
context, not an original TU claim or runnable product.

The first natural early-return helper duplicated failure epilogues and produced
375/native340 bytes,37/native35 decoded fields and367 full differing/extra byte
positions, including35 extra. A shared failure label reduced this to331/340,
all35 fields role-bound,330 differing/missing positions including9 missing; its
text-load block was scheduled after the failure return. Neither trial was exact.
The retained source places that shared return inside the text-failure condition.
Its complete cold primary is337/native340, all35 decoded fields role-bound,
323 full differing/missing byte positions including3 missing. Strict acceptance
rejects the size. Native has PUSH ECX at+0 and POP ECX at+195/+338; candidate
has none. A separate diagnostic removes exactly those three native stack
instructions and compares all94 remaining instruction/operand records, using
actual external targets and local branch instruction identities. They align
without any remaining structural mismatch. This is a structural diagnosis,
not byte-exact acceptance or evidence for an unused source parameter.

TH10's analogous StartupThread has a real owner argument used only for its
resource-finalizer member; that compiler retains a stack home after dropping
the argument. This suggests a question about TH12's original caller/member/TU
context, not permission to transplant TH10's VC7.1 profile or invent an argument
solely to create the missing stack slot. Recover actual ownership/protocol
before another native trial.

The startup callback declaration change was cold-replayed in its actual context:
InitializeGameplayScene238/all10 and both10-byte/one-field callbacks remain
complete zero-difference. Its existing update/draw frontiers now have their
previously absent exhaustive native manifests: six and four fields respectively. Update is83/83/all6/full50;
its surface provider uses stack/RET4 instead of EAX/RET, and the independent
loading-state publication sinks to the end. Draw is99/109/all4/full89, including
10 missing bytes. Strict field-position/size guards reject both. No startup
source semantics changed beyond the shared view/declaration refactor.
The independent117-byte creator recipe does not contain the edited startup TU
or loading header, so it was not replayed. A mistakenly queued extra selector
was stopped only after the two affected producer families had sealed; no
unfinished artifact was used as a comparison result.

The focused real-CRT source driver uses the actual worker, ASCII constructor/
destructor and VM lifetime with explicit acquisition, initialization, log,
resource, audio and workspace fixtures. Its six examples cover sign/ASCII/text
failure, missing archive, metadata failure with file mode and memory mode
published during FileExists. They check partial-state preservation, plain-log
error-flag preservation, settings+200 versus flags+590, the10-byte copy and its
following canary, ignored negative results, captured-scene versus current-global
writes, fresh chain reads and pause-before-workspace ordering. These are source
examples; they do not execute an original game thread or prove native-game
runtime equivalence, allocation-failure behavior or portability.

```bash
scripts/repo-python scripts/build-match-unit.py --unit gameplay-scene-load-thread
scripts/repo-python scripts/compare-linked-function.py --unit gameplay-scene-load-thread
scripts/repo-python scripts/test-gameplay-loader.py
```

Select the worker after edits only to its separate TU. Startup TU/shared loading
header changes select its five existing owners: initialize-gameplay-scene,
gameplay-scene-update-callback, gameplay-scene-draw-callback,
update-gameplay-scene-loading and draw-gameplay-scene-loading. Shared provider
changes also require their actual affected canonical/consumer contexts. Do not
replay a historical cohort just because the worker uses those providers.
