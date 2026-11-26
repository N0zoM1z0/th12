# TH12 reconstruction handoff — 2026-11-26

The operator requested cleanup and handoff to another agent. No new reconstruction
was started after that request; the already-running cold builds and verification
were allowed to finish. Read [AGENTS.md](../AGENTS.md) before resuming work.

## Constraints and authoritative state

- Keep commits local. **Do not push** unless the operator explicitly asks later.
- Commit prefix: `gpt-6.1-sol:`. Maintain documentation in English.
- No REA calls and no sub-agents unless requested. Use repository-local scripts.
- Use `scripts/repo-python`; canonical target is read-only `resources/th12.exe`.
- Preserve TH12's Ghidra project/Java configuration, both Wine prefixes, private
  game/manual inputs and current comparison families. Share immutable tools only.
- Compiler/Ghidra work stays serialized, nice10, one CPU, bounded Java heap.

[Generated progress](PROGRESS.md) supplies current counts. The ledgers separate
boundary review, origin attribution, source presence and exact codegen:

| Purpose | Authority |
| --- | --- |
| Candidate extents and source owners | `config/functions.csv` |
| Reviewed boundaries / origins | `config/function-boundaries.csv`, `config/function-origins.csv` |
| Source mappings | `config/implemented.csv`, `config/reccmp-functions.csv` |
| Accepted complete exact units | `config/matches.csv` |
| Actual source/profile/binding contexts | `config/match-units.toml` |
| Whole-product status | `config/build.toml`: explicitly a skeleton |

Exact owners do not establish a runnable reconstructed game. Production TU/link
order, resources, whole-product closure and original/reconstructed runtime
comparison remain open. Address-anchor executables must never be run as games.
Real-CRT fixture tests verify owned source behavior, not original-game equivalence.

## Latest completed work

[Host events](SESSION_HOST_EVENTS.md) now covers the full `420F90..42134F` owner:
960 bytes including the seven-entry jump table. The former13-byte analyzer body
was only the entry. Read-only review accounts for263 reachable instructions,
five alignment bytes and28 table bytes, with no external interior references.
All seven event cases, eight digits, conditional separators, captured host and
fresh file/ASCII/renderer loads are sourced. Effects write6CB8 before creation
and overwrite6CB4 without releasing its previous ID.

The new flag helpers461D40/461D80 set/clear mask2 in flags47C, including related
VMs when marker018 permits. Missing IDs remain unchanged. Their full candidates
are64/64 with two operand differences at1/8, not exact. Dispatcher is828/960:
32 external fields bind correctly, but eight local offsets differ. The candidate
shares cases2/3/4's factory/store tail, reducing native11 factory sites to9.
Actual event/factory context restores settings helper422D70's EAX-settings/
EBX-amount ABI and ESI-host/EAX-event call. Its body is unchanged and stays86/90
because register saves differ. No new exact credit is assigned to these owners.

The dedicated CRT driver uses actual factory, pool, script binding/publication,
lookup, sprite binding, release, flag-bit and settings/event sources. Only VM
interpretation and Win32 guards are fixtures. All seven cases, thresholds,
callback replacement and settings reload checks pass. Current complete evidence
is `.analysis/session-host-events/`; earlier named checkpoints remain historical.

## Session ownership and important controlled contexts

All direct cleanup/retention services in [session lifetime](RUNTIME_SESSION_LIFETIME.md)
now have maintained source. Do not resume from older statements that five,
seven, nine or twelve of these services still need bodies.

- [Lower cleanup](SESSION_LOWER_CLEANUP.md): list4280D0/231,
  three-chain44A120/267 and file40FA30/193 remain exact in their controlled
  context. File cleanup marks animations before chain removal. Owner406930 has
  three removals8/C/520, not four. VM owners43DC30 and406930 remain281/273 and
  490/482; the separate primary-only `/EHsc` experiment loses one native EH
  frame209/273 and yields a nonexact482/482 for the other. Do not accept by size.
- [Retained pool](SESSION_RETAINED_POOL.md): seven exact owners,2664 records
  with paired VMs and stride9D8 in allocation666FE4h. Record construction is
  exact40 in `construct-session-retained-pool-record-host-context`; the old44-byte
  context remains a diagnostic. Genuine host array constructor address use
  preserves the native ECX VM-constructor convention.
- [Actor files](SESSION_ACTOR_FILES.md): record construction is exact59 in
  `construct-session-actor-file-record-host-context`, with its old61-byte context
  retained separately. Startup253/248 and factory152/199 remain frontiers.
  The factory outlines construction where native inlines it; recover actual
  TU/inline context rather than tuning size.
