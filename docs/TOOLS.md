# Tools

| Task | Command |
| --- | --- |
| Attach existing tool payloads | `python3 scripts/bootstrap-local-tools.py --from-repository PATH` |
| Import original installation | `scripts/repo-python scripts/bootstrap-game.py INSTALLATION` |
| Verify runtime inputs | `scripts/repo-python scripts/bootstrap-game.py --check` |
| Verify canonical target | `scripts/repo-python scripts/verify-target.py [EXE] [--json]` |
| Verify tool declarations / files / execution | `scripts/repo-python scripts/verify-toolchain.py --check-declarations` / `--check` / `--execute` |
| Verify Ghidra/JDK | `scripts/repo-python scripts/verify-analysis-tools.py` |
| Bootstrap an unreviewed inventory only | `scripts/repo-python scripts/ghidra.py import` |
| Import without changing ledgers | `scripts/repo-python scripts/ghidra.py initialize` |
| Attest existing private project | `scripts/repo-python scripts/ghidra.py check` |
| Export private graph/reference metrics | `scripts/repo-python scripts/ghidra.py architecture` |
| Query attested program | `scripts/repo-python scripts/ghidra.py query .analysis/query.txt OPERATION ARG...` |
| Decompile selected owners | `scripts/repo-python scripts/ghidra.py decompile .analysis/functions.txt ADDRESS...` |
| Compile a probe | `scripts/compile-probe.sh SOURCE OUTPUT.obj FLAG...` |
| Inspect/diagnose normal COFF | `scripts/repo-python scripts/compare-coff-function.py --help` |
| Cold-build a reviewed recipe | `scripts/repo-python scripts/build-match-unit.py --unit NAME` |
| Strict COFF / linked comparison | `scripts/repo-python scripts/compare-coff-function.py --unit NAME --json` / `scripts/repo-python scripts/compare-linked-function.py --unit NAME` |
| Cold replay selected exact owners | `scripts/repo-python scripts/replay-exact-units.py --unit NAME` |
| Validate ledgers | `scripts/repo-python scripts/validate-tracking.py --require-target` |
| Generate progress | `scripts/repo-python scripts/progress.py [--check]` |
| Public checkout checks | `scripts/repo-python scripts/ci.py [--full]` |
| Focused rendering source tests | `scripts/repo-python scripts/test-fogged-vm-drawing.py` / `scripts/repo-python scripts/test-scene-primitives.py` |
| Capture original title screen | `scripts/capture-title-screen.sh [OUTPUT.png]` |

Use `initialize` to create a missing private project while preserving maintained
ledgers; use `check` on an existing project. Do not re-import inventory to resume
work or clear caches. Use `--help` for exact options. Probes require explicit
flags; `/GL` goes through the linked lane. No canonical TH12 unit is seeded from a neighboring game.
`scan-library-code.py` can suggest VC9 archive candidates, but origin and complete
boundary review remain manual decisions.

The title capture requires Wine, Xvfb, xdotool and ImageMagick. It uses a separate
runtime prefix, chooses the 640x480 startup option and writes generated settings
only into the ignored game copy. Logs live under `.analysis/runtime/`.
