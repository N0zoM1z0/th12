# Documentation index

Read [agent rules](../AGENTS.md) and [the compact handoff](RE_HANDOFF.md) first.
[Checkpoint history](RE_CHECKPOINTS.md) provides context rather than an
active task queue. The handoff records the latest transfer and its cache policy.
[Progress](PROGRESS.md) is generated from the ledgers. Topic documents retain
batch evidence and failed hypotheses; their historical codegen results must
be read with the named producer context. The handoff identifies the latest
results and storage policy. Historical raw reports/private scripts under
`.analysis/` and generated comparison caches under `build/` were intentionally
removed at the operator's request; paths in topic notes label past experiments.
Recreate a selected owner from its maintained recipe before comparing it.
A source test is separate from original-game runtime validation, and diagnostic
anchor executables are never run.

## Start and evidence

- [TH12 current reconstruction handoff](RE_HANDOFF.md)
- [Retained subsystem checkpoint reference](RE_CHECKPOINTS.md)
- [Reconstruction roadmap and batch order](RE_ROADMAP.md)
- [TH12 reconstruction progress](PROGRESS.md)
- [Origin and boundary inventory review](ORIGIN_BOUNDARY_REVIEW.md)
- [R00 animation VM dependencies and native contracts](ANIMATION_VM_DEPENDENCIES.md)
- [Reconstruction workflow](RE_WORKFLOW.md)
- [Oracle policy](ORACLES.md)
- [Tools](TOOLS.md)
- [Shared tools and isolated state](SHARED_TOOLS.md)
- [Private artifacts](RE_ARTIFACTS.md)
- [Observed architecture](ARCHITECTURE.md)
- [TH12 knowledge base](KNOWLEDGE_BASE.md)

## Shared core and archives

- [Shared core recovered from the TH11 reference](BORROWED_CORE.md)
- [Shared VC9 linked owners](LINKED_SHARED_CORE.md)
- [Chain execution and callback control flow — R03 A1](CHAIN_EXECUTION.md)
- [Shared archive and replay codecs](ARCHIVE_CODECS.md)
- [Replay/score compressor source and codegen frontier](REPLAY_COMPRESSION.md)
- [Pbg session opening and directory construction](PBG_DIRECTORY.md)
- [Pbg sessions and disk opening](PBG_SUPPORT.md)

## Runtime ownership and scheduling