- [Host/references](SESSION_HOST_LIFETIMES.md) and
  [state loader](SESSION_HOST_STATE.md) have complete named sources. Original
  references construction/startup, host callbacks and several codegen frontiers
  remain open. The old pending-loader recommendation is superseded.

Integrated session/dispatcher/outer results and all linked-field inventories are
recorded in the latest `.analysis/session-host-events/final-summary.json`.
Independent exact ending/worker/title/replay/ASCII/gameplay contexts retain their
established lower boundaries. Arbitrarily expanding an exact producer previously
changed ending405 to413 despite unchanged child178; preserve that distinction.

## Next reconstruction work, when requested

1. Recover genuine incoming event callers420E70/276,422CE0/76 and40E5E0/321.
   Use their real constraints to investigate event bounds, shared case tails and
   settings register saves. The full960-byte switch is already sourced/reviewed.
2. Recover declaration/TU/EH context for the two VM cleanup owners and the host/
   references frontiers. Preserve callbacks, captured allocations, late field
   reloads and unconditional post-free clears.
3. Continue original callback bodies and references construction/startup, then
   native product ownership. Gameplay startup238 and recording writer639 remain
   real boundaries; recording failure status is ignored by cleanup.
4. For rendering, use [mesh](STAGE_MESH_CONSTRUCTION.md),
   [culling](STAGE_CULLING.md), [fog](FOGGED_VM_DRAWING.md) and
   [renderer](SCENE_RENDERER_CONSTRUCTION.md) records. Original private ABI/TU
   context is still needed; do not substitute padding, fake registers or masks.

Historical source batches and failed hypotheses are in the
[knowledge base](KNOWLEDGE_BASE.md) and [topic index](README.md). Their recorded
sizes describe named producer contexts, not universally current whole-program
results. Current ledgers/recipes and verified artifacts take precedence.

## Resume and verify

```bash
git status --short --branch
git log -3 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
# Optional read-only attestation of the existing analyzer project:
scripts/repo-python scripts/ghidra.py check
```

Only use `ghidra.py initialize` to recover a missing project without rewriting
ledgers. `import`/inventory export are bootstrap operations for unreviewed
inventories, not ordinary resume or cache recovery steps.

Focused recipes and the owned-source driver:

```bash
scripts/repo-python scripts/build-match-unit.py --unit dispatch-session-host-event --unit set-secondary-animation-flag-bit-1 --unit adjust-session-setting-value
scripts/repo-python scripts/compare-linked-function.py --unit dispatch-session-host-event
scripts/repo-python scripts/compare-linked-function.py --unit set-secondary-animation-flag-bit-1
scripts/repo-python scripts/compare-linked-function.py --unit clear-secondary-animation-flag-bit-1
scripts/repo-python scripts/compare-linked-function.py --unit adjust-session-setting-value
scripts/repo-python scripts/test-session-host-events.py
# Retained exact lower-owner context:
scripts/repo-python scripts/build-match-unit.py --unit destroy-session-list-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-list-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-three-chain-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-file-owner
```

Linked comparison already emits structured output; it has no `--json` option.
Frontiers return nonzero: read the complete rejection/mismatch, not only size.
Select actual affected units and consumer families. Do not replay an entire
historical cohort merely because functions share a header. Ordinary prose edits
need diff review, not recompilation; `ci.py --full` is for Oracle infrastructure.
Never run old private mutating `prepare.py`/ledger generators blindly.

## Verification and storage at handoff

The reconstruction checkpoint's complete affected comparisons, source-test log,
field inventories and receipt audit are in `.analysis/session-host-events/`.
Post-cleanup validation and reclaimed-storage measurements are retained in
`.analysis/handoff-cleanup/`. A current receipt proves artifact/source/tool
provenance, not exactness for a frontier. The final post-cleanup audit has no
missing or stale configured units. Target/game/tool identities, lightweight CI,
generated progress, local documentation links and diff checks pass. No TH12
compiler, analyzer or verification pipeline remains running at handoff.

Keep every configured COFF object family and linked PE/MAP/PDB/support/receipt
family together. Only obsolete support objects, unconfigured probes, reproducible
source-test outputs and rebuildable caches are disposable. See
[artifact retention](RE_ARTIFACTS.md) for exact retained paths and recovery.
No private inputs, tool selections, Wine prefixes, Java configuration, analyzer
project or maintained source are removed. Never use `git clean -fdx`.
