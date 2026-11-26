# 東方星蓮船 ～ Undefined Fantastic Object

Source reconstruction of the original Japanese **TH12 1.00b**, following the
[TH10 reconstruction workflow](https://github.com/N0zoM1z0/th10).

<p align="center"><img src="resources/progress.svg" alt="TH12 reconstruction progress"></p>

<p align="center"><img src="resources/title-screen.png" width="640" alt="Original Japanese TH12 1.00b title screen"></p>

This checkout bootstraps target identity, historical compiler probes, normal
COFF and linked-PE comparison Oracles, a private Ghidra project, and independent
boundary/origin/source/exact ledgers. The first shared-core batch has complete exact owners; see
[the COFF recovery notes](docs/BORROWED_CORE.md),
[linked recovery notes](docs/LINKED_SHARED_CORE.md),
[animation resources](docs/ANIMATION_RESOURCES.md),
[animation document lifecycle](docs/ANIMATION_LIFECYCLE.md),
[transparent pixels](docs/ANIMATION_PIXELS.md),
[texture loading/uploads](docs/ANIMATION_TEXTURE_LOADING.md),
[stage tweens](docs/STAGE_TWEENS.md), [music/audio](docs/MUSIC_AUDIO.md),
[playback/decoder](docs/MUSIC_PLAYBACK.md),
[text/clock](docs/TEXT_CLOCK.md), [rendering/device](docs/RENDER_DEVICE.md),
[animation math](docs/ANIMATION_MATH.md), [sound dispatch](docs/SOUND_DISPATCH.md),
[Pbg sessions/files](docs/PBG_SUPPORT.md), [script helpers](docs/SCRIPT_SUPPORT.md),
[thread lifetime and typed stack values](docs/SCRIPT_THREAD_LIFETIME.md),
[script arguments and references](docs/SCRIPT_VALUES.md),
[SCPT program installation](docs/SCRIPT_PROGRAM.md),
[script extensions and host startup](docs/SCRIPT_EXTENSION.md),
[master lifetime and ownership](docs/MASTER_LIFETIME.md),
[master scheduling and accessors](docs/MASTER_SCHEDULING.md),
[secondary integer counters](docs/SECONDARY_COUNTER.md),
[script manager lifetime and SptInf RTTI](docs/MANAGER_LIFETIME.md),
[animation VM bindings and offsets](docs/ANIMATION_BINDINGS.md),
[animation event callbacks](docs/ANIMATION_EVENTS.md),
[EnemyInf actor construction](docs/ACTOR_CONSTRUCTION.md),
[EnemyInf lifetime and binding ownership](docs/ACTOR_LIFETIME.md),
[shared actor/projectile motion](docs/ACTOR_MOTION.md),
[actor world position and reference state](docs/ACTOR_POSITION.md),
[script call frames and thread scheduling](docs/SCRIPT_CALLS.md),
[complete generic script interpreter](docs/SCRIPT_INTERPRETER.md),
[joystick gameplay input and defaults](docs/JOYSTICK_INPUT.md),
[DirectInput setup and enumeration](docs/DIRECTINPUT_SETUP.md),
[menu input and joystick configuration](docs/MENU_INPUT.md),
[menu digits, highlighting and sprite binding](docs/MENU_ANIMATION.md),
[shared sound requests and stopping](docs/SOUND_ENQUEUE.md),
[scene VM creation, allocation and publication](docs/SCENE_ANIMATION_FACTORY.md),
[VM lifetime, updates and Stage construction](docs/SCENE_ANIMATION_LIFECYCLE.md),
[Stage loading and teardown](docs/STAGE_LIFECYCLE.md),
[Stage drawing and cameras](docs/STAGE_DRAWING.md),
[Stage update, objects and meshes](docs/STAGE_OBJECTS.md),
[Stage culling](docs/STAGE_CULLING.md),
[Pbg directories](docs/PBG_DIRECTORY.md),
[archive/replay codecs](docs/ARCHIVE_CODECS.md),
[animation drawing](docs/ANIMATION_DRAWING.md)
and generated [progress](docs/PROGRESS.md).
Most of the initial inventory and the full reconstructed game build remain open.

## Target

Supply your own copy at ignored `resources/th12.exe`.

| Property | Required value |
| --- | --- |
| Version | Japanese 1.00b, original retail executable |
| File size | 737,280 bytes |
| SHA-256 | `d8d644d2e64957a3031b1a1399d0502e1ddaa5252d2c4e492770ad6717827628` |
| MD5 | `212f187591f4f1fa99eb2845d1b3cf20` |
| Image base / entry | `0x00400000` / `0x0046E81D` |
| Compiler candidate | VC++ 2008 RTM, `15.00.21022.08` |

The [pinned thcrap version database](https://github.com/thpatch/thcrap-tsa/blob/f08b582ce57bce800955dd371fc9a68dbad5b324/base_tsa/versions.js)
identifies this exact SHA as TH12 v1.00b `(original)`. The bundled `th12c.exe`
is a separate Chinese-patched executable. Full identity, PE sections, mapped
text hash and Rich records live in [config/target.toml](config/target.toml).

## Local setup

Python 3.11+, Git and the existing shared tool installations are required. This
bootstrap reuses hash-pinned tool payloads from an already provisioned VC9
repository; it creates new TH12 runtime state and never copies a Wine prefix.

```bash
python3 scripts/bootstrap-local-tools.py \
  --from-repository /path/to/th11
scripts/repo-python scripts/bootstrap-game.py \
  '/path/to/original-th12-installation'
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --execute
scripts/repo-python scripts/ghidra.py import  # once, on a fresh private project
scripts/repo-python scripts/progress.py
scripts/repo-python scripts/ci.py
```

The installation copy contains original `th12.exe`, `th12.dat`, `thbgm.dat` and
`custom.exe` in ignored `game/`. Bundled manuals are private under
`resources/private/manuals/`. Existing scores and translated data are not
copied. `bootstrap-game.py --check` verifies the pinned runtime inputs.

## Working loop

Read [AGENTS.md](AGENTS.md) and [the handoff](docs/RE_HANDOFF.md). Review a complete
TH12 boundary and origin, maintain natural C/C++, record an explicit unit recipe,
then cold-build and strictly compare only the affected units:

```bash
scripts/repo-python scripts/ghidra.py check
scripts/repo-python scripts/ghidra.py query .analysis/functions.txt list_functions 0 20 ""
scripts/repo-python scripts/ghidra.py decompile .analysis/owner.txt 0x00401000
scripts/compile-probe.sh src/Owner.cpp build/Owner.obj /TP /O2 /Gy /MT /Isrc
scripts/repo-python scripts/replay-exact-units.py --unit OWNER
```

The example flags are a probe hypothesis, not recovered production settings.
Select an accepted unit from `config/matches.csv`. `scripts/build.py` reports the open
whole-build graph rather than linking a placeholder executable.

## Project map

- [Progress](docs/PROGRESS.md): generated candidate, review, source and exact totals.
- [Oracles](docs/ORACLES.md): what each comparison can establish.
- [Tools](docs/TOOLS.md) and [shared runtime](docs/SHARED_TOOLS.md): commands and setup.
- [Workflow](docs/RE_WORKFLOW.md): acceptance and phase order.
- [Architecture](docs/ARCHITECTURE.md): observed binary structure and open owners.
- [Knowledge](docs/KNOWLEDGE_BASE.md): durable TH12 findings.
- [Private artifacts](docs/RE_ARTIFACTS.md): inputs, isolation and recovery.

Original binaries/data, tool payloads, private documents, databases and generated
decompiler text are ignored. Public CI checks declarations and syntax without
these inputs; `scripts/ci.py --full` also runs the synthetic Oracle controls.