- [Runtime worker stop, pause cleanup and outer shutdown](RUNTIME_SHUTDOWN.md)
- [Runtime scene ownership, ending teardown and worker lifetime](RUNTIME_SCENE_OWNERS.md)
- [Title scene lifetime and native RTTI/size contracts](TITLE_SCENE_LIFETIME.md)
- [Stored-score workspace geometry and initialization](SCORE_RECORDING_WORKSPACE.md)
- [Replay session, input chains and cursor lifetime](REPLAY_SESSION_LIFETIME.md)
- [Replay preparation, input allocation and exact append owners](REPLAY_SESSION_PREPARATION.md)
- [Replay input recorder, repeat state and exact update callback](REPLAY_INPUT_RECORDING.md)
- [Replay input playback and typed cursor interpretation](REPLAY_INPUT_PLAYBACK.md)
- [Replay end menu and dedicated secondary animation creation](REPLAY_END_MENU.md)
- [Exact render-capture requests and replay menu preparation](REPLAY_MENU_CAPTURE.md)
- [Exact replay menu dispatch, callback and pause entry](REPLAY_PAUSE_MENU.md)
- [Replay menu restoration and animation script lookup](REPLAY_MENU_DEPENDENCIES.md)
- [First replay menu state handler and exact slot deletion](REPLAY_PAUSE_STATES.md)
- [Exact replay menu slot load factory](REPLAY_MENU_SLOT_LOAD.md)
- [Replay slot disk/resource reader and register frontier](REPLAY_MENU_SLOT_READ.md)
- [Replay slot save serialization and USER metadata](REPLAY_MENU_SLOT_SAVE.md)
- [Actual replay menu/file/codec integration and storage fixture](REPLAY_MENU_FILES.md)
- [Replay menu score insertion and name initialization](REPLAY_MENU_SCORE.md)
- [Exact replay menu animation exit helper](REPLAY_MENU_EXIT.md)
- [Replay menu modes12..19 and native comparison](REPLAY_PAUSE_MIDDLE.md)
- [Replay menu modes20..26 and signed stage normalization](REPLAY_PAUSE_FINAL.md)
- [Exact dispatcher with all actual bands and multi-update runtime examples](REPLAY_MENU_ALL_BANDS.md)
- [Complete native replay startup review and callback obligations](REPLAY_STARTUP_REVIEW.md)
- [Replay startup, actual factory and ordered publication protocols](REPLAY_STARTUP.md)
- [Complete outer runtime-session startup source, branch review and codegen frontier](RUNTIME_SESSION_START_REVIEW.md)
- [Exact startup draw/loading services and replay stage reuse](SESSION_START_DEPENDENCIES.md)
- [Exact43D4 resource-owner initialization, factory and callbacks](SESSION_OWNER_43D4_CREATION.md)
- [Exact44F4 list-owner initialization and factory](SESSION_OWNER_44F4_CREATION.md)
- [Exact4534 three-chain initialization and factory](SESSION_OWNER_4534_CREATION.md)
- [Complete reference emitter refresh and character configuration](REFERENCE_EMITTER_REFRESH.md)
- [Exact runtime-session worker entry and launch](RUNTIME_SESSION_WORKER.md)
- [Exact secondary session release owner](RUNTIME_SESSION_RELEASE.md)
- [Exact replay settings initializer and value/animation dependencies](REPLAY_STARTUP_DEPENDENCIES.md)
- [Exact replay auxiliary callback, draw gate and FPS presentation](REPLAY_PRESENTATION.md)
- [Gameplay task and ASCII construction/destruction](GAMEPLAY_SCENE_LIFETIME.md)
- [Runtime session exit, retention, transition overlay and sound stop](RUNTIME_SESSION_LIFETIME.md)
- [Session child owners, replay slots and retention](SESSION_CHILD_LIFETIMES.md)
- [Session host and actor-references lifetime](SESSION_HOST_LIFETIMES.md)
- [Secondary shot configuration loading and callback fixups](SECONDARY_SHOT_CONFIGURATION.md)
- [Reference drawing and registered callbacks](SESSION_REFERENCES_DRAWING.md)
- [Reference initialization observations](SESSION_REFERENCES_INITIALIZATION.md)
- [Session host state loading and cache consumption](SESSION_HOST_STATE.md)
- [Session host update and retained animation interpreter boundary](SESSION_HOST_UPDATE.md)
- [Session host drawing and display helpers](SESSION_HOST_DRAWING.md)
- [Session actor-file records and projectile asset lifetime](SESSION_ACTOR_FILES.md)
- [Retained-pool records, paired VM lifetimes and caller context](SESSION_RETAINED_POOL.md)
- [Lower session cleanup and settings notification](SESSION_LOWER_CLEANUP.md)
- [Session owner43c4 construction and chain registration](SESSION_OWNER_43C4_CREATION.md)
- [Script viewer manager startup and loader facade](SCRIPT_VIEWER_STARTUP.md)
- [Script viewer update and native services](SCRIPT_VIEWER_UPDATE.md)
- [Reference reset and emitter animation cleanup](SESSION_REFERENCES_RESET.md)
- [Runtime session update and owned-node clearing](RUNTIME_SESSION_UPDATE.md)
- [Runtime score pursuit and extend checks](RUNTIME_SESSION_SCORE.md)
- [Script viewer drawing and registered callback](SCRIPT_VIEWER_DRAWING.md)
- [Script viewer construction, registration and factory](SCRIPT_VIEWER_CREATION.md)
- [Script viewer name-table and parent cleanup](SCRIPT_VIEWER_LIFETIME.md)
- [Host event dispatch and animation flag bits](SESSION_HOST_EVENTS.md)
- [Secondary master ownership and teardown](MASTER_LIFETIME.md)
- [Secondary master scheduling and physical accessors](MASTER_SCHEDULING.md)
- [Secondary script manager lifetime and default virtual methods](MANAGER_LIFETIME.md)
- [Secondary integer counter operations](SECONDARY_COUNTER.md)
- [Text workspace and frame clock](TEXT_CLOCK.md)

