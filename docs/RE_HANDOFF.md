# TH12 reconstruction handoff — 2026-11-28

Read [AGENTS.md](../AGENTS.md), this handoff, then the selected topic and ledger
rows. This is a local checkpoint. Do not push without a new request. No
compiler, analyzer or test job is running and no uncommitted source experiment is
pending. Use the commit prefix the operator assigns to you. The last session used
`claude-opus-5.5:` with no trailer, and replayed affected units only, not the
whole historical cohort.

## State and authority

[Generated progress](PROGRESS.md) is the count authority (510 canonical exact
functions at this checkpoint, up from 446 at the start of the last session).
Source presence, exact codegen, dependency gates, native-product closure, runtime
semantics and portability are separate. `config/build.toml` is still a skeleton:
the reconstructed game is not runnable. Diagnostic address-anchor images must
never be executed as games. Bounded source tests do not establish original-game
parity. Boundaries and origins of all tracked candidates are reviewed. Executable
gaps, the provisional inventory denominator and indeterminate authorship remain
open.

| Fact | Authority |
| --- | --- |
| Native extents and source owners | `config/functions.csv` |
| Boundary / origin review | `config/function-boundaries.csv`, `config/function-origins.csv` |
| Source mappings | `config/implemented.csv`, `config/reccmp-functions.csv` |
| Accepted complete exact units | `config/matches.csv` |
| Compiler profiles, sources and bindings | `config/match-units.toml` |
| Native product status | `config/build.toml` |

## Last session (64 new exact owners)

Findings are in the knowledge base sections
[duplicate bodies, trace hooks and leaves](KNOWLEDGE_BASE.md#duplicate-body-owners-trace-hooks-and-standard-abi-leaves),
[gameplay startup and wall bounce](KNOWLEDGE_BASE.md#gameplay-scene-startup-and-record-wall-bounce)
and [STL instantiations and the second leaf batch](KNOWLEDGE_BASE.md#stl-instantiations-and-second-leaf-batch).
In summary:

- Every physical polar-pair owner is the inline `__asm` FSINCOS primitive. This
  closed the seven old FCOS/FSIN frontiers and three new copies.
- RET-only callees that still receive format arguments are empty `__cdecl`
  trace hooks. They live in their own TU (`src/DebugTraces.cpp`).
- Masked duplicate bodies are exact owners: angle differences, chain pauses,
  playfield tests and singleton releases.
- The game's own `std::basic_string<char>`, `bad_alloc` and `char_traits`
  COMDATs come from a plain explicit instantiation (`src/StlStringInstances.cpp`).
- `FirstMusicBuffer` is `MusicSoundBaseView::GetBuffer(0)`, with the constant
  index propagated by LTCG.
- Also exact: `InitializeGameplayScene` with both chain thunks, the four record
  wall reflections, the curve laser `Unlink` and `Slot50`, sound manager start,
  music requests and several standard-ABI session leaves.

Frontiers opened this session, with source, recipes and notes retained: score
publication 00431B30, arc shot 0043AB60, bounce driver 0040BEF0, gameplay loading
bodies 0042EEA0/0042EF00, curve `Slot30` 0042D800, selection follow-up 00406ED0
and `std::_Allocate<char>` 0044F0A0. `src/SecondaryContactRectangle.cpp` (437810)
is drafted source without a unit; it belongs to the record-update package below.

## Next work

1. **Cheap independent owners first.** These need no private callee ABI:
   - Rerun the masked duplicate scan after every batch.
   - Run the CFG standard-ABI scan for unsourced functions whose callees are all
     exact or CRT.
   - Check vtable/table slots: virtual and table callbacks keep standard ABIs.
     Remaining laser family slots are listed by vtable in the knowledge base;
     the 182/278/231/279-byte siblings repeat across the line, infinite and
     curve families.
   - Several size-matched frontiers are one register or schedule away. They are
     listed with their exact difference in the knowledge base.
2. **Record update package.** 004099E0 (1586 bytes) dispatches control handlers
   0040B670-0040C480. Each handler takes the record in a different register
   (EDX/EAX/EDI), so they can only match inside the real caller. It also needs
   409350, 40D6E0 (out-of-line VM `Notify` copy), 409900 (exact), the rectangle
   contact classifier 437810 and an inlined `CreateSceneAnimationVmId` path.
   Fixing `QueueMenuSound` (native EDX; signed `jl` loop bound from LFTR) also
   closes the bounce driver.
3. **Actor package (previous queue).** Seven nonexact instruction callbacks:
   see [the callback topic](ACTOR_INSTRUCTION_HOOKS.md). Then the laser
   override/data dependencies and the dispatcher/updater private-ABI contexts:
   see [construction](LASER_CONSTRUCTION.md) and [the roadmap](RE_ROADMAP.md),
   which remains at **R04 C**.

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
| `objdis.py`, `objcmp.py`, `expdis.py` | COFF candidate views |
| `setsource.py`, `setlinks.py`, `setrelocs.py`, `accept.py` | Ledger and recipe editing; run `accept.py` only after a zero-difference compare |
| `batch.sh UNIT...` | Build and compare, logging to `build/diag-*` |

They are conveniences, not acceptance authority.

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
  - loader thread 0042E9B0
  - sound manager thread 004530E0
  - shot table entry 0043A810
  - `bad_alloc` destructor 0044D2A0

## Verification and recovery

Only the original Japanese 1.00b `resources/th12.exe` is the target. Verify it
before target-dependent work. Use:

- `scripts/repo-python` (Capstone 5.0.6);
- pinned VC9 RTM 15.00.21022.08;
- TH12's own compiler and runtime Wine prefixes.

Compiler and Ghidra work is serialized at nice 10, one CPU, with bounded Java
heap. No REA, MCP/Factory routing ceremony or sub-agents unless requested. Use
the repository-local Ghidra frontend read-only. See
[shared tools](SHARED_TOOLS.md).

```bash
git status --short --branch
git log -5 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
# Recreate only the selected owner(s) before comparing:
scripts/repo-python scripts/replay-exact-units.py --unit initialize-gameplay-scene
```

## Storage at transfer

All `build/` outputs (match objects, linked PE/MAP/PDB families, receipts and
diagnostic logs) were deleted. Private decompiler dumps, logs, staged recipes and
Python caches under `.analysis/` were also deleted. Missing caches are
intentional: cold-build an explicit `--unit` before comparing. Accepted ledger
entries remain verified results; no receipts were refreshed by hand.

Preserved:

- canonical/private game inputs, `game/` and manuals;
- immutable tool selections and both TH12 Wine prefixes;
- the analyzer project;
- operational `.analysis/factory-runtime/` state;
- the small helpers in `.analysis/helpers/`.

See [the artifact policy](RE_ARTIFACTS.md). Never use `git clean -fdx`.
