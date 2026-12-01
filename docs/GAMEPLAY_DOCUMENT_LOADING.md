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
entry. This inventory/boundary finding grants no source mapping or exact credit.
Origin remains indeterminate.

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
initialization4537B0; memory mode instead copies the ten-byte pathname including
its terminator into manager+516C. If absent, both operations are skipped.

Finally call this89-byte document loader and ignore its result, set mask2 in the
update-chain flags, call the exact workspace factory43D050 and ignore its result,
then return0. No cleanup policy or failure return is inferred from those ignored
results. The native thread reads no formal argument and uses RET, while the
current borrowed callback declaration takes a void pointer. Recover actual
worker/callback source evidence before changing that declaration.

The remaining missing source owner on this path is ASCII initialization401090/
391: slot2 acquisition, three chain registrations and two VM reset/bind pairs
using scripts0 and62h. Source reconstruction, codegen acceptance and runnable
native-game closure remain separate from these complete boundary contracts.

ASCII startup's update callback4014B0/22 already has an exact source owner.
Its two drawing destinations are now separately inventoried/reviewed and
complete normal-COFF exact:4014D0/9 forwards context and selector0 to401790/RET8;
4014E0/7 forwards context to402030/RET4. Each binds its actual sole REL32 and
forwards EAX without manufacturing a result. See
[their boundary and ABI contracts](ASCII_DRAW_CALLBACKS.md). The340-byte text
pass and101-byte overlay remain source obligations; both0/1 selectors are actual
native uses. Callback exactness does not close those larger drawing owners.