## Script execution

- [Script thread, lookup and stack helpers](SCRIPT_SUPPORT.md)
- [Script thread lifetime and typed stack values](SCRIPT_THREAD_LIFETIME.md)
- [Script arguments, references and destinations](SCRIPT_VALUES.md)
- [SCPT program installation and lifecycle](SCRIPT_PROGRAM.md)
- [Script extensions and host startup](SCRIPT_EXTENSION.md)
- [Actual SCPT resources, extensions and reference/stack integration](SCRIPT_RESOURCES.md)
- [Installed SCPT interpreter, frame and scheduler integration](SCRIPT_EXECUTION.md)
- [Script call frames, thread creation and scheduling](SCRIPT_CALLS.md)
- [Complete secondary script interpreter source](SCRIPT_INTERPRETER.md)

## Actors and motion

- [Actor execution entry register and dependency order — R04 C](ACTOR_EXECUTION.md)
- [Complete actor state update and native frontier](ACTOR_STATE_UPDATE.md)
- [Actor globals, geometry and exact instruction adapter](ACTOR_GLOBALS.md)
- [Actor instruction contracts and remaining dependency order](ACTOR_INSTRUCTIONS.md)
- [Complete actor dispatcher and whole-owner comparison](ACTOR_DISPATCHER.md)
- [Actor state callbacks, exact tracking and remaining frontiers](ACTOR_INSTRUCTION_HOOKS.md)
- [Actor instruction direct-callee register](ACTOR_INSTRUCTION_CALLEES.md)
- [ASCII text queue and formatter](ASCII_TEXT_QUEUE.md)
- [ASCII draw callbacks and overlay](ASCII_DRAW_CALLBACKS.md)
- [ASCII text pass and request extent](ASCII_TEXT_DRAWING.md)
- [ASCII glyph requests and exact sprite binding](ASCII_TEXT_REQUEST.md)
- [Exact immediate ASCII formatter](ASCII_IMMEDIATE_TEXT.md)
- [Rotated actor contact](ROTATED_CONTACT.md)
- [Recursive session actor-record emission](SESSION_ACTOR_EMISSION.md)
- [Actor instruction UI and cleanup dependencies](ACTOR_INSTRUCTION_UI.md)
- [Retained animation construction and replacement](SESSION_RETAINED_ANIMATION.md)
- [Laser construction before session area services](LASER_CONSTRUCTION.md)
- [Laser line initialization and preserving binding](LASER_LINE_INITIALIZATION.md)
- [Actor cross-system dependencies and damage integration](ACTOR_CROSS_SYSTEM.md)
- [Actor distortion and animation-ID lower services](ACTOR_SERVICES.md)
- [Actor life/time thresholds and script selection](ACTOR_THRESHOLDS.md)
- [Actor pair tween and its physical factor](ACTOR_PAIR_TWEEN.md)
- [Actor drops, pooled creation and lower math entry register](ACTOR_DROPS.md)
- [Retained item update and registration callback](SECONDARY_ITEM_UPDATE.md)
- [EnemyInf actor and state construction](ACTOR_CONSTRUCTION.md)
- [EnemyInf unlinking, VM bindings and destruction ownership](ACTOR_LIFETIME.md)
- [Shared actor and projectile motion](ACTOR_MOTION.md)
- [Actor world position and shared reference state](ACTOR_POSITION.md)

## Animation resources and VMs

