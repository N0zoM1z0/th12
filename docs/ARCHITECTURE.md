# Observed architecture

The pinned executable is a fixed-base Windows PE32 i386 GUI image with four
sections. `config/target.toml` records its observed section table, Rich stream
and full mapped-text identity. Tracked candidate boundaries and origin decisions
have been [reviewed](ORIGIN_BOUNDARY_REVIEW.md); nominal subsystem identities,
untracked executable gaps and complete product ownership remain open. The
[roadmap](RE_ROADMAP.md) defines the dependency order for closing those owners.

| Area | Current evidence |
| --- | --- |
| Startup | PE entry `0x0046E81D`; CRT/game entry split requires review |
| Input | Imports from DINPUT8 and USER32 |
| Graphics | Imports from d3d9, d3dx9_40 and GDI32 |
| Audio/time | Imports from DSOUND and WINMM |
| Assets | Original `th12.dat` and `thbgm.dat` copied privately |
| Compiler/runtime | VC9 Rich records plus mixed historical library records |
| Recovered core | Keyboard/repeat, angles, score insertion, replay primitives and Pbg streams; see [recovery notes](BORROWED_CORE.md) |
| Remaining function owners | Pending review states are closed; unknown provenance, source gaps and product-required ownership remain open |

Export provisional metrics with `scripts/repo-python scripts/ghidra.py
architecture`; outputs under `.analysis/architecture/` include function metrics,
call edges, global/string references and sparse body ranges. Use them to choose
a bounded owner, then inspect its full extent and references before naming a
subsystem within the active roadmap package. Neighboring TH10/TH11/TH128 layouts
supply hypotheses only. Exports are private, rebuildable observations; the
maintained ledgers and topic records retain review decisions after cleanup.

## First dependency group

The next R00 package prepares animation VM reconstruction. These edges already
have maintained source/recipe evidence; the complete native callee/global
register and missing-helper selection are still R00 work.

| Consumer | Required owner | Evidence and consequence |
| --- | --- | --- |
| Scene script binding | `ExecuteAnimationVm` at `00455630` | `SceneAnimationScriptBinding.cpp` executes after installing script pointers; factory work depends on that execution contract. |
| Primary and secondary VM update | Same interpreter | `SceneAnimationUpdate.cpp` uses its result for removal; saved-next traversal and callback ordering must survive integration. |
| Animation event propagation and menu highlights | Same interpreter | `AnimationVmEvents.cpp` and `MenuJoystickHighlight.cpp` execute after event publication. |
| Stage VM updates and object streams | Same interpreter | `StageSceneUpdate.cpp` and `StageSceneObjects.cpp` already call the owner; Stage packages reuse its implementation. |
| Generic secondary script scheduling | `RunSecondaryScript` at `00467170` | This separate interpreter already has maintained source; actor-specific virtual services remain open. See [interpreter ownership](SCRIPT_INTERPRETER.md). |

The first four rows motivate R02 before additional animation-consumer tuning.
R00 must follow actual native references to select helper packages, record
storage aliases, and distinguish real providers from declaration-only services
or fixtures. Record subsequent dependency groups here as they become active;
the existing CSV/TOML ledgers remain the authority for ownership and acceptance.

The complete native build graph remains empty in `config/build.toml`. Data
owners, startup, resources, imports, libraries, object order and production TU
partitions must be recovered before a reconstructed game can be linked.
