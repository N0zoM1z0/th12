# TH12 reconstruction handoff — 2026-11-28

Read [AGENTS.md](../AGENTS.md), this handoff, then the selected topic and ledger
rows. This is a local checkpoint; do not push without a new request. The current
operator requires commit messages prefixed `claude-opus-5.5:` with no trailer and
replay of affected units only (not the whole historical cohort).

## State and authority

[Generated progress](PROGRESS.md) is the count authority. Source presence, exact
codegen, dependency gates, native-product closure, runtime semantics and
portability are separate. `config/build.toml` is still a skeleton: the
reconstructed game is not runnable. Diagnostic address-anchor images must never
be executed as games. Bounded source tests do not establish original-game parity.
Tracked boundaries/origins are reviewed, but executable gaps, the provisional
inventory denominator and indeterminate authorship remain open.

| Fact | Authority |
| --- | --- |
| Native extents and source owners | `config/functions.csv` |
| Boundary / origin review | `config/function-boundaries.csv`, `config/function-origins.csv` |
| Source mappings | `config/implemented.csv`, `config/reccmp-functions.csv` |
| Accepted complete exact units | `config/matches.csv` |
| Compiler profiles, sources and bindings | `config/match-units.toml` |
| Native product status | `config/build.toml` |

Latest reconstruction checkpoints:

- Duplicate-body/leaf batch: 38 new exact owners (polar `__asm` copies, trace
  hooks, laser `Unlink` overrides, chain pauses, playfield tests, angle-difference
  copies, `D3DThreadInf` deleting destructor, singleton releases, `GetBuffer`,
  gameplay startup and its two chain thunks, four record wall reflections).
  See [the knowledge base](KNOWLEDGE_BASE.md#duplicate-body-owners-trace-hooks-and-standard-abi-leaves).

- `ac2668b`: all eight actor instruction callbacks, actual member-pointer tables,
  affected dispatcher/updater comparisons and bounded real-provider tests.
- `f90dd28`: exact record tracking41BF50/193 after restoring the real lookup
  input contract and natural first-match early return.

The cleanup commit containing this handoff changes documentation and source
comments only; the failed uncommitted contact variant was restored to `f90dd28`.

## Active dependency package

The [roadmap](RE_ROADMAP.md) remains at **R04 C**, with concrete R06 laser
prerequisites. R04 A installed resources/references and R04 B generic interpreter/
frame/thread/scheduler source gates already pass. Reuse maintained providers.

Actor-ID queries412500/42 and412530/39 are complete exact. The subsequent host,
presentation, UI/cleanup, retained-animation, session area/factory, text and
recursive record-emission packages now have source; do not restart older queues
that describe those bodies as missing. Their individual exact/frontier status
belongs to the ledgers and linked topics, not this historical task order.

| Current owner / package | Latest retained result |
| --- | --- |
| [Dispatcher4154D0](ACTOR_DISPATCHER.md) | Complete source for163 handled opcodes/default;14120/native17740;597/602 candidate fields bound versus836 native, five pi fields raw;16964 full differences including3620 missing bytes; nonexact |
| [State updater413840](ACTOR_STATE_UPDATE.md) | Complete source;4727/native4773, all132 candidate fields bound versus141 native;4469 full differences including46 missing bytes; nonexact |
| State constructor4123C0 | Complete126-byte cold exact replay after the thin-member field refinement |
| [State callbacks](ACTOR_INSTRUCTION_HOOKS.md) | All eight have complete source; Track41BF50/193 exact with all4 fields; other seven nonexact; current per-owner results are in the topic table |
| [ASCII queue/formatter](ASCII_TEXT_QUEUE.md) |4014F0/207 and4015C0/80 complete exact |
| [Rotated contact437A80](ROTATED_CONTACT.md) | Complete623/native637; all7 fields bound; nonexact |
| [Recursive record emission](SESSION_ACTOR_EMISSION.md) |40A250/40AA60/40B5E0 complete source and real-provider examples; whole-owner codegen frontiers remain |
| [Concrete laser families](LASER_CONSTRUCTION.md) | Base/family constructors and several lower providers exact; concrete overrides, data and live-family execution remain open |

The full dispatcher comparison includes every owned code/table/map byte. Its
candidate has13301 bytes through RET,3 alignment bytes,115 destination DWORDs
and356 map bytes. The generic decoder's256-index bound does not cover that map;
the retained full review was a bounded read-only diagnostic, not Oracle acceptance.
Native16758 reachable code bytes are not the contiguous entry-through-RET length:
that native prefix is16769 bytes.

## Next work, when reconstruction is requested

0. Cheap queues first: rerun the masked duplicate-body scan after each batch;
   the game's own `std::basic_string<char>`/`bad_alloc`/`_Allocate<char>`
   COMDATs near 0044EA80-0044F180 and 0044D280-0044D2B0 should come from an
   explicit instantiation TU (`src/StlStringInstances.cpp`, not yet compared).
   The record update 004099E0 and its control handlers 0040B670-0040C480 form
   one package; their private ABIs need the real caller. Fixing `QueueMenuSound`
   (EDX) closes the bounce driver 0040BEF0.

1. Continue the seven nonexact callbacks using the actual incoming/callee and
   vector/local-lifetime contracts in [the callback topic](ACTOR_INSTRUCTION_HOOKS.md).
   Track is finished as an exact unit. Preserve independent real renderer/ID
   inputs in its probes: otherwise LTCG removes the lookup's renderer parameter.
   Same-context actual lookup461920/79 is complete exact with EDX renderer,
   stack ID and RET4. Do not use fake ABI annotations or no-inline stand-ins.
2. Close concrete laser override/data dependencies needed by split/create/scatter.
   Use [construction](LASER_CONSTRUCTION.md), [line initialization](LASER_LINE_INITIALIZATION.md),
   [family initialization](LASER_FAMILY_INITIALIZATION.md) and [area contracts](LASER_AREA.md).
   Inherited base defaults or fixture vtables cannot replace native overrides.
3. Revisit complete dispatcher/updater private ABI and codegen in genuine
   constructor/script/controller contexts. Then execute the actual recursive
   cycle414AF0 ->44A890 ->44AF00 ->412990 ->413840 ->ending/script dispatch.
   It has not been executed as a complete real-provider cycle.

Important retained contracts:

- Callback members receive the state in ECX. VC9 verifies four-byte member
  pointers,1774h state/27B8h actor sizes and observed table runs at4AF0FC/
  4AF118/4AF120. Original nominal declarations/full data bounds remain unproved.
- Vector4CE8D0 and pair4CE8DC are distinct; both19-byte pair reset owners remain
  exact. Do not merge their symbols or initializers.
- List services428670/428750 save next+8 before virtual calls. Callback split/
  scatter instead reload the global owner and follow its live cursor after
  Transition. These are different native iteration contracts.
- The polar primitive writes only XY. Unestablished third stack components in
  ring/contact/laser callbacks must not be replaced with invented zero Z.
- Canonical score values/format/table placement and laser descriptors remain
  data obligations. Synthetic test inputs are not canonical data owners.

## Last discarded experiment

After `f90dd28`, a contact variant introduced a world-position reference and a
float angle snapshot immediately before the rotated call. Complete comparison
was286/native280, all11 fields bound,268 full differing/extra positions.
It aligned ESP to8 with a14h local frame; native uses a10h frame without that
prologue. It did not become exact and received no runtime replay or ledger credit.
The source variant was reverted during transfer cleanup. Keep the finding in
[the callback topic](ACTOR_INSTRUCTION_HOOKS.md); raw dumps/scripts are removed.
Incoming stack/TU context is a hypothesis to investigate, not an established
cause or permission to force alignment or sweep flags.

## Verification and recovery

Only the original Japanese1.00b `resources/th12.exe` is the target. Verify it
before target-dependent work. Use `scripts/repo-python` (Capstone5.0.6), pinned
VC9 RTM15.00.21022.08 and TH12's own compiler/runtime Wine prefixes. Compiler/
Ghidra work is serialized at nice10/one CPU, with bounded Java heap. No REA,
MCP/Factory routing ceremony or sub-agents; use the repository-local Ghidra
frontend read-only. See [shared tools](SHARED_TOOLS.md).

```bash
git status --short --branch
git log -5 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/bootstrap-game.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
# Recreate only the selected owner before its next comparison:
scripts/repo-python scripts/build-match-unit.py --unit track-actor-hook-record-scale
scripts/repo-python scripts/compare-linked-function.py --unit track-actor-hook-record-scale
# Bounded actual-provider source examples, when affected:
scripts/repo-python scripts/test-secondary-actor-hook-leaves.py
scripts/repo-python scripts/test-secondary-damage.py
```

Both source drivers passed at the accepted checkpoint; damage/contact covers
both lock modes,31 actual damage samples, compression/cap/negative damage,
signed frame multiples, double graze and the real inner transition. Source
fixtures do not close concrete laser construction, canonical data or whole-game
runtime. Source/comment cleanup needs no historical cohort or full Oracle CI.
Use `ci.py --full` only for Oracle infrastructure changes.

## Storage at transfer

Completed `build/` families, receipts, raw callback disassemblies/frontier JSON,
private experiment scripts and Python caches are removed. These are intentional
cache misses: cold-build an explicit `--unit` before comparing. Accepted ledger
entries remain historical verified results; no receipts were refreshed by hand.

Preserved: canonical/private game inputs, `game/`, manuals, immutable tool
selections, both TH12 Wine prefixes, analyzer project and operational
`.analysis/factory-runtime/` Java/configuration state. No backup archive or history
rewrite was created. See [artifact policy](RE_ARTIFACTS.md). Never `git clean -fdx`.
Commit locally with `gpt-6.1-sol:`; do not push unless asked.