- [Animation resource and texture owners](ANIMATION_RESOURCES.md)
- [Animation document lifecycle](ANIMATION_LIFECYCLE.md)
- [Animation transparent-pixel processing](ANIMATION_PIXELS.md)
- [File-loaded and uploaded animation textures](ANIMATION_TEXTURE_LOADING.md)
- [Animation VM execution — R02 B source gate](ANIMATION_VM_EXECUTION.md)
- [Actual VM consumer integration — R02 C](ANIMATION_CONSUMERS.md)
- [Animation VM arguments and destinations — R02 A](ANIMATION_VM_ARGUMENTS.md)
- [Generated animation storage and polar owners — R01 C](GENERATED_ANIMATION.md)
- [Animation VM tween initialization — R01 B](ANIMATION_VM_TWEEN_SETUP.md)
- [Animation VM timer services — R01 A](ANIMATION_VM_TIMERS.md)
- [Animation VM lookup, release marking and offset access](ANIMATION_BINDINGS.md)
- [Animation event callbacks and live relationship traversal](ANIMATION_EVENTS.md)
- [Animation tweens and random wrappers](ANIMATION_MATH.md)
- [Scene animation allocation, binding and publication](SCENE_ANIMATION_FACTORY.md)
- [Scene VM lifetime, update and Stage construction](SCENE_ANIMATION_LIFECYCLE.md)

## Rendering and geometry

- [Camera, device setup and batch submission](RENDER_DEVICE.md)
- [Rendering dependency order and missing frame/recovery owners — R03](RENDERER_DEPENDENCIES.md)
- [Scene renderer construction, destruction and registered chains](SCENE_RENDERER_CONSTRUCTION.md)
- [Registered renderer draw callbacks and camera/state transitions](SCENE_RENDERER_CALLBACKS.md)
- [Renderer world-quad buffer upload and release](SCENE_RENDERER_WORLD_BUFFER.md)
- [Animation geometry and submission](ANIMATION_DRAWING.md)
- [Animation geometry mode and parented rotation](ANIMATION_GEOMETRY_MODE.md)
- [Scene VM drawing dispatch and immediate strips](SCENE_VM_DRAWING.md)
- [World VM state, matrices and draw wrappers](WORLD_VM_DRAWING.md)
- [Billboard geometry and projected transform preparation](PROJECTED_VM_DRAWING.md)
- [TH12 immediate scene primitives](SCENE_PRIMITIVES.md)
- [TH12 fogged animation drawing](FOGGED_VM_DRAWING.md)

## Stage and cameras

- [Stage resource loading, initialization and destruction](STAGE_LIFECYCLE.md)
- [Actual Stage archive/ANM acquisition and lifetime integration](STAGE_RESOURCES.md)
- [Stage drawing, cameras and layer traversal](STAGE_DRAWING.md)
- [Stage update, object streams and mesh consumers](STAGE_OBJECTS.md)
- [Stage object culling and layer integration](STAGE_CULLING.md)
- [Stage script interpreter](STAGE_SCRIPT.md)
- [Stage mesh construction and VM rows](STAGE_MESH_CONSTRUCTION.md)
- [Retained secondary effects and concrete ending controller](SECONDARY_EFFECTS.md)
- [Stage vectors, fog and easing](STAGE_TWEENS.md)

## Input and menus

- [Joystick gameplay input and initialization](JOYSTICK_INPUT.md)
- [DirectInput device setup](DIRECTINPUT_SETUP.md)
- [Menu input, joystick configuration and selection storage](MENU_INPUT.md)
- [Joystick menu animation and sprite binding](MENU_ANIMATION.md)

## Audio

- [Music streams and sound command entry](MUSIC_AUDIO.md)
- [Music playback and decoder owner review](MUSIC_PLAYBACK.md)
- [Sound dispatch and prepared music](SOUND_DISPATCH.md)
- [Shared sound-effect request producers](SOUND_ENQUEUE.md)
