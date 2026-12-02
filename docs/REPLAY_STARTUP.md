# Replay startup and its actual factory

The [complete native startup review](REPLAY_STARTUP_REVIEW.md) now has ordinary
source in ReplayStartup.cpp, together with its actual allocating caller. Both
existing boundaries and indeterminate origins remain independently reviewed.
Source presence does not imply exact acceptance or a runnable native product.

| Owner | Native bytes / instructions | Required linked fields |
| --- | --- | --- |
|StartReplaySession43AE80..43B44E |1487 /421 |85 |
|CreateReplaySession43B600..43B6C6 |199 /61 |11 |

The caller allocates the existing2E0h ReplaySessionView. Its eight actual cursor
constructors precede the whole-owner clear. It then calls startup with the
supplied mode and the256-byte filename storage rooted at4B43E8. A nonzero result
deletes the replay and returns null; zero returns the replay pointer. A startup
exception propagates without a new local cleanup path. The original nominal
member/free declarations and production TU partition remain unknown.

The startup's ordinary logical declaration takes owner, mode and filename.
Its native boundary uses a stack owner/RET4, EAX mode and ECX filename. The
actual caller supplies useful compiler context; no fake unused ABI input or
forced register declaration is used. The factory's native input is a stack mode,
with RET4 and EAX replay/null. Its complete extent includes the actual EH handler,
cursor constructor/destructor addresses and array-construction helper binding.

## Physical views and construction

The metadata constructor clears24h and writes signature72323174h, version4 and
word10=100h. The payload's real settings member constructs at18h before the
payload constructor clears all70h bytes. Snapshot initialization is an actual
out-of-line call, not replaced by the later zeroing. The complete stage header
allocates and clearsA0h. Asserted offsets retain player/difficulty5C/60/64 and
continue value6C, stage position30, sequence4C and flags9C.

The settings projection names the actual1Ch value queue at0Ch inside theA0h
observed settings range. The lifetime projection and the independent existing
settings/selection/stage declarations are not new storage definitions. Whole
native data ownership and original nominal types remain separate open gates.

Recording publishes the captured owner before input clearing. Allocation and
stage-header publication use fresh stage reads. All metadata, payload, stage
and chain publications retain their observed order. The stage's twenty words
come from unsigned zero with21522153h subtracted on each iteration modulo32;
there is no copied target byte array. Low-bit copying from runtime564 and the
separate whole-word position predicate remain distinct. The final active stage
is fresh after the registrations, and frameCounter becomes-1.

Playback publishes before reading and treats every nonzero reader result as
failure. The3Ch runtime settings copy, cursor rewind, signed16-bit extension and
ordered upper/lower power tests precede three actual Push calls on the same
queue. Pair rotation can execute animations and replace globals. The source
retains the original replay receiver and captured stage header, then reloads
stage for the later extendIndex restoration. FrameCounter and completed remain
untouched. Read-only mode2 and all other modes retain their narrower behavior;
no extra guard, rollback or cleanup is introduced.

All three chains use ordinary24h construction, actual callbacks and priorities
11/28/58. Registration results are ignored, and the corresponding replay pointer
is published only after each registration returns. The [presentation callbacks](REPLAY_PRESENTATION.md),
recording/playback owners and input allocation/lifetime providers are real
source dependencies in the native comparison graph.

## Verification scope

The selected primary producer has60 TUs. It includes actual replay reader and
resource/file/archive/cipher services, input recorder/playback/repeat/lifetime,
animation interpreter and its providers, settings initializer, value queue,
presentation/ASCII queue, end menu/audio and chain registration/removal.
FileSystem and SceneAnimationScriptBinding retain their established normal-COFF
profiles. Both public owners are in the primary TU; no support-owner or trimmed
contribution is used for acceptance. The complete native fields are derived from
the canonical target, with fixed actual destinations and the factory EH binding.
Final cold results are retained in the ledgers and below.

| Owner | Complete selected candidate | Full normalized comparison | Acceptance |
| --- | --- | --- | --- |
|StartReplaySession |1414 bytes/all83 fields versus native1487/all85 |1402 differing/missing bytes | Nonexact; strict size rejection |
|CreateReplaySession |199 bytes/all11 fields |0 differences | Complete cold exact |

Both Start and its exact factory retain the native stack-owner/EAX-mode/
ECX-filename call boundary. Inside Start the captured owner is EBX rather than
native EBP, and actual AllocateInputChunk takes a stack owner rather than the
native EBX receiver. The recording path also folds two native g_StageVariant
references at native field offsets219/315: it retains the new stage pointer
instead of the fresh post-publication channel lookup, then uses the captured
publication index for the header's index word. All83 candidate fields decode and bind to the fixed required native
destinations; no extra candidate field exists. Register allocation, call context,
read scheduling and loop alignment still differ across the full body. Neither
equal subregions nor passing runtime examples grant exact credit to Start.

The exact factory independently retains its EH handler and all ten remaining
fields, actual constructor/destructor providers, actual Start binding and every
byte. This does not accept any support function. Do not force the allocator's
registers with fake declarations, add inert frame locals or mark stage volatile
to obtain a field count. Original TU/data-owner context remains open.

All41 four-TU real-CRT cases pass with actual startup/factory, settings initializer
and queue/rotation source. The file/input/registration/lifetime/interpreter
services are explicit observation boundaries in that runtime executable. Its
settings getter supplies complete syntheticA0h storage with guards; this test
adapter is absent from the native producer. It does not prove actual file
parsing, chain execution, original-game runtime or whole-product closure.

The cases include complete successful metadata24h/payload70h/stageA0h and replay
2E0h checks; full settings/runtime-session/animation-host and untouched guards;
resource/null-session/runtime-flag paths; fresh stage after clear, allocation
and registration; upper/lower/inverted power bounds and signed extrema; actual
pair rotation, singleton replacement, fresh queue value and post-call stage;
throwing animation prefix; both reader failure values and throwing reader;
all six allocation failures, all three registration failures, and input-service
exceptions. Factory cases observe eight cursor constructions, failure deletion,
successful return and the exception path without invented cleanup.

```bash
scripts/repo-python scripts/build-match-unit.py --unit start-replay-session
scripts/repo-python scripts/compare-linked-function.py --unit start-replay-session
scripts/repo-python scripts/compare-linked-function.py --unit create-replay-session
scripts/repo-python scripts/test-replay-startup.py
```

Both scopes consume one cold producer. Never run its diagnostic address-anchor
image as a game. Rebuild only these selected owners after relevant edits; do not
replay the historical dependency cohort or restore removed caches wholesale.

The factory's actual external caller is421CD0/1452, at4220AA. Review that complete
owner and its dependencies before adding more caller context. Preserve the
startup and queue frontiers rather than repeating broad ABI/profile guesses.
