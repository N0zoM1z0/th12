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

## Animation VM dependency group

R00 for this group is complete. The [scoped native dependency register](ANIMATION_VM_DEPENDENCIES.md)
accounts for every direct VM callee, the four parameter helpers, dynamic hooks,
incoming direct calls and the next source packages. The next package is R01 A.

| Consumer | Required owner | Evidence and consequence |
| --- | --- | --- |
| Scene script binding | `ExecuteAnimationVm` at `00455630` | `SceneAnimationScriptBinding.cpp` executes after installing script pointers; factory work depends on that execution contract. |
| Primary and secondary VM update | Same interpreter | `SceneAnimationUpdate.cpp` uses its result for removal; saved-next traversal and callback ordering must survive integration. |
| Animation event propagation and menu highlights | Same interpreter | `AnimationVmEvents.cpp` and `MenuJoystickHighlight.cpp` execute after event publication. |
| Stage VM updates and object streams | Same interpreter | `StageSceneUpdate.cpp` and `StageSceneObjects.cpp` already call the owner; Stage packages reuse its implementation. |
| Generic secondary script scheduling | `RunSecondaryScript` at `00467170` | This separate interpreter already has maintained source; actor-specific virtual services remain open. See [interpreter ownership](SCRIPT_INTERPRETER.md). |

Independent canonical-byte traversal confirms the four candidate parameter
helpers are real dependencies. It also exposes missing timer/tween initialization
and generated-storage services, so R01 A/B/C precede R02 A/B/C. The register
retains the genuine recursive binding/factory paths and distinguishes mapped
source, CRT providers and declaration-only services. Subsequent dependency groups
can be added when selected; the CSV/TOML ledgers remain the acceptance authority.

## Shared VM storage

These identities cover the interpreter and parameter helpers. Use aliases of
the existing storage; proximity is not proof of a new original member or class.
Unproven producer semantics have an assigned later package rather than an
invented value/provider.

| Native storage | Observed contract | Reuse or ownership obligation |
| --- | --- | --- |
| `004B2ED0` | Shared float animation scale, read/written by VM and timer services | Existing `g_AnimationTimeScale` binding; VM snapshot/override/exit behavior is specified in the dependency register. |
| `004B43B8` | ASCII singleton pointer; VM fallback reads file pointer at +18FB4 and binds sprite 108h | Existing `g_AsciiScene`; preserve the actual unguarded fallback and late load. Scene publication remains R08. |
| `004CE560..004CE567` | Primary 8-byte RNG state, selected by VM flags2 bit 0 | Same supported `RandomStateView` representation as the second state. R02 A declares `g_PrimaryRandomState` in `AnimationVmArguments.hpp` and binds this distinct storage; it is not folded into the second RNG. |
| `004CE568..004CE56F` | Second 8-byte RNG state, also used by several unconditional VM random paths | Existing `g_TextRandomState`; it is not interchangeable with the primary state. RNG helper/VM selection branches must be preserved. |
| `004CE8CC` | Renderer pointer used by existing factories, lookups and draw callback | Existing `g_RenderBatch` and its overlapping physical views; game entry publishes the constructed renderer at `0044F77F`. |
| `004CE8D0`, `004CE8D4`, `004CE8D8` | Three consecutive sampled words copied into VM coordinate fields | Producer/class identity remains open for R06/R09. R01 A can expose the observed vector view, but must not infer it is a member of the following runtime object. |
| `004CED1C`, `004CED20`, `004CED24` | Three floats read by parameter helper `004551B0` | Physical aliases of `g_MainRuntime+434h..43Ch`; existing recipes already bind +434h. Remaining declarations/producer interpretation belong to R09. |
| `004CED40`, `004CED44`, `004CED48` | Another three float parameter reads | Same runtime storage at +458h..460h; do not allocate a duplicate global vector. R01 A records the projection; full producer ownership remains R09. |
| `004CEE0C`, `004CEE10`, `004CEE14` | Three additive float inputs in VM coordinate handling | Runtime aliases +524h..52Ch. Consumption is supported; original nominal fields and full initialization remain R09. |

The argument helpers' two byte maps (`004554AC`/23 bytes and `0045555C`/22 bytes)
and all five private dispatch tables are owned code data, not external globals.
The complete extents and destinations are recorded in the scoped register and
the earlier inventory review.

| Read-only constant | Native type | Observed value |
| --- | --- | --- |
| `004A3CD0` | double | 6.2831854820251465 |
| `004A3CE0` | double | 1.0 |
| `004A3CF8` | double | 0.5 |
| `004A3D10` | double | 480.0 |
| `004A3D18` | double | 640.0 |
| `004A3D58` | double | 0.0 |
| `004A3DA8` | float | -1.0 |
| `004A3DAC` | float | 1.0099999904632568 |
| `004A3DB0` | double | 0.9900000095367432 |
| `004A3E10` | float | 4294967296.0 |
| `004A4098` | float | 3.1415927410125732 |
| `004A4168` | double | -1.0 |

R02 must preserve the observed scalar types, thresholds and conversion order;
using mathematically cleaner pi/threshold values can change the native result.
These are constant identities for future source/binding work, not copied code.

## Startup and storage roots

The native startup chain is now explicit:

1. PE entry `0046E81D` calls security-cookie initialization `0047B369`, then
   tail-jumps to CRT startup `0046E69F` at `0046E822`. The analyzer labels this
   tail as a call reference; the canonical opcode is JMP.
2. CRT startup acquires StartupInfo/command-line data, initializes native CRT
   services and calls `00472D44` (`__cinit`) at `0046E781`.
3. `__cinit` conditionally calls the floating-point hook in `0049D574`, whose
   target is `00475A4B` (`__fpmath`). Its error-return initializer range is
   `[00498338,00498354)`, through `00472CA8`; only success proceeds to the
   void initializer range `[00498304,00498334)`, through `00472C8B`.
4. CRT calls game entry `0044F560` at `0046E7AD`, with stack instance `00400000`,
   previous instance zero, command-line pointer and show mode. It has the native
   four-argument/RET16 WinMain-compatible boundary; its source is still missing.
   CRT exit/exception handling remains separate from game shutdown.

The XI range contains a leading null followed in order by `0046D9C5`,
`00473E82`, `0047C02B`, `0048B4DB`, `00493DB7`, `0047AB95`. They remain explicit
native CRT/provider roots for R09 library/initializer closure, including entries
absent from the tracked function inventory. This observation does not add exact
or authored-origin credit. `__RTC_Initialize` at `0047B31D` scans the empty range
`[004AA9EC,004AA9EC)`, so it does not introduce another initializer list here.

The XC range starts with a null, then executes these entries in this order.
Exit registrations use `0046DA32` (atexit); registration order must be retained
when reconstructing global lifetimes in R09.

| Table slot | Initializer | Observed storage or registered exit |
| --- | --- | --- |
| `00498308` | `00497800` | OR `004CEE78` with 4240h; register `00497A00`, which resets worker vptr at `004CF0D8` and stops that worker. |
| `0049830C` | `00497820` | Construct 20 records of stride 10h at `004CF2B0` through `0046CE49`, using real constructor/destructor callbacks `0044B5F0`/`0044B600`; register `00497A20` for reverse array destruction. |
| `00498310` | `00497850` | Register `00497A40`: reset worker vptr/stop at `004B0CF8`. |
| `00498314` | `00497860` | Register `00497A60`, tail to sourced `ReleaseTextSurface` at `0044D5B0`. |
| `00498318` | `00497870` | Register `00497A70`: reset worker vptr/stop at `004B0E6C`. |
| `0049831C` | `00497880` | OR `004CF4A0` with 2; register `00497A90`, which passes that root to `00452F00`. Source/nominal ownership remains R09. |
| `00498320` | `004978A0` | Tail to `00454B30`: clear 52A0h bytes of sound-queue root `004CF4E8`, initialize 60 runtime records at `004D0E70` with stride 18h and definition-table links from `004AE5A0`. Reuse `g_SoundManagerQueue` storage; source closure is R07/R09. |
| `00498324` | `004978B0` | Write default binding words at `004D49EC`, `004D4B34`, `004D4C7C`. These agree with the sourced input-default values; the whole static initializer remains R07/R09 work. |
| `00498328` | `004979D0` | Register `00497AA0`, which releases Pbg session root `004D4C90` through sourced `0044B710`. |
| `0049832C` | `004979E0` | Register RET-only exit `00497AB0`. |
| `00498330` | `004979F0` | Register RET-only exit `00497AC0`; do not include the following unrelated bytes after its RET. |

The worker exit thunks store vptr `004A3738` before calling sourced
`StopRuntimeWorker` at `00464C40`. That table's slot points to sourced scalar
deleting owner `00464BF0`; its previously reviewed RTTI identifies `ThreadInf`.
See [native metadata](TITLE_SCENE_LIFETIME.md#rtti-and-physical-owner) and
[worker lifetime](RUNTIME_SCENE_OWNERS.md#worker-c-lifetime). This connects static
roots to existing source without claiming their original complete declarations
or exact product RTTI data. Initializers that only register destruction are not
evidence that the same thunk dynamically constructed the worker.

Game entry stores its instance argument at both `004CF3F8` (`0044F58C`) and
`g_MainRuntime.instance` (`0044F62E`). The former is an instance-handle cell,
not a vptr inferred from its being near other state. It initializes twelve
critical sections starting at `004CF0F8`, agreeing with runtime +810h/18h stride,
then later publishes the renderer described above.

At `0044F7E1`, game entry calls `0042F8C0`. That owner builds a chain element
with update callback `0042F000`, context `004CE8E8` and registration callback
`0042F560` in +0C, then calls sourced `AddToUpdateChain` at `00462380`.
Registration invokes +0C immediately and clears it. The decoded callback at
`0042F560` writes animation scale 1 and obtains WINMM `timeGetTime` through IAT
`00498298`, then seeds the low 16-bit words of both RNG states at `0042F58D` and
`0042F593`. This ties the VM's shared state to an actual startup producer, not
an assumed first-frame initialization. The callback and broader game-entry/frame
owners remain source tasks for R08/R09.

These roots establish the first data/initializer/register contracts. Full data
contributions, all startup services, complete original TU/link order and
untracked-gap closure remain R09; none is marked closed by this R00 record.

The complete native build graph remains empty in `config/build.toml`. Data
owners, startup, resources, imports, libraries, object order and production TU
partitions must be recovered before a reconstructed game can be linked.
