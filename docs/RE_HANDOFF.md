# TH12 reconstruction handoff — 2026-12-07

The current operator-directed active package is the complete secondary actor
instruction dispatcher `ExecuteInstruction` at `0x004154D0` (17,740 native
bytes). Its natural C++ source is `src/SecondaryActorInstructions.cpp`; the
main opcode map and 143-way destination-equivalence partition are recovered.

The latest cold dispatch build captures the relative-creation name once.
260 now jumps backwards into 256/280's creator call; its interval is 204/202
and 256/280 is 383/393. Complete 17,612/17,740, all 143 ordered classes,
interval deviation 199. The only remaining direct-call role discrepancies
are in 263. Strict extent still rejects; absolute stack homes and private
reader ABIs remain open. See ACTOR_DISPATCHER.md.

The dispatcher’s perspective-camera selector `0x00402410` is cold exact at
62 bytes and one field. The real variable-renderer flush chain recovers the
selector’s private ESI/EBX inputs. The single-call dispatcher graph still
specializes those arguments; adding the real chain there leaves its main
extent at 17,612/17,740. See ACTOR_INSTRUCTIONS.md.

The positioned script binder `0x00454DF0`, used by actor state and general
scene creation, is now cold exact at 228 bytes with all five fields. A single
post-reset script-pointer capture and the actual surface-capture context
retain its native private ABI. The general factory remains 373/369 in this
graph. Cold state is unchanged at 4,783/4,773, and the retained dispatcher
relink preserves 17,612/17,740. Explicit lock/bind tails and a normal-COFF
publisher control still merge 263's second publisher and unlock. See
SCENE_ANIMATION_FACTORY.md, ACTOR_STATE_UPDATE.md and ACTOR_DISPATCHER.md.

The related damage owner `0x00439ED0` now keeps all three hit-animation
replacement calls and uses the native shot/area cursor traversal. The
selected cold owner is 1,375/1,438 with all 23 native field roles. The
manifest uses native offsets. The input-first damage position translator
`0x00422C10` is cold exact at 35 bytes with all three fields. Width-first target
and shot evaluation and the four ordered shot-overlap predicates now follow
native order. Both area rectangles finish their X tests before calculating Y.
The compiler still merges the beam and ordinary bottom tests. Strict extent,
creation ABI, aligned frame and the remaining area schedules are open.
See SECONDARY_DAMAGE.md.

December 12 dispatcher selected cold 17684/native17740, frame338h/native308h,
all143 ordered classes; strict extent rejected. Recovered separate laser and
creation/distortion bases and 256/280's native direct-first projection branch.
Region audit isolates 486 relative and 345 DIR32 candidate fields; absolute
stack homes, 260's shared creation tail and rank paths remain open. Replay
only `--unit execute-secondary-actor-instruction`. See ACTOR_DISPATCHER.md.

December 12 dispatcher laser position and constructor lane: selected cold
17660/native17740, strict extent rejected. Laser branches 602/603/611 shrink
to 415/470/389 vs native416/471/390 with the shared offset-X load. Actual graph
reverifies all four constructor owners after 3/5/6/5 field bindings. Factory
207/native208 still lacks EDI. Boundary in-place polar XY and shared return
restore the 10h frame and early EDI save: selected cold653/native677, integrated
incremental661. Two direct free-function factory trials still used a stack
settings pointer. Focused factory and boundary fixtures pass. See
ACTOR_DISPATCHER.md and LASER_CONSTRUCTION.md.

The selected boundary now restores both native float side constants,
the direct settings-field writes and the EDX-only sound call without the
artificial two-input sound context. Cold is 691/677; the retained actual
dispatcher graph has boundary 701/677 and preserves the whole dispatcher's
17,628/17,740 and 143 classes. Both boundary contexts contain all 19 native
roles, but the factory and exit/layout mismatches remain. The focused real-CRT
boundary fixture passes. See LASER_CONSTRUCTION.md.

The related line initializer `0x004287C0` now cold-builds 758/758 with all
16 native field roles (12 at native offsets). The actual surface capture
keeps the ordinary binder's native ECX/stack ABI. Strict comparison still
rejects four shifted fields; frame homes and x87/VM scheduling remain open.
The real-CRT line fixture verifies both event-2 scripts, copy and motion,
timers and optional sound. See LASER_LINE_INITIALIZATION.md.

December 12 dispatcher rank bands: native 429's `-512` compare returns and
430 reuses the proper backward edges. Selected relink17672/17740;
429/430 now74/127 on both sides with intra-region branches and call roles
verified. 514/515 now share the native backward speed tails at160/119 vs159/118;
absolute interval deviations fall to335; selected cold17672 strictly rejects.
Subsequent 517/518 retained-object relink puts all six integer reads in the
native intervals, restores both backward sharing edges, and drops deviations
to261 (17624/17740 overall). Address formation, frame, integer ABI and epilogue
differ; no exact credit.

December 12 dispatcher 526 constructs both angle phases in their actor slots.
The secondary-effect mesh caller restores the real mesh constructor ABI.
Selected cold17612/17740, frame330h/native308h; opcode526 has four differences
after all eight linked fields. Angle constructor reconfirms zero differences.
Strict dispatcher extent rejects. The subsequent 256/280, 523 and 321/323
stack-slot recovery shares the native +24h vector roles; selected relink
frame320h vs308h. 522 now has the three native difficulty tests and one row
read. Latest relink17628/17740, interval deviations230; absolute homes and
private ABI still differ. See ACTOR_DISPATCHER.md.

December 12 dispatcher opcode 273: the native post-copy float-reader
call now stays in 273 instead of sharing 277's tail. Selected cold
510/native515 for 273, complete 17628/native17740, frame320h/native308h,
143 ordered classes and aggregate interval deviation 228. Remaining
direct-call differences are 260's creation tail and 263's binding and
publication. See ACTOR_DISPATCHER.md.

December 12 direct creator `412990/582`: actual constructor, lookup and
state-update context plus actor-relative fields. Flag25/clear scheduling
reduces the selected cold dispatcher-context 582/582 comparison to 14 differences
with all 14 linked fields, native stack/RET8 and child EDI. Standalone
cold 582/582 still omits the native ECX save and fails the strict field
manifest. Real-CRT creation example passes. See ACTOR_CONSTRUCTION.md.

The actual ending startup `44A8A0/703`, another creator caller, now has
complete source. The live update `44A2D0/537` restores the startup's
native ESI/EAX, 60h frame and creation home. The selected cold recipe
uses the ordinary normal-COFF refresh plus real release and variable event
caller. Startup is 692/703 with all 37 field roles; update is 536/537 with
all 32. Strict extents still reject. The registered update callback `44A860/7` and the three-slot
sprite bank `421690/174` are strictly exact, with one and seven fields.
The bounded CRT fixture passes both locks, all four modes, live update and
retirement. `41AFF0/186` now sources the other creator caller: a
2,000-record replacement scan. With the real ending startup also
present, selected cold is 190/186 with five fields; strict extent rejects
and the real-creator fixture passes. The retained dispatcher graph with
both actual callers is 17,676/17,740, 835/836 fields and 143 ordered
classes; the 582-byte integrated creator still has 14 bound differences.
See SECONDARY_ENDING_SPAWN.md and ACTOR_CONSTRUCTION.md.

The actual create/master state updater `413840/4773` now retains the
real explicit-renderer offset accessor in its cold context. The
lookup's EDX input and 79-byte owner reappear, restoring all five
renderer loads in the updater. Selected cold is 4769/4773, 137 decoded
fields with 135 native roles. Strict extent still rejects the owner;
timer inlining, owner reloads and the frame remain open. A combined
timer/owner diagnostic covers all 141 roles at 4685/4773, not retained.
The latest mesh reset snapshot and nonempty-row guard restore the native
center, radius and square scratch homes. Selected cold 4,783/4,773 still
has 137 decoded fields and fails strict extent. Its world-position worker `413700/306` now has the native base and
flag-byte test: selected cold306/306, both fields, 25 byte differences.
See ACTOR_STATE_UPDATE.md and ACTOR_POSITION.md.

December 12 viewer Update `40EE80/1228` is exact in the actual creator
context: selected cold `--unit update-script-viewer-with-factory`, all 78
fields and zero differences. The spawn field binds the real creator at
412990h; the creator itself remains nonexact. See SCRIPT_VIEWER_UPDATE.md.

December 12 record tick `4099E0/1586` with actual sourced pool caller
`40A020/265` has selected cold1634 with all56 fields and30 native calls;
strict extent rejects. Pool support257/265, native ESI, nonexact. Recycle
`409350/162` stays newly exact in fresh cold actual tick contexts (2 fields).
The 400h direction worker `40C480/1062` now has complete source: selected
cold1060 with all28 fields and native EDI, strict extent rejection. Its
real-CRT D3DX fixture passes. Full tick link with the actual worker was
1632/1586 before adding the next control.

The tick's opening boost `40B670/113` and angular acceleration
`40B920/155` are now exact from one selected cold producer (four and five
fields). The actual polar setter must be LTCG-visible for the opening
worker's EDX lifetime. The extended VC9/CRT fixture passes. With both
workers, a selected full tick is 1584/1586, still with all 56 fields and
30 call roles; its aligned frame and late recycle exit remain open.
The real homing (`40C170/191`) and direct position increment
(`40C3B0/207`) now have source and passing extended VC9/CRT coverage.
Primary selected comparisons are 185/191 with all seven roles, and
207/207 with nine byte differences after two field bindings. The
translation masks 02h/08h at expiry, not its own bit. Neither is exact.
With both providers, selected full tick is now 1580/1586 with 56 fields
and 30 direct call roles, but strict extent still rejects the parent.
The remaining sprite-wrap calls and slot-1 velocity worker now have
source. Vertical wrap `40C0B0/183` and horizontal wrap `40C000/161`
are strictly exact with six and eight fields from one selected cold
producer with the actual tick and LTCG-visible bounds providers.
Duplicating the timer/sound in each horizontal arm restores its ESI save
and native forward join. Slot-1 `40B6F0/270` is 266/270. Both velocity workers and both wraps
have focused VC9/CRT coverage. The selected tick now binds all control
workers and both actual title-music calls to the shared direct-event
helper. The helper has its native 25 bytes and restores the tick's
explicit DI event input. This exposes the remaining allocation problem:
selected cold 1630/1586, all 56 fields and 30 calls, frame 24h vs 18h
and record in EBX vs EBP. The worker-only 1570-byte diagnostic had
dropped the required event input. See SESSION_ACTOR_RECORD_TICK.md.

December 12 record position control `40C230/369` now uses the actual vector
tween and polar providers, with saved XYZ/speed on completion. Selected cold
379/369 with native EAX and all five field roles; strict extent rejects.
The selected tick with the worker is 1630/1586, all 56 fields and 30 calls.
The extended travel/position real-CRT fixture passes. See
SESSION_ACTOR_RECORD_TICK.md.

December 12 record cleanup `40C8B0/494` now expands the actual layer-23
publication. Selected cold 495/native494 (was 291), native ESI and all 18
field roles. Sweep remains 95/native96 with all three fields in the same
producer. Strict extent rejects both; the focused real-CRT factory/cleanup
fixture passes both lock modes. See ACTOR_INSTRUCTION_UI.md.

December 12 record decoder `40AA60/2932` (the dispatcher emission chain)
now handles the skip before the switch and restores the backward polar
tail. Selected cold with its actual tick caller is 2928/native2932, native
ECX and identical 64-byte map; strict extent rejects. Native field review
corrects the ledger to 76 fields. The follow-up fixes 100h's bounce fields
and 2000000h's raw tween control copies. The selected native-frame profile
cold-builds 2948/native2932, with all 76 roles and both sound sites; strict
extent rejects. The focused real-CRT relink passes. Cold tick remains
1630/1586, and the affected dispatcher relink stays 17628/17740 with all
143 classes. See SESSION_ACTOR_EMISSION.md.

December 12 retarget worker `40BC20/329` (tick control 20h) now sources
fractional deceleration, repeat retargeting and completion. Selected cold
321/329, private EAX, all seven linkage roles; strict extent rejects.
Real-CRT sound, retarget and timer cases pass. The full tick with this worker
is 1628/1586 with all 56 fields before the fixed-heading worker.
Control 40h `40BAF0/297` is exact with the same source and real tick caller:
five fields, zero byte differences. Selected full tick is now 1626/1586;
the support owner for 20h restores its native frame and reaches 327/329,
while 40h support is 303/297. Control 10h `40B9C0/303` also matches
strictly (five fields), restoring unnormalized addition. Its shared
cold replay reconfirms 40h, and the affected tick relink moves to 1624/1586
with all 56 fields. The CRT fixture passes all three modes.
Writing the motion vectors directly and restoring rectangle-first contact
gets the selected full tick to 1590/1586 with all 56 fields; strict extent
still rejects. The real rectangle owner `437810/366` is exact in its primary
selection, five fields and actual contact transition. Both boundary shapes,
unordered-axis routing and the actual transition pass the CRT fixture.
Control 20000000h `40B800/273` now sources scaled XYZ velocity and heading.
Selected cold 269/273 with EAX input and all five roles, strict rejection.
The full tick with it and the actual contact transition is 1588/1586 with
all 56 fields; the focused real-CRT velocity fixture passes.
See SESSION_ACTOR_RECORD_TICK.md.

December 12 bomb entry406BF0/240 sourced; duplicate/timer/distortion,
positioned sound and six startup calls. Selected244/240 all13 external
and seven local; actual effect-queue CRT fixture passes. Six startup
owners still open; integrated reference update remains2544/2652.
See SESSION_REFERENCES_UPDATE.md.

December 12 active reference and defeat real-CRT fixture passes
direction priority, focus/movement, final emitter callback, interpolation,
retirement, life indicators and distortion branches. See
SESSION_REFERENCES_UPDATE.md.

December 12 active reference4364F0/1606 and defeat4381E0/387
sourced, real 72-byte direction table verified. Incremental1645/1606
37/38 external, defeat392/387 15/16. Main actual dependency graph
2544/2652,89 mapped and six local. Bomb action still open, nonexact.
See SESSION_REFERENCES_UPDATE.md.

December 12 refresh leaf412610/54 remains strict exact after
fresh selected primary cold with actual reference-update caller
and independent owner/position inputs. See SESSION_REFERENCES_UPDATE.md.

December 12 reference-update and shot-cadence real-CRT fixture passes
five states, opening cleanup, bomb/defeat/result/respawn, last area,
bounds, shot gates and14-frame/fractional timers. Five direction
alignment trials retained original95/101 body. See SESSION_REFERENCES_UPDATE.md.

December 12 reference update436BA0/2652 and three helpers437730/101,
4399D0/109,439A40/202 now sourced. Real shot/result paths, 128 damage
areas, bounds/timers, firing cadence. Incremental2536/2652 and95/96/179
helper sizes; all candidate fields mapped. Three transitive owners
remain open; nonexact. See SESSION_REFERENCES_UPDATE.md.

December 12 result-menu fixture passes twelve cases with actual
capture queue, lookup and sound-effect stop. EnqueueRenderCapture
4356D0/103 remains strict exact in fresh actual result context.
Replay-animation factory trials retained existing source.
See REPLAY_RESULT_MENU.md.

December 12 result entries433710/351 and433870/329 sourced:
mode/flag/timer selection, background capture, music, completion and
runtime restore data. Incremental342/351 and320/329, all25/23 native
external occurrences, nonexact. See REPLAY_RESULT_MENU.md.

December 12 shot-update real-CRT fixture passes actual motion,
geometry, VM retirement, both registry lists, corner boundaries,
type-specific retention and timers. See SECONDARY_SHOT_UPDATE.md.

December 12 shot update439B10/903 now sourced: 256 active records,
callback, Cartesian/polar motion, quad/type-specific culling, missing
VM/auxiliary retirement, positions and timer. Incremental923/903,
all25 native external occurrences, nonexact. Larger reference update
caller remains open. See SECONDARY_SHOT_UPDATE.md.

December 11 main menu43FDE0 actual interpreter/creation graph and
direct selection member access/captured difficulty:5328 ->5192/native5092,
all130 candidate external vs132 native,24 local,no extra roles.
Selected incremental link and real-CRT fixture pass; nonexact.
See TITLE_SCENE_LIFETIME.md.

December 11 inherited VM creation461840/216 now strict exact, all11
fields. Actual factory/pool/bind/publish/interpreter context and natural
layer-before-flag, ID-value construction. Related284/282/all14 and
general363/369/all18 nonexact. Lifecycle real-CRT fixture passes.
See SCENE_ANIMATION_LIFECYCLE.md.

December 11 SignalAndExecuteAnimationEvent4619E0/129 strict exact,
all4 fields. Actual LTCG interpreter restores aligned frame and child
loop; ordinary event461970/102 also remains exact. Fresh selected cold.
See ANIMATION_EVENTS.md.

December 11 replay drawing data: six player, ten difficulty, ten
stage labels, four replay formats and editor strings verified.
Actual ASCII queue replay/list/editor fixture passes; DrawTitleScene
140 remains strict exact in fresh real-data context. Replay/score
drawing trials nonexact; original bodies retained.
See TITLE_SCENE_LIFETIME.md.

December 11 stage/score drawing data: ten actual stage-name pointers
and six formats verified; actual ASCII queue fixture passes stage
and history drawing. DrawTitleScene140 stays strict exact in fresh
real-data context. Practice draw411/411 still transposed load/SIB
differences; six index trials retained original source. Nonexact.
See TITLE_SCENE_LIFETIME.md.

December 11 DrawTitleScene43FC00/140 now strict exact, all14 fields.
Actual reduced initializer/drawing graph; normal-COFF score and stage
drawing TUs restore both native stack calls. Fresh selected cold;
no source body changes. See TITLE_SCENE_LIFETIME.md.

December 11 main menu43FDE0 refined native shared exit tail and
four script-index loops: selected5392 ->5328/native5092, all130
external candidate roles mapped vs132 native, no extra roles,
24 local; real-CRT fixture passes. Nonexact. See TITLE_SCENE_LIFETIME.md.

December 11 opening state focused real-CRT fixture passes all five
states, slots, input and timing. Music skip449D80/59 remains exact
in fresh actual music-room/data context. Shared timer and master
file-slot trial variants rejected; source unchanged.
See TITLE_SCENE_LIFETIME.md, STAGE_TWEENS.md, MASTER_SCHEDULING.md.

December 11 independent opening owner43FCB0/292 added to reviewed
inventory and sourced: five states, real slots/vertical VM, delayed
return. Fresh selected cold280/292, all13 external roles, six local.
No established caller; not wired into dispatch; nonexact.
See TITLE_SCENE_LIFETIME.md.

December 11 music room refinement restores variable resource/sound
inputs, inline timer resets and separate sound branches:
2248 -> 2352/native2588,83/83 candidate external vs85 native,
five local, no extra roles. Real-CRT fixture passes. Nonexact.
See TITLE_SCENE_LIFETIME.md.

December 11 music room CP932 hidden-track format and eight warning
lines now actual definitions, all linked strings and repeated blank
pointer checked; real-CRT fixture uses actual strings and passes.
Music owner remains2248/2588 nonexact. See TITLE_SCENE_LIFETIME.md.

December 11 replay destructor43B450/429 strict exact, all38 fields
including EH handler: natural captured payload and buffer locals fix
four old register operands. Reduced actual title replay-save, input
lifetime and chain-remove context, fresh selected cold. See
REPLAY_SESSION_LIFETIME.md.

December 11 title dispatcher focused real-CRT fixture passes all
entry choices, actual demo factory/destructor and rotation, delayed
music, twelve page routing boundaries, time advance and real state
storage. Four affected exact owners rechecked: keyboard snapshot,
both flag-bit helpers and replay scan worker. All remain exact.
See TITLE_SCENE_LIFETIME.md.

December 11 title menu state data: eight shared integer cells and
practice keyboard snapshot now actual definitions, all nine public
symbols owned by TitleMenuState.cpp in selected full title graph.
Resumed linked dispatcher1100/1184,79/79 candidate external,17 local.
Three demo/entry variants no improvement; retained current source.
See TITLE_SCENE_LIFETIME.md.

December 11 integrated title dispatcher43F760/1184 now links all
twelve actual page owners: incremental1100/1184,79/79 candidate
external vs81 native,17 local; nonexact and no cold receipt.
Replay-delete43B7C0/18 strict exact in fresh actual replay-save
caller graph; all four new linked name constants byte-exact.
See TITLE_SCENE_LIFETIME.md and REPLAY_PAUSE_STATES.md.

December 11 result/replay name writes retained in the native cursor
branches; selected relink unchanged extent1432/1392 but now all70/74
native external occurrences; focused real-CRT test passes again.
See TITLE_SCENE_LIFETIME.md.

December 11 result/replay pages integrated real-CRT fixture passes
actual score insertion, name editing, replay factory/destructor, slot
overwrite/save/reload boundary, cancel and full teardown.
See TITLE_SCENE_LIFETIME.md.

December 11 title result-name4480C0/1484 and replay-save4489E0/1484
sourced: rank insertion, name grid, replay selection/overwrite, teardown.
Incremental linked1432/1484 with69/69 external and1392/1484 with73/73
external; both one consolidated alphabet occurrence, nonexact.
All title dispatcher page owners now sourced. See TITLE_SCENE_LIFETIME.md.

December 11 category-count40D840/25 remains strict exact in fresh
actual history/data context; linked113-byte category and48-byte key
tables byte-exact. No new exact count. Critical release37/37 still
one SIB difference after four selected variants; source retained.
See TITLE_SCENE_LIFETIME.md and STAGE_RESOURCE_SUPPORT.md.

December 11 history data/real-CRT fixture: actual113 categories,
format strings, keyboard data now defined; linked sizes/field roles
unchanged. Both history owners, real input/selection/flag initialization
pass selected runtime examples. See TITLE_SCENE_LIFETIME.md.

December 11 history page4470C0/2656 and card refresh447B20/750 now
sourced: three selectors, ten rows, filtered card names/counts,
keyboard edges/timeout and native flag initialization, exit flow.
Incremental linked2444/2656 all160 external roles and five local;
card support696/750 with16/16 mapped vs17 native. Nonexact.
See TITLE_SCENE_LIFETIME.md.

December 11 character/shot integrated real-CRT fixture passes same/changed
character, nine events, clear indicators, Extra exclusions, practice and
normal/Extra game handoff, cancel/retirement. Both owner frontiers
remain nonexact. Two further reader trials regressed to94/105;
retained89. See TITLE_SCENE_LIFETIME.md.

December 11 music room focused real-CRT fixture passes twelve tracks,
parser, scrolling/locked prompt/comments, play and failure/exit cleanup.
Reader89 retained after three regressing loop variants. See TITLE_SCENE_LIFETIME.md.

December 11 music room449360/2588 now sourced across four states:
musiccmt parser, animated track list, comments, locked preview and play,
exit/title music restore. Incremental linked2248/2588,79/79 mapped
candidate external vs85 native, five local. Nonexact, no cold receipt.
See TITLE_SCENE_LIFETIME.md.

December 11 script-rebind ID wrapper461F40/36 strict exact,
three fields, natural AnimationVmId value view plus reduced actual
lookup/file-rebind context. See ACTOR_SERVICES.md.

December 11 sprite-by-ID461EA0/36 strict exact, three fields:
AnimationVmId value view, unchanged real sprite provider context.
See ANIMATION_LIFECYCLE.md.

December 11 shot page445A40/1396 now sourced: Extra shot exclusions,
animation banks/clear indicators, practice frame10, normal/Extra start
frame40 and cancel. Incremental linked1272/1396,79/79 candidate external
vs83 native, six local. Nonexact; no cold receipt.
See TITLE_SCENE_LIFETIME.md.

December 11 character page4452D0/1892 sourced across five states:
Extra exclusion, paired shot clear indicators, nine confirmation events
and saved shot handoff. Incremental linked1764/1892,70/70 mapped external
vs76 native, six local. No cold receipt or exact credit.
See TITLE_SCENE_LIFETIME.md.

December 11 difficulty page real-CRT fixture passes normal and Extra
indicators, navigation, event ordering, confirm/character handoff, cancel
and actual VM flag-bit propagation/marker cases. See TITLE_SCENE_LIFETIME.md.

December 11 VM flag-bit owners461D40/64 and461D80/64 both strict exact,
two fields each: AnimationVmId value view with actual difficulty-page
caller and independent renderer input resolves old two-byte differences.
Fresh selected cold. See SESSION_HOST_EVENTS.md.

December 11 difficulty page444C80/1604 now sourced, all five states:
normal/Extra animation and six-shot clear indicators, input, confirm
and cancel, character handoff. Resumed selected linked1588/1604,
64/64 external vs66 native, six local. Cold interrupted; nonexact.
Title frame links the real page. See TITLE_SCENE_LIFETIME.md.

December 11 options page/display focused real-CRT fixture passes all five
rows, digit sprite/visibility, attenuation, default reset, volume bounds,
preview, cancel and joystick routing. See TITLE_SCENE_LIFETIME.md.

December 11 actual options display integration: selected cold page
828/native860,54/54 candidate external fields and6 local. Shared
highlight-tail trial808/860,52 fields/no extra roles; extent regressed,
retained828. Actual options/menu/VM/sprite real-CRT source fixture passes
all five highlight rows, digits/attenuation, volume/navigation/defaults,
preview and submenu transitions. Expanded title-frame comparison
still pending. See TITLE_SCENE_LIFETIME.md.

December 11 title slot query43F110/26 strict exact, two fields:
logical slot/scene parameter order plus AnimationVmId value-array
projection. Both same-TU linked leaves and frame COFF leaf freshly
exact. Move loop variants128/121 regressed; retained121/40.
See TITLE_SCENE_LIFETIME.md.

December 11 complete options display owners441530/4476 and4426B0/3836
sourced: row/volume VM events, digit sprites/visibility, actual audio
publication and attenuation. Selected cold4883/4476 (61/61 fields),
4169/3836 (115/115 candidate vs110 native), nonexact. Actual bodies
attached to title/options page recipes; primary rechecks pending.
See TITLE_SCENE_LIFETIME.md.

December 11 options page4411D0/860 now sourced across five states,
volume/defaults/sound preview and submenu routing. Selected cold
824/860,54/54 candidate external fields vs54 native,6 local; nonexact.
Display owners441530 and4426B0 still open. Pop48 verified again in
the reduced actual main-page context. See TITLE_SCENE_LIFETIME.md.

December 11 selection push464900/61 strict exact: increment/clamp
before exclusion clear, actual main-page context. Fresh affected
pop48 remains exact, move121 retains40 differences; menu input
real-CRT fixture passes. See MENU_INPUT.md.

December 11 main title page real-CRT source fixture passes all eight
menu routes, locked/unlocked Extra, actual registry/related event
dispatch, opening and exit delays, side VM retirement and difficulty
handoff. Allocation/interpreter/audio are fixture observation boundaries.
See TITLE_SCENE_LIFETIME.md.

December 11 menu page setter43EEE0/91 strict exact: real main-page
caller context restores native EAX owner/EDX page and timer store order.
Selected cold, one field. Existing state-setter recipe unchanged.
See MENU_INPUT.md.

December 11 main title page43FDE0/5092 now sourced across all five
states and both eight-option dispatches; 3 tables/24 local fields.
Actual VM interpreter normal COFF and 13 other real supports compiled.
Resumed selected linked5392/5092,132/132 candidate external roles mapped
vs132 native,24 local; no receipt or exact credit. Main title frame
now calls this owner; its revised link pending. See TITLE_SCENE_LIFETIME.md.

December 11 integrated title frame43F760 actual joystick/replay/practice
page calls: resumed selected linked1088/1184,77/77 mapped external vs81
native,17 local; cold interrupted before receipt. Practice page VC9 i386
real-CRT fixture passes opening, movement, unlock/keyboard, transition
and cancel/retirement. See TITLE_SCENE_LIFETIME.md.

December 11 keyboard snapshot463910/101 strict exact: actual practice
stage caller plus independent buffer input recover native ESI contract
from prior115-byte COFF. Selected cold, all six fields. See MENU_INPUT.md.

December 11 practice stage page445FC0/1016 now sourced across five states:
stored unlock availability, numeric key choice, animation and mode7 handoff.
Selected cold linked1032/1016,68/68 candidate external fields vs71 native,
six local. Nonexact. Main title now calls this real page owner.
See TITLE_SCENE_LIFETIME.md.

December 11 replay page4466A0/1408 refined to 1316 linked diagnostic
bytes, 69 external fields mapped versus75 native, seven local; real
independent worker/renderer inputs recover two missing fields. Nonexact.
Replay page now sourced across all six states;
scan worker446690/8 independently bounded and fresh selected COFF exact
(1 relocation). Main title dispatcher now calls real joystick and replay
page bodies. Selected replay cold compiled all15 objects, timed out;
resumed link1308/1408,67/75 roles; independent worker/renderer context
and state order1316/1408,69/75 roles,7 local, all observed external fields
bound. Six missing input-pressed reads. No cold linked receipt; worker
fresh COFF exact retained. See TITLE_SCENE_LIFETIME.md.

December 11 four newly bounded title menu support owners:
43F130/45 document slot1 teardown,43F160/12 gameplay frame,
43F170/12 stored clear bit strictly exact in selected cold contexts
(3/1/0 fields);43F110/26 slot lookup complete source but register
order and renderer load schedule differ. See TITLE_SCENE_LIFETIME.md.

December 11 title frame43F760/1184 now sourced: all16 page values,
idle demo replay/settings handoff, delayed music and inline timer.
Selected cold compiled primary and ten supports, interrupted link
resumed diagnostic1084/1184,77/77 external roles vs81 native,17 local.
No cold receipt or exact credit. Twelve page owners remain open.
See TITLE_SCENE_LIFETIME.md.

December 11 ending frame411100 selected cold with actual script owner
(normal COFF support retains native stack input)114/native116,5/5 fields,
48 positions. Both exact registered callbacks pass again. No new exact
credit. See ENDING_SCENE_CREATION.md.

December 11 ending animation ctor4111B0 refined selected incremental
575/native591,8/8 fields,456 diagnostic positions (initial572/7 of8/516).
Actual /Ob2 worker inline, captured first ID and real VM pool/publication/
binding providers. Dedicated revised recipe, cold pending. Nonexact.
See ENDING_SCENE_CREATION.md.

December 11 ending document loaders refined by actual independent
BeginLoad/lookup inputs and existing trace provider. Fresh cold84/84
and78/78, each strict mismatch2 register bytes, all fields accepted;
reload and worker still exact on same graph. See ENDING_SCRIPT.md.

December 11 ending transition VM uses script18/layer23, confirmed by
native callee contract. Corrected initializer incremental558/568,27
fields. Actual captured ASCII ID cell restores document load84/84 and
78/78,4 differing bytes each; reload/worker incremental zero retained.
See ENDING_SCENE_CREATION.md and ENDING_SCRIPT.md.

December 11 complete ending script interpreter411420/1664 now sourced,
all18 opcode entries/17 classes, actual resource/text/animation/timer/music
and transition providers. Selected incremental1684/1664,66/67 external
fields role-bound vs69 native,19 local fields. Shared-transition/independent
caller trial1696/1528 reverted; retained1513 diagnostic. No cold receipt
or exact credit. See ENDING_SCRIPT.md.

December 11 ending script resource/text leaves420E40/41,410B30/105
and411AA0/8 strict exact, 2/6/1 fields. Actual document load owners
410BA0/84 and411AB0/78 now sourced, cold82/84 and76/78 nonexact.
One new worker boundary. See ENDING_SCRIPT.md.

December 11 ending factory411060/96 now strict exact, all5 fields,
fresh dedicated factory-only acceptance graph with real initializer
and destructor. Earlier large selected graph timed out; initializer
recipe unchanged. See ENDING_SCENE_CREATION.md.

December 11 six ending creation/animation/frame owners now sourced.
Registered callbacks411190/10 and4111A0/6 strict exact; two new boundaries.
Factory411060/96 incremental96/96 zero differences, final cold interrupted
before receipt. Init410C60/568 cold558, animation ctor4111B0/591 cold572,
frame411100/116 cold114; interpreter411420 still open. See
ENDING_SCENE_CREATION.md.

December 11 independent scene-update context with actual mode/secondary
factory: cold163/native169, mode support743/739. Callback-address
probe restores ECX input, selected163/169 all11 fields,45 positional
differences. Incremental only for revised probe; nonexact. See
RUNTIME_SCENE_STARTUP.md.

December 11 pause timing draw callback41CD60/7 strict exact on the actual
ordinary-COFF primary context, one field; no change to prior lifetime
recipes. Full draw remains nonexact. See PAUSE_RECORD_TIMING_LIFETIME.md.

December 11 full runtime mode transition4311E0/739 and secondary session
factory422700/99 now sourced. Mode cold751/739,38/38 external and25 local
fields; factory99/99,7/7 fields,16 positional differences, both nonexact.
Actual D3D resource eviction and worker launch. Ending factory still open.
See RUNTIME_MODE_TRANSITION.md.

December 11 camera initializer refined801/native807, all69 fields,
shifted diagnostic765->633. Camera/pause focused source fixture passes
including actual VC9 format rounding and lock balance. Existing
InsertPauseContinueScore cold COFF still exact with shared type.
See RUNTIME_CAMERA_INITIALIZATION.md and PAUSE_RECORD_TIMING_LIFETIME.md.

December 11 camera native interleaving improves cold775->801/native807,
69/69 fields, shifted diagnostic765->633. Focused full byte-state camera
and pause timing/lifetime/ASCII/lock fixture passes (test-only clock).
Affected high-score COFF owner remains exact. See RUNTIME_CAMERA_INITIALIZATION.md.

December 11 runtime resource initializer42F560/226 now strict exact,
all27 fields, actual camera and pause factory plus archive/sound/text/world
and ordinary COFF VM constructor; native no-EH primary profile. Fresh
selected cold receipt after timeout/ABI experiments. See RUNTIME_SCENE_STARTUP.md.

December 11 pause timing factory41CAD0/90 strict exact, all6 fields,
actual storage constructor restores native allocation/receiver order.
Three earlier exact lifetime owners pass fresh selected cold again.
See PAUSE_RECORD_TIMING_LIFETIME.md.

December 11 runtime camera430BE0/807 and six pause timing lifetime/draw
owners now sourced. Camera775/807 nonexact. Pause registration41CA10/86,
release41CB30/19 and global deletion41CB50/29 strict exact; factory82/90,
draw193/215, actual callback9/7 remain frontiers. Three new boundaries.
See RUNTIME_CAMERA_INITIALIZATION.md and PAUSE_RECORD_TIMING_LIFETIME.md.

December 11 scene startup42F8C0/738 and five direct callback/resource
owners newly sourced. Registration cold713/738,32/40 fields; update
164/169 and initializer327/226 are support diagnostics, independent
primary cold pending. Archive174/174 field offsets reject; fade230/255
nonexact. Sound resource thread453460/107 strict exact,11 fields. Two
newly bounded entries; three lower startup owners still open. See
RUNTIME_SCENE_STARTUP.md.

December 11 eight runtime scene draw callbacks42F0B0..42F470 now
sourced (six newly bounded). Secondary/primary target42F200/141 and
42F290/141, back-buffer42F320/90 and finish42F380/33 strict exact;
remaining prepare/composite callbacks nonexact. See RUNTIME_SCENE_DRAW.md.

December 11 runtime image checksum4516A0/246 newly sourced, selected
cold246/246 with all9 fields and13 register-encoding differences.
Actual module filename/disk loader and modular word sum. Nonexact.
See RUNTIME_IMAGE_CHECKSUM.md.

December 11 eight actual runtime scene draw callbacks sourced; six
newly bounded. Select secondary42F200/141, primary42F290/141,
back buffer42F320/90, finish42F380/33 strict exact (11/11/7/4 fields).
Prepare317/321 and composites94/96,94/96,59/60 nonexact, all
fields role-bound. See RUNTIME_SCENE_DRAW.md.

December 11 actual runtime configuration disk fixture passes default/valid,
six byte bounds, version/length, receiver distinction, write failure and
lock balance. Isolated generated file, no user configuration touched.
See RUNTIME_CONFIGURATION.md.

December 11 image checksum4516A0/246 newly sourced. Selected cold246/246,
all9 fields,13 strict differences (EBX/EBP interchange only). Real
module-name/disk resource and modular word sum; nonexact. See
RUNTIME_IMAGE_CHECKSUM.md.

December 11 runtime configuration42FEB0/542 now strict exact, all62
fields. Actual existing defaults, disk load, validation, binding copy,
CP932 logs and writeback. See RUNTIME_CONFIGURATION.md.

December 11 main-loop actual configuration/checksum integration: real
RuntimeConfiguration, RuntimeImageChecksum, ReplaySettingsSnapshot,
ResourceFile bodies added to recipe. Resumed selected link main2128/2117,
203/205 fields,2007 positions; both direct providers are real source
contributions. Three unsourced direct startup owners remain. Incremental
only, no new cold receipt or exact credit. See RUNTIME_MAIN_LOOP.md.

December 11 complete normal main loop44F560/2117 now sourced, actual
startup, three schedulers, resize/device reset, restart and shutdown.
Five direct startup owners remain open. Affected cold compiled all25
supports, deadline interrupted link/receipt; resumed and refined selected
PE/MAP/PDB2128/2117, native WinMain RET16 and12Ch aligned frame restored,
203/205 fields role-bound vs202 native. Nonexact, no official cold claim.
See RUNTIME_MAIN_LOOP.md.

December 11 runtime chain lifetime: actual list clear462740/106 newly
strict exact, all9 fields. Manager destructor44F200 normal path sourced,
cold63/native127, EH/member lifetime and update ABI open. Chain update
local-memory and actual-call-context trials reverted. See
RUNTIME_CHAIN_LIFETIME.md.

December 11 runtime window startup450A70/577 and log save44F2C0/98
newly sourced. Window cold588/577, all43 fields bound, nonexact; log
save strict exact98/all13 fields. See RUNTIME_WINDOW_STARTUP.md.

December 11 complete frame scheduling450080/337,4503F0/397 and450600/286
now sourced, actual camera/chain/worker/draw and three present providers.
Cold338/337,398/397,287/286; all30/33/28 fields role-bound. Shared
update-chain stack receiver differs from native EBX. Nonexact. See
RUNTIME_FRAME_SCHEDULE.md.

December 11 real BMP writer fixture passes actual CRT and Win32 shared-file
write/open failure, all921600 pixel bytes, header, buffer/busy reset and
lock balance. No live D3D or concurrent capture test. Preparation scope
and adaptive shared-reset trials reverted (six unchanged and493->506
positions respectively). See RUNTIME_SNAPSHOT.md and RUNTIME_FRAME_PRESENT.md.

December 11 frame presentation owners450810/156,450580/119,450720/226,
4501E0/525 now sourced with actual snapshot/copy, device recovery and
clock/timing providers. Ordinary119 and paced226 strict exact (15/24
fields); preparation156/156 six stack differences; adaptive501/525
32/32 fields, nonexact. See RUNTIME_FRAME_PRESENT.md.

December 11 snapshot capture42FCA0/524 and actual CRT writer42FBB0/229
newly sourced. Writer strict exact229,26/26 fields; capture cold527/524,
38/39 fields, nonexact. Real bottom-up BGR and shared-file lifetime.
See RUNTIME_SNAPSHOT.md.

December 11 animation back-buffer copy4609D0/313 and four-slot flush
44F4B0/48 newly sourced, actual render batch and COM surface lifecycle.
Cold289/313 (3/3 fields) and58/48 (2/2), nonexact. See
ANIMATION_BACK_BUFFER_COPY.md.

December 11 complete Direct3D device creation450CC0/1338 now sourced,
actual COM HAL/REF mode/fallback/refresh paths, CP932 log literals,
camera matrices/capability checks and existing state/viewport providers.
Final cold1329/1338,115/115 candidate fields bound vs116 native, strict
extent rejects. See RUNTIME_DEVICE_CREATION.md.

December 11 complete pause record FPS update41CB70/257 newly sourced
and strict exact, all8 fields. Actual clock, unsigned frame count,
rate and pause record accumulators. See PAUSE_RECORD_FRAME_TIMING.md.

December 11 distortion frame refinement: native decay IDIV, independent
renderer capture and observed x reload, cold update515/514 (16/16 fields;
466->260 diagnostic positions); draw319/320 (20/20;136->126). Both actual
callbacks still strict exact, focused source fixture passes. See
SESSION_DISTORTION_FRAME.md.

December 11 distortion frame/timing source fixture passes actual timer,
notify/lookup, ASCII queue, recording/playback memory sequences and
code leaves, with deterministic test-only clock and unreachable
interpreter boundary. No original replay files used. Host stack-service
ABI trial and dispatcher isolated polar scratch trial were reverted;
dispatcher interval sum451->472 in trial, maintained17668/17740 unchanged.
See SESSION_DISTORTION_FRAME.md.

December 11 distortion frame/draw owners40DB40/514 and40DEF0/320 now
sourced, final cold537/514 (16/16 fields) and319/320 (20/20 fields),
nonexact. Actual registered callbacks40E040/10 and40E050/10 newly
bounded and strict exact, one call each. See SESSION_DISTORTION_FRAME.md.

December 11 complete distortion timing update40DD50/381 newly sourced
and strict exact, all17 fields. Actual clock, fmod/floor rounding,
inline encoding, stage buffer/cursor sequence and real validation/fallback
leaves. Actual validator itself still nonexact. See
SESSION_DISTORTION_TIMING_CODE.md.

December 11 actual three-chain owner release44A290/21 newly sourced
and strict exact, both destructor44A120 and CRT delete call fields.
See SESSION_LOWER_CLEANUP.md.

December 11 focused host suspend source fixture passes actual counters,
VM binding/allocation/publication/lookup/events, all three settings event
rotations, flag20h and retained-file branches, active-bank bypass and
critical-depth balance. Animation interpreter is test-only observation.
Dispatcher master-bit0 experiment restored opcode528 local sequence but
worsened total interval deviation451->459 and was reverted; previous
17668/17740 candidate retained. See SESSION_HOST_SUSPEND.md.

December 11 distortion timing word leaves40D710/82 and40D770/56
now sourced; actual replay timing caller40DD50. Setter strict exact56
with zero fields/differences, validator cold98/82 nonexact. See
SESSION_DISTORTION_TIMING_CODE.md.

December 11 complete SuspendScriptViewerHost41D560/1108 now sourced,
actual chain pause, VM bank binding, six event executions, counter updates,
locked publication and difficulty/stage paths. Existing ScriptViewerUpdate
and RuntimeSessionUpdate callers now have the actual owner. Selected cold
1071/1108, all53/53 external fields role-bound; strict extent rejects.
See SESSION_HOST_SUSPEND.md.

December 11 Spt Test focused real-CRT source fixture passes Win32
file enumeration, registered menu/draw callbacks, ASCII queue, initialized
manager scheduler, both document slots/VM release marks, worker wait/close
and balanced locks. Interpreter/archive/trace are test observation
boundaries; full load/manager factory not executed. Loader remains277/277
with eight positional differences; alternate source/profile trials
reverted. See SESSION_FILE_NAME_LIST.md.

December 11 dispatcher natural bitfield projection for324/444/446/449
restores native memory XOR/mask/XOR writes. Selected444/446/449 intervals
34/74/31 match native lengths; sum471->451, complete17668/17740,
143 classes and117/42 readers retained. Rank block trial regressed and
was reverted. Selected incremental diagnostic only.

December 11 Spt Test full destructor43E520/439 now exact, all36 fields
including parent EH handler. Actual CRT nonthrow contract and existing
worker/chain/document support profiles remove extra8-byte EH state
store. Fresh selected destruction cold context. See SESSION_FILE_NAME_LIST.md.

December 11 Hint registration423480/223 and factory423750/69 now
strict exact (11/5 fields) after fresh selected cold HintDisplayCreation
producer, actual direct lifetime, callbacks and loader/writer bodies
retained. Prior full related graph exceeded deadline; other lifecycle
recipes remain unchanged. See HINT_DISPLAY.md.

December 11 Spt Test constructor43E3E0/142 now exact: actual inline
worker constructor and ordered menu member initialization. Fresh reduced
constructor-only cold context, all3 fields and zero differences; full
related-graph attempt timed out. Historical seven lifecycle receipts
remain separate; no broader replay claimed. See SESSION_FILE_NAME_LIST.md.

December 11 Spt Test full lifetime: nine newly sourced owners, eight
previously untracked gaps. Init43E470/173, factory43E840/68, program
release43E6E0/47, release43E890/18 and43E8B0/18, registered callbacks
43EEA0/5 and43EEB0/10 all exact on one selected cold graph. Constructor
43E3E0 cold131/native142 and destructor43E520 cold447/native439 remain
frontiers. Actual existing exact DrawScriptTest43EC80 reused.
See SESSION_FILE_NAME_LIST.md.

December 11 script preview refinement: MAX_PATH filename restores native
108h frame, selected loader277/277,10/10 fields, diagnostic12->8.
Independent runtime/mode context gives controller934/934,36/41 fields,
diagnostic762->470; worker still zero. Incremental diagnostics only.

December 11 SessionOwner4528 independent script preview: complete
update43E8D0/934 and load43E720/277 sourced with actual menu, worker,
filename, resource, program, manager and scheduler services. Selected
cold918/934 (35/41 fields) and277/277 (10/10 fields,12 diagnostic
differences), nonexact. Newly bounded worker43E710/8 is strict exact
with real loader call. See SESSION_FILE_NAME_LIST.md.

December 11 SessionOwner4528 filename list cleanup43E380/83 newly
sourced and exact after selected cold build (both CRT free fields,
zero differences). Actual destructor43E520 and reload43E8D0 callers
reviewed; their source remains open. See SESSION_FILE_NAME_LIST.md.

December 11 Hint init/factory refinement: preserve actual loader's
stack ABI via ordinary-COFF caller and direct native factory failure
cleanup. Selected incremental223/223 and69/69 with all11/5 fields
and zero positional differences; prior destructor and release wrappers
also zero in same selected context. Official affected cold producer
interrupted at link; no new exact credit. Full source fixture passes.

December 11 full Hint lifecycle source fixture passes real CRT, disk,
chain registration/removal, VM allocate/bind/publish/lookup and tween.
Three scale/alignment branches, opacity regions, ring wrap, related VM
mark, mode2 save/secondary bank/cap255 and lock balance covered.
Interpreter, lower text adapter, logging and unused archive are test-only
observation boundaries. No original runtime equivalence claim.

December 11 full Hint lifetime: five newly bounded gap entries.
Destroy423580/362 and release wrappers4237A0/18,4237C0/18 exact after
selected cold replay (23/2/2 fields). Init423480 cold223/native223
field-offset rejection; factory423750 cold57/native69 extent rejection.
Actual chain registration, load/save, VM marking and cleanup integrated.
See HINT_DISPLAY.md.

December 11 complete Hint persistence424CC0/2470 now sourced, real
shared-file services, CP932 header, secondary banks and 255-record cap.
Selected cold2454/2470 with all200/200 native fields role-bound; strict
extent rejects. See HINT_DATA_SAVING.md.

December 11 dispatcher independent area-service inputs: actual dynamic
center/radius/filter/protection context recovers all four separate
512/513/532/533 branches at56/native57 bytes, explicit second-service
protection argument. Selected full17676/native17740, aggregate interval
deviations520->471; all143 classes,117/42 reads. Center private ABI
and radius stack home remain open. Selected incremental comparison.

December 11 Hint lifetime: independently recovered four gap entries.
Construct423380/241, pause423560/30 and actual draw4241A0/6 exact after
selected cold comparison. Native frame423ED0 returns one; actual update
callback424190/10 sourced. Corrected selected incremental publication
1780/1768 (63/65), frame634/681 (12/14), callback7/10 (1/1), no exact credit
for these three. See HINT_DISPLAY.md.

December 11 full Hint display owners4237E0/1768 and423ED0/681 now
sourced, actual animation allocation/bind/publication, three formatter
variants and tween, ten-slot release/opacity/update. Selected cold
1709/1768 and620/681, all63/11 candidate fields role-bound vs65/14
native. Strict extent rejects. See HINT_DISPLAY.md.

December 11 Hint display dependencies: positioned formatter460760/157
and centered4608F0/213 fully sourced with real adapter/GDI providers.
Selected cold148/157 and223/213, all4/5 fields role-bound; strict extent
rejects. See SPRITE_TEXT.md.

December 11 focused Hint loader source fixture passes with real VC9 CRT,
Win32 resource disk reads and balanced critical section; all fields,
list copy/primary-only, cap255, malformed closing quote and mismatch
cleanup covered. Archive and trace are test-only observation boundaries.
No original runtime parity claim.

December 11 new medium owner LoadHintText424240/2002 fully sourced
with actual resource, line parser, constructor, append and two stage
banks; final selected cold1997 bytes, all71 candidate links role-bound
vs72 native, strict extent rejects. ClearHintLists4236F0/81 exact with
both delete links; constructor423340/60 cold60,32 differing bytes.
The 3/61 keyword tables and 88h record layout are maintained.
See HINT_TEXT_PARSING.md.

December 11 Hint text parsing: four newly sourced helpers for upcoming
424240/2002 parser. Lookup4241B0/83 exact, zero fields; trim424B50
103/116, split424B00 75/75 field offsets differ, read424A20 222/210.
Selected cold helper graph. See HINT_TEXT_PARSING.md.

December 11 music fade request00430270/80 newly sourced: native scale
selection, float rounding and actual opcode5 enqueue. Fresh selected cold
80/native80 and all5 links replay,21 differing branch-layout bytes. Not
exact. See MUSIC_AUDIO.md.

December 11 dispatcher object vector: 604/605 share one actual position
snapshot, restoring native stack+24h/28h/2Ch and 605 interval80/native80
(was92). Selected full17628/native17740, aggregate deviations542->520;
all143 classes and117/42 reads retained. Frame2D0h vs native2D8h remains
open; no padding or exact credit. Selected incremental comparison.

December 11 independent list-owner deletion wrapper00428230/21 is newly
sourced and exact, real destructor004280D0 followed by CRT deletion and
original address return, both linked fields replayed. Original incoming
reference remains open.

December 11 dispatcher service context: independent real settings, score
and popup inputs recover native settings receiver and explicit white color
argument in424/535 (26/native26 and40/native41, previously19/33). Selected
full17624/native17740, 143 classes and117/42 member reads; aggregate
interval deviations549->542. Incremental selected link only.

December 11 value pickup/cross fixture passes full-queue/cap, first
value, phase4 rotation, real queue/refresh/lookup/tween and output aliases.
Factory/interpreter/popup are test-only observations. Existing actor
pair-tween fixture passes; full dispatcher execution remains unproved.

December 11 vector cross product: separate 00431780/75 newly sourced
and exact, native output/left/right private ABI and alias-safe local
result. Existing inline camera expression unchanged; original caller
and nominal declaration open.

December 11 dispatcher endpoint refinement: 301/303 selected endpoints
347/native347 (was339); nested reflection in304/306/328/330 245/native245
(was253); 305/307/329/331 independent pointer selection, normal-mode-first
and paired word copies588/native595. Selected full17616/native17740,
142-interval absolute deviations565->549, all143 classes and117/42 reads.
No exact credit.

December 11 item value pickup: 004270B0/262 complete natural C++ using
actual queue, tween and refresh dependencies; cold259 bytes, all18
fields role-bound,240 diagnostic differences. Native EAX selector/ECX
item restored; strict extent rejects. See SECONDARY_ITEM_VALUE_PICKUP.md.

December 11 item ending/value event fixture passes56 transition
combinations and four animation refresh cases, real callbacks/lookup,
queue reload and cyclic slots. Factory/interpreter are test-only
observation boundaries. Drawing snapshot and item-bind ABI trials
rejected; no original runtime proof.

December 11 dispatcher random context: independent actual RNG inputs
restore two native ESI text-state loads and motion stack home/EDI tween
in312/313, interval651/native653 (was624). Selected owner17,616/native17,740,
all143 classes and117/42 reads. Reproducible probe recipe; incremental
relink, no full cold receipt.

December 11 value animation refresh: 004214B0/473 complete natural
C++ using existing host auxiliary slots and queue. Selected cold471
bytes, all15 fields role-bound,351 diagnostic differences. Three
regular slot events, selected highlight and effect creation recovered;
actual caller owners remain open. See SESSION_VALUE_ANIMATION_EVENTS.md.

December 11 item ending transition: 004271C0/104 newly sourced and
exact, controller time/mode/type eligibility and three clears. Explicit
mode0 failure restores five-entry local table; all7 fields replayed.
Actual four 00425C20 callers reviewed.

December 11 item draw refinement: full established rendering provider
set recovers EAX VM/stack renderer in both calls; nonempty do-while
countdown restores native loop tail. Selected relink335/native335,
all13 fields role-bound,31 diagnostic differences (was69). Cold build
interrupted after21 support objects; remaining eight compiled and
retained-object link completed; no cold receipt or exact credit.
Focused real-CRT item/tween fixture passes again.

December 11 dispatcher ID-slot values: 259/262/269/274/275/276 pass
existing typed AnimationVmId aggregates, removing temporary stack
construction. Across142 bounded intervals sum of absolute deviations
631->587; full selected17,600/native17,740, all143 classes and117/42
member reads. Local structural progress, not exactness.

December 11 ID-slot offset event: 00421820/16 newly sourced and exact,
typed aggregate argument and actual notify provider. Distinct from the
existing direct-VM 00421A10 owner. Original incoming reference open.

December 11 item animation dependencies: 004061E0/41 and 00427B00/72
now sourced with real reset/bind bodies. Selected cold30/41 and70/72;
BindScript private ABI and tail call differ. See SECONDARY_ITEM_DRAWING.md.

December 11 item draw/tween/value source fixture passes. Actual CRT
conversion and storage paths, 2648-record traversal, post-draw marker
ordering, timer and signed value rules checked. Rendering is a test-only
observation boundary; no original-game execution claim. Replay scan
local/scope/argument trials retained301 bytes and were discarded.

December 11 new item drawing owner: 00427230/335 complete natural C++
with native 2648-record bound (not2664 allocation), primary/secondary
VM selection, coordinates and alpha. Selected cold335 bytes, all13
fields role-bound,69 positional differences. Strict layout rejects.
See SECONDARY_ITEM_DRAWING.md.

December 11 position tween setup: 00427B90/228 newly sourced and exact
with all seven linked fields. Two independent control-vector memcpy
operations recover six native global word reads; real music-comment and
item caller contracts reviewed. See ANIMATION_POSITION_TWEEN_SETUP.md.

December 11 scaled settings value leaf: 00427CA0/37 newly sourced and
exact with two linked fields. Reuses the reviewed graze settings
projection; three real 00425C20 caller sites.

December 11 dispatcher327: scoped volatile flag references retain the
two observed motion mask passes and vector-store order. Interval235/235
(was218), selected full owner17,632/native17,740, all143 classes and117/42
reads. Original volatile qualification and private ABI remain open.

December 11 focused fixed-event/four-step random real-CRT fixture
passes callback ordering, state advancement, count wrap and lock balance.
Existing actor pair-tween helper fixture also passes; no whole dispatcher
runtime proof is claimed.

December 11 dispatcher 321/323: separate selected speed/radial/radius/
ratio/tilt values recover native x87 selection sequences. Interval721/715
(was708); 309/311 becomes528/native528. Selected complete17,604/native17,740,
frame0x2d8, all143 classes and117/42 reads. Register/stack gaps remain.

December 11 random four-step leaf: 00464580/45 newly sourced and exact,
four real RandomNext16 links replayed. Four-word union preserves actual
state advancement and native temporary/receiver; returns first two
resulting seeds. Original incoming reference remains open.

December 11 fixed event leaves: 0040D5D0/45 and 004219E0/45 newly
sourced and exact. Native callback-before-event write, two returns;
actual 00425C20 callers reviewed. See ANIMATION_EVENTS.md.

December 11 dispatcher 309/311: distinct conditional endpoint values
restore the native x87 selection paths; explicit nonpositive-duration
clears preserve speed-then-radius order. Interval525/native528 (was515),
selected owner17,588/native17,740, all143 classes and117/42 reads.

December 11 dispatcher 434: compute the signed rank interpolation
result before resolving IntDestination. Interval73/native73 (was77),
native arithmetic/store order, selected owner17,584/native17,740,
frame0x2d8, all143 classes and117/42 member reads. Private reader ABI
remains open. Selected incremental relink only.

December 11 separate script-test drawing: 0043EC80/538 now exact, all41
linked fields and every byte replayed in a fresh selected cold build.
Independent state3 CameraVector lifetime restores the native position
LEA missing from the initial534-byte candidate. Extended real-CRT ASCII
queue source fixture passes all drawing states. See SCRIPT_TEST_DRAWING.md.

December 11 title event3 slot exact: 0043F010/21 uses a slot-first
interface and the existing typed AnimationVmId bank value. Native
register load and single link match; the 0043EFD0/32 owner stays exact
after rebuilding both affected units.

December 11 chain cleanup leaf: 00462330/12 now has complete natural
C++ and strict cold zero differences. Two physical unwind callers clear
the three callback fields of the 24h chain elements. Nominal destructor
declaration remains open.

December 11 dispatcher 427: retain integer divisor and rounded ratio
before the final slot read, matching the native arithmetic order.
Interval84/native84; outgoing argument setup still differs. Selected
owner17,588/native17,740, all143 classes. No exactness.

December 11 title slot event3 exact: 0043F010/21 uses ordinary slot-first
inputs and the typed by-value AnimationVmId record. Native EAX scene,
ECX slot and EDX ID load/push restored. Both affected slot-control
owners cold-rebuilt and compared with zero differences.

December 11 title slot creation: 0043EFA0/37 newly sourced at35 bytes,
using actual file/slot/layer23/null-position/zero-flags inputs and the
maintained animation factory. Factory aggregate ABI remains open; no exact.

December 11 dispatcher427: integral counter divisor and direct host-call
argument evaluation restore native fidiv, float rounding and outgoing
stack store before the final argument read. Interval84/native84; complete
selected17,588/native17,740, all143 classes and117/42 member reads.

December 11 dispatcher record setters: 502/504/505/508/600/601 use one
typed state-relative emission accessor, restoring native store offsets.
Each interval is one byte longer than native; selected complete owner
17,588/native17,740, all143 ordered classes and117/42 member reads.

December 11 title slot script-ID leaf: 0043F0F0/21 newly sourced and
exact with its real aggregate-return lookup provider, one link replayed.
Slot-first ordinary C++ signature restores the native private ABI;
original incoming reference and declaration remain open. The extended
real-CRT replay-menu dependency fixture passes the indexed slot lookup.

December 11 new medium owner: ScanTitleReplaySlots 00446560/304 now
has full natural C++ with native aligned frame and both enumeration loops.
Selected cold owner301 bytes; combined CRT stack cleanup leaves a three-byte
extent gap. All21 fields bound diagnostically. Strict extent rejects.
Focused real-CRT/Win32 temporary-directory scan fixture passes (observed
loader boundary only). See [title replay scan](TITLE_REPLAY_SLOT_SCAN.md).

December 11 dispatcher threshold slots: 414 caches the typed actor
owner and updates its lifeThreshold before the script helper; 421 uses
the corresponding frameScript field. 414 interval84/native80 (was90),
421 remains33/native33. Complete selected17,588/native17,740, all143
classes and117/42 member reads. Private helper ABI remains open.

December 11 title slot control: 0043EFD0/32 newly sourced and exact
(event1 then clear ID); 0043F010/21 newly sourced, three register
encoding differences with its only link replayed. Actual event
providers retained. See ANIMATION_BINDINGS.md.

December 11 dispatcher 500: state-relative reset/default stores recover
the native record and vector bank displacements, interval163/native164
(was154). Complete selected17,588/native17,740, frame0x2d8, all143
classes and117/42 member reads. Selected incremental comparison only.

December 11 title related-animation events: 0043F0A0/80 newly sourced
and exact with four links. Notify-only 0043F040/90 also sourced, candidate95
bytes. Real lookup providers preserve the native caller ABI; interpreter
link is external to this diagnostic. See ANIMATION_BINDINGS.md.

December 11 dispatcher 279: restore the separate indexed X store and
state-relative Y/Z stores. Interval82/native82 (was72), selected
owner17,576/native17,740, frame0x2d8, all143 ordered classes and117/42
member calls. No exactness claimed.

December 11 root-inclusive script-ID lookup exact: 00462060/75 now
returns the ID directly through the matched draw-node VM field. Fresh
selected cold zero differences with both linked fields; real-CRT replay
menu dependency fixture passes. The two wildcard lookup owners retain
their distinct semantics.

December 11 related-script lookup exact: 00462020/53 now returns the
matched node's VM field directly, preserving native cursor/VM registers
and separate returns. Fresh cold zero differences; existing wildcard
and signed-script real-CRT fixture passes again.

December 11 dispatcher 325/326 target selection: Y then X sentinel checks
followed by a grouped CameraVector write. Interval397/native397 (was373),
selected owner17,560/native17,740, frame0x2d8, all143 classes and117/42
argument calls. Native comparison order and motion stack home restored;
register and stack-offset differences remain.

December 11 card-category leaf: CountStoredCardCategory 0040D840/25
now has complete natural C++ and strict cold zero differences with its
sole external table linkage replayed. Actual menu callers consume the
count in a page-count expression. Data placement remains open.

December 11 dispatcher 312/313: coordinate-first boundary comparisons
recover the native x87 operand order and status tests; explicit near-angle
branches restore the native ordered tests. Selected interval624/native653,
owner17,544/native17,740, frame0x2d8, all143 classes and117/42 reads.

December 11 additional position-angle copy: 0046A4E0/52 newly sourced
and exact, one CRT field replayed, zero differing bytes. Independent
indexed-vector probe; original incoming reference and nominal type open.

December 11 dispatcher difficulty/count refinement: 521 preserves both
native rounded speed stores; 519 retains the index until endpoint reads
finish and uses the state-relative count record. Intervals159/native159
and171/native171 (was142/173), complete selected17,540/native17,740,
frame0x2d8, all143 classes and117/42 member reads. No exactness claimed.

December 11 related-script lookup: 00462020/53 now has natural C++
source at49 bytes with native ESI/EDX inputs. The root-specific wildcard
rule is distinguished from 00462060. Strict extent rejects; focused
real-CRT source fixture passes. See [animation bindings](ANIMATION_BINDINGS.md).

December 11 dispatcher speed tail: the double evaluation local preserves
the first rank-selected speed until its field store, removing the extra
x87 scratch store/reload in 514/515. 515 interval158/native118 (was166);
complete selected17,524/native17,740, all143 classes and117/42 calls.

December 11 animation sprite-by-ID leaf: BindAnimationVmSpriteFromId
00461EA0/36 has complete natural C++ and a selected cold comparison, all
three links replayed and two register-encoding differences. The real-CRT
animation-bindings fixture passes both new ID-slot wrappers.

December 11 animation offset leaf: CopyAnimationVmOffsetFromId
00461DD0/45 is newly sourced and exact, both linked fields replay.
The probe preserves the actual ID-slot/position inputs and independent
renderer input to the real lookup. See [animation bindings](ANIMATION_BINDINGS.md).

December 11 music-comment read refinement: 00449DC0 now has its native
89-byte extent and exact final separator loop, seven strict differences
at +18..+24 (decimal). Both line owners cold-rebuilt; skip remains exact,
real-CRT line examples pass. No exact promotion for the read owner.

December 11 dispatcher count refinement: 506/517/518 share the native
low-count read and two-count write tail; 522 reloads and bounds its second
difficulty selector before one argument read. Selected member argument
read counts117/42 now agree with native (was121/42), all143 classes and
five BindScript calls retained. Owner17,524/native17,740, frame0x2d8;
shared-block scheduling and selector encoding remain open. No exactness.

December 11 dispatcher publication refinement: 273 uses distinct VM
preparation arms and a shared binding/publication/unlock tail, restoring
the native five member BindScript calls across the dispatcher. Interval
503/native515 (was584); selected owner17,588/native17,740, frame0x2d8,
all143 ordered classes. This is structural progress, not exactness.

December 11 title music-comment parser: 00449D80/59 is newly sourced
and exact; 00449DC0/89 has a natural C++ source frontier at90 bytes
with native ECX/EDI/stack input convention and 37 differing/missing
positions. Both were cold-rebuilt; the real-CRT line fixture passes.
Both are dependencies of the unsourced 00449360/2588 music-comment menu.
See [line helpers](TITLE_MUSIC_COMMENT_LINES.md).

December 11 dispatcher scalar refinement: 426 retains its x87 square input
without an extra spill; 525 uses direct sentinel flag stores. Intervals
23/native23 and116/native116 (was31/132). Selected owner17,684/native17,740,
frame0x2e0, all143 ordered classes. Overall length gap increased to56, but
these two native instruction sequences are structurally closer.

December 11 steering follow-up: the young-shot condition and explicit
double-to-float absolute value recover the native arithmetic and >=60
block order. Fresh selected cold owner495/native500, all17 fields bound
diagnostically, 295 differing/missing positions. The cached-pointer clear
tail and master/zero registers remain open. Focused source fixture passes
after rebuilding the changed TU and relinking its support context.

December 11 additional XY-angle leaves: 004088F0/31, 00439380/31 and
004393A0/35 all pass strict cold replay (one CRT field each). The latter
uses a plain volatile float local to preserve the observed rounded scratch
store/reload before the output store and ESI-to-EAX pointer return. All
three affected units were freshly rebuilt and compared with zero differences.

December 11 dispatcher vector refinement: the typed state-relative cursor
restores the native offsets in both position vector banks for 501/602/603/611.
Selected owner17,716/native17,740 (24 short), frame0x2e0, all143 ordered
classes. The four branch intervals are237/422/477/396 versus234/416/471/390.
No exactness claimed; register/ABI and other layout gaps remain.

December 11 new math leaves: 0043AC30/47, 0043AC60/48 and 0043AC90/31
all pass strict selected cold comparison, each with its sole CRT linked
field and zero differences. The shared-selector probe emitted shorter
frames; independent typed indexed probes recover each complete owner.
Original incoming reference and nominal types remain open.

December 11 new complete source: `UpdateSecondarySteeringShot` 0043A480
now has natural C++ and a cold selected recipe, 499/native500 bytes with
all17 linked fields bound diagnostically. Strict extent rejects; the
register/branch schedule remains open. Focused VC9 real-CRT shot steering and
math source tests pass. See [shot steering](SECONDARY_SHOT_STEERING.md).

December 11 dispatcher rank-speed refinement: 514/515 now share the native
middle/low read paths and middle speed-store tail. Actor float-reader call
sites return to 42. Selected owner17,624/native17,740 (116 short), frame
0x2e0, all143 ordered classes. The 514 middle block still follows 515,
and a scratch spill remains; no exactness claimed.

December 11 leaf: `SecondaryShotPositionAngle` 0043AD50 is now sourced
and cold-exact (52 bytes, one CRT linked field, zero differences). The
actual shot motion/actor world-position field probe retains ECX/EAX.
The 500-byte steering caller 0043A480 now has a separate source frontier.

December 11 further dispatcher refinement: opcode 501 uses the existing
state-relative emission record view until the producer call, restoring the
position displacements and indexed origin-Z comparison. Interval
212/native234 (was190); complete17,544/native17,740 (196 short), frame
0x2e0 and all143 ordered classes. Selected incremental comparison only.

December 11 next selected dispatcher result: opcode 516 restores the two
rank loads, native x87 interpolation schedule and state-relative speed
field displacements. Interval 174/native175 (previously153); complete
17,528/native17,740 (212 short), frame0x2e0, all143 ordered classes.
Selected incremental relink, no exactness claimed.

December 11 selected dispatcher result: opcode 433 now uses separate rank
band destination/read arms, recovering its native 100-byte interval and
shared difficulty/432 write paths. Selected primary-TU relink yields
17,496/native17,740 bytes (244 short), 0x2e0 frame, 143 ordered opcode classes.
Focused actor instruction host test passed; subsequent test batch timed out.
This is not a fresh canonical cold receipt or exactness.

December 8 current selected result: `ExecuteInstruction` contributes 17,480
bytes versus 17,740 native (260 short), frame `0x2e0`, with the exact native
143-class opcode destination partition. Opcode 429/430 now resolve their
float destinations within each rank-selected arm before reading the selected
argument; their intervals are 39/151 versus 74/127 native.
`SetEmissionPosition` adds origin/world position before offset in native x87
operand order. Current measured intervals: 501 190/234; 514 81/159; 515
137/118; 532 13/57; 533 54/57; 312/313 620/653. The 514/515 source retains
the shared `writeEmissionMinimumSpeed` tail. Six focused VC9 i386 real-CRT
suites pass (instruction hosts, instruction presentation, session actor
emission leaves, pair tween, pair angle/length, and actor hook leaves).
Opcode 532 still shares most candidate code with 533; that control-flow/codegen
difference remains open. Strict complete-owner comparison rejects; no exactness
is claimed and no full-game cold replay was run. This entry supersedes the
17,424-byte 312/313 checkpoint below.

December 8 latest selected dispatcher result: opcode273's two native
flag-selected publication arms are restored as explicit C++ branches. Each
arm resolves the script/file arguments in native order and calls the natural
`PublishAtActor` helper with its relative/world-position selector; the common
post-publication VM updates remain shared. A fresh selected cold build owns a
17,376-byte primary PDB contribution versus 17,740 native (364 short), an
improvement of 160 bytes over the previous 17,216-byte shared-arm checkpoint.
The stack reservation remains 2D0h. Focused actor-instruction-host,
instruction-presentation and actor-hook-leaf real-CRT tests pass. Strict
complete-owner comparison still rejects; this is not exactness and no full-game
cold replay was run. This latest branch-local result supersedes the older
17,216-byte summary below.

December 8 next selected dispatcher result: opcode325/326 now use two natural
`CameraVector` control-point temporaries, matching the native grouped XY/Z
local lifetime while retaining the independent motion and tween pointer
selections. Argument evaluation is still 3,4,1,2,5,6 then integer duration 0.
The full owner is 17,424/native17,740 bytes (316 short), with frame2E0h versus
native308h. The 325/326 arm is 373/native397 bytes; the previous scalar-local
form was 353 bytes, so the vector temporaries recover20 bytes of native branch
shape and reduce the complete-owner gap by48 bytes. Four focused VC9 i386
real-CRT suites pass: instruction hosts, instruction presentation, pair tween
and pair angle/length. The strict comparison receipt is stale after the selected
incremental relink; no exactness is claimed and no full-game cold replay ran.
This is the latest selected result and supersedes the 17,376-byte opcode273
checkpoint above.

December 8 latest dispatcher refinement: 312/313 now preserve two independent
source-level pointer choices. The motion uses `opcode == 312`/`else`, while the
pair tween uses `opcode != 312`; over this two-opcode switch arm these are
complementary predicates, and VC9 emits two separate compares against native
constant 0x138 rather than commoning them. The second compare reuses the first
constant through a register move, so it is structurally close but not byte exact.
The complete owner remains 17,424/native17,740 bytes (316 short), frame2E0h;
312/313 remains 620/native653 bytes and 325/326 remains 373/native397. Four
focused VC9 i386 real-CRT suites pass: pair tween, pair angle/length, instruction
hosts and instruction presentation. Strict full-owner comparison remains
nonexact; no full-game cold replay was run. This latest source shape supersedes
the preceding shared-comparison 312/313 form.

December 7 active result: commit `0ae857b` preserves the 514/515 shared
rank-speed dispatch. The direct-record-write refinement is recorded below.
Commit `52c9e78` restores the 602/603/611 laser record view
(`records` at `0x48c`, stride `0x214`) with compile-time layout
assertions. The large dispatcher now shares one `0x208` C++ scratch union across
five actor-creation cases, a typed 100-byte distortion-name overlay at the
creation-values offset `0x20`, and laser setup; placement new begins the `0x50`
creation-parameter and laser-record lifetimes. The selected
incremental relink (primary TU only; existing support graph reused) produces a
17,216-byte primary PDB contribution, 524 bytes short of native. Its stack
reservation is `0x2d0` versus native `0x308`; no padding is added. The 356-byte
opcode map retains the native 143-class destination-equivalence partition, and
602/603/611 branch intervals are 397/452/371 versus 416/471/390 native. The
312/313 steering arm has two separate opcode comparisons and independently
selects the motion and pair-tween records in native order; its selected interval
is 620 bytes versus 653 native. The 300/302 interval is 181 bytes, the same length as native (not byte exact).
The 301/303 interval is 339 bytes versus 347 native after restoring the
native compare/branch/two-store motion selection, separate tween selection and
integer-duration early exit. The
305/307/329/331 pair-tween interval is 589 bytes versus 595 native after the
same early-exit rewrite. Opcodes 309/311 select motion, speed-tween and radius-tween records through
three independent C++ pointer decisions. The linked branch emits three
selector comparisons in native object order and is 515 bytes versus 528 native. The 325/326 interval is 353 bytes versus 397 native
after replacing aggregate vector temporaries with direct field stores.
Opcode 273 now
shares its common publication path: its interval is 426 bytes versus 515 native,
with one ordered pair of argument reads and one `PublishAtActor` call driven by
the relative-position flag. The 514/515 rank-speed paths now write selected
speed values directly to the record and share the minimum-speed tail. Opcode
429/430/433 now select the rank argument index before resolving their
float/integer destination, preserving the native threshold bands and the
destination-before-read order. Current candidate branch intervals for
429/430/431/432/433 are 48/86/90/41/84 bytes versus
74/127/90/46/100 native.
The latest selected owner is 17,216 bytes (524 short) with all 356 opcode
entries retaining the exact 143-class destination partition. Opcode 516 remains
153 bytes versus 175 native after deferring request-view materialization until
after its four float reads. Focused VC9 i386 real-CRT tests pass for actor pair
angle/length, actor pair tween, actor arguments and instruction hosts; public
tracking, match-graph, build-graph and toolchain-declaration checks pass. Strict
complete-owner comparison still rejects the 524-byte-short contribution; this
is not exactness. The December 8 emission-position refinement now models the
sixteen contiguous vectors as one typed array: entries 0..7 are offsets and
entries 8..15 are origins. `SetEmissionPosition` selects one record pointer and
reads its offset/origin pair at indices 0 and 8, preserving the physical
`0xc0` layout while letting VC9 reuse the index calculation. Opcode 603 also
uses the member argument reader for its second integer, reducing its linked
arm without changing the argument source. The latest selected branches are
602/603/611 at 397/452/371 bytes and opcode 501 at 190 bytes. Focused
SessionLaserFactory, session actor emission-leaf, laser data construction,
LaserLine boundary, actor instruction host/presentation, actor argument,
pair-tween and pair-angle VC9 i386 real-CRT suites pass; public tracking,
match-graph, build-graph and toolchain checks pass. No full-game cold replay
was run. Next continue reducing the 273 and 312/313/325/326 codegen deltas and
attack the remaining nonexact script-value leaves. Separately,
`SecondaryActorReferenceAngle` at `0x004377A0` was freshly rebuilt and replayed
exact (106 bytes, 3 linked fields, zero byte differences); its stale frontier
flag and missing exact-ledger row are repaired. No full-game cold replay was run.

December 6 checkpoint: commit `52a13c9` consolidates instruction opcode501,
laser emission and recursive updater emission onto one no-inline natural C++
producer in `src/SessionActorEmissionDispatch.hpp`. The real-CRT targeted
`test-animation-vm-execution.py` passes. The complete emitter candidate is
136/native136 bytes and all four target calls/globals are symbol-bound, but its
reference-angle and positioned-sound relative-call fields are at +0F/+7E rather
than native +10/+7B because the compiler shrink-wraps EDI save/restore around
the row loop. It remains a frontier, not an exact match. The main dispatcher
was built in a selected linked-PE context; rebuild `execute-secondary-actor-instruction`
after the latest emission source stabilization before relying on its receipt.
The caller-context build produced a 16,788-byte PDB contribution and
restored the native ECX receiver through the real virtual adapter. The pair
control refinement produced 16,708 bytes with the native four/four/seven
control1/control2/timer call counts. The relative creation projection correction
produced 16,604 bytes: 256/280 test the projection flag before resolving
coordinates; 260/267 never project. Native float-resolver/camera/project call
counts13/1/1 now agree. The shared 602/603/611 settings-record lifetime then
reduces the frame from 4C0h to 2E0h (native308h); the candidate contribution is
16,516/native17,740 bytes (1,224 short). All 356 opcode-map entries still have
the native 143-way destination partition. The subsequent rank/difficulty
assignment refinement produces16,504/native17,740 bytes with a 2E8h frame
(native308h), both difficulty tables, nine integer-destination and one direct
float-destination call sites. The latest rank-selected emission, animation,
steering and host flag paths produce16,828/native17,740 bytes (912 short),
with a 2E8h frame, 143-way main partition and both difficulty tables.
The shared emission count/speed tails then produce16,728/native17,740
bytes, frame2E0h/native308h; actor float reads42/native42, integer reads119/117.
The subsequent opcode522 selector refinement produces16,644/native17,740
bytes with the same frame and partition; actor integer/float read
counts now both agree with native117/42. The native call ABI and full
body comparison remain open.
The emission position/opaque settings refinement produces16,788/native17,740
bytes, frame2D8h/native308h, preserves the partition and 117/42 actor reads,
and restores the six position additions per affected opcode and integer
word copies into the infinite laser settings record.
The native switch organization refinement produces16,804/native17,740
bytes, frame2D0h/native308h. All143 case destination classes now occur
in native relative order (2,295 order inversions reduced to zero), and
the three native laser factory call sites are restored.
The explicit animation position input and separate273 post-publication
position copies produce16,836/native17,740 bytes; all143 ordered
destinations, frame2D0h and actor reads117/42 remain. The native
position-register lifetime and distinct263 publication tail remain open.
The explicit327 tween reset writes and 603 infinite-record address
lifetime produce16,916/native17,740 bytes (824 short), retain the
2D0h frame and all143 ordered destinations and117/42 actor reads.
The pair snapshot/aggregate copy refinement of309/311 and321/323
produces16,972/native17,740 bytes, frame2E8h/native308h, and
retains the ordered partition,117/42 reads and4/4/7 reset sites.
The real script-binding provider is now ordinary COFF in the selected
dispatcher context, restoring the native member ABI and both263
publication paths. The candidate owns17,036/native17,740 bytes
(704 short), opcode263 owns493/native493, and binding/front
publication call counts4/3 agree with native.
The encoded-name pointer loop and difficulty selection locals yield
17,064/native17,740 bytes (676 short), frame2E8h, all143 ordered
destinations and117/42 reads; the encoded-name arm is224/native231.
The Cartesian/steering tween snapshot refinement of301/303 and312/313
produces17,144/native17,740 bytes (596 short), with the same2E8h
frame,143 ordered classes and117/42 reads.
The 521/522 difficulty-selector refinement now produces17,256/native17,740
bytes (484 short), frame300h/native308h. The source reloads difficulty after
the first store and retains separate0/1/2/default branches for both argument
selectors, including the signed default path. The final2/default selector uses
an explicit initial3/7 assignment followed by a `difficulty != 2` overwrite,
producing the native compare-and-branch shape. Direct `Request(this, index)`
assignments avoid a retained request-reference local. Candidate destinations
403F67/403FF5 correspond to native4180EE/41818D. All830 candidate linkage
fields normalize, while strict whole-owner replay rejects the 484-byte short
PDB contribution. Focused actor-argument and actor-instruction-host real-CRT
tests pass; no exactness is claimed.
The direct VM event leaf40D6E0 is independently exact (25 bytes,
no linked fields, optional callback then signed event field store). The offset VM event
leaf421A10 is also independently exact (33 bytes, selector+7, signed
16-bit callback argument and final event store).
The adjacent tracking exclusion predicate at407B60 is now independently
exact (26 bytes, no linked fields, cold zero-difference replay). The XY pair length
leaf408880 is also independently exact (47 bytes, CRT __CIsqrt,
float-rounded squared sum and result; reviewed direct caller407C8E). The origin-to-target
position angle at408820 is independently exact (52 bytes, native CRT
__CIatan2 field, reviewed actor world-position caller407CF0). The nearest eligible
actor query at41A9F0 is independently exact (123 bytes, master global
field, strict float-rounded squared distance, reviewed caller407CAE).
The full dispatcher is not exact. The adjacent animation factory 41C6A0
now has a complete181/native181-byte diagnostic owner with its publisher
temporary/result copy restored before unlock; private ABI and full comparison
remain open. See
[the dispatcher review](ACTOR_DISPATCHER.md) for the evidence and next stack /
local-lifetime frontier.

Three adjacent leaves are now independently exact: the 11-byte adapter at
`0x004154C0` and `SetActorInstructionSetting` at `0x0041C550` (19 bytes). The
setting leaf's full cold PE/MAP/PDB replay has zero differences and no linked fields.
The new `SecondaryActorPairAngle` at 41C510 has a complete 31-byte cold
zero-difference owner with the native `__CIatan2` binding.
The commits are local checkpoints; no push is authorized. Continue with selected owner builds, focused tests and multiple
`gpt-web:` commits after substantive progress. Do not run a full cold replay,
use assembly/padding, or treat the diagnostic anchor image as a runnable game.
Read [AGENTS.md](../AGENTS.md), this file, then the selected topic/source/ledger
rows.

## Previous StartRuntimeSession checkpoint (2026-12-03)

The prior active reconstruction target was `StartRuntimeSession` (00421CD0,
1452 native bytes / 378 instructions). Its maintained source and 49-case
semantic fixture are present; the selected36-TU cold candidate was1436 bytes
and remained nonexact (strict PDB extent was16 bytes short). Animation
notification, the resource2 direct-memory bit test, score/rank read-and-clear
order, and the 200/400 start-power branch order followed the native instruction
sequence. Remaining convergence included primary/secondary scratch-register
allocation, factory/failure-tail layout, the adjustment ECX/EAX sequence, and
pause/sound wait scheduling. The shared sound producer ABI checkpoint was
`59a585a`; the rank-selected instruction split was committed as `582ab11`.

## Authority and current state

[Generated progress](PROGRESS.md) supplies current totals. Boundary review,
origin attribution, source presence, exact codegen, native product closure,
runtime semantics and portability are separate gates. Tracked candidates have
boundary/origin reviews, but inventory gaps and indeterminate authorship remain.
`config/build.toml` is a skeleton: the reconstructed game is not runnable.
Never execute an address-anchor comparison image as a game.

| Fact | Authority |
| --- | --- |
| Native extents, source owners/status | `config/functions.csv` |
| Boundary / origin review | `config/function-boundaries.csv`, `config/function-origins.csv` |
| Source mappings | `config/implemented.csv`, `config/reccmp-functions.csv` |
| Previously accepted complete exact units | `config/matches.csv` |
| Source/probe/profile/binding recipes | `config/match-units.toml` |
| Native product status | `config/build.toml` |

Only a fresh target-bound complete zero-difference comparison can add exact
credit. Deleted caches neither supply new proof nor invalidate historical
accepted-source ledger entries. Detailed results and rejected controls remain
in [the knowledge base](KNOWLEDGE_BASE.md), [topic index](README.md) and
[earlier subsystem checkpoints](RE_CHECKPOINTS.md).

## Latest source checkpoint

[StartRuntimeSession421CD0](RUNTIME_SESSION_START_REVIEW.md) has complete source
in `src/RuntimeSessionStart.cpp`, not an unsourced body. The common-result branch
joins creation's final4534 factory and reuse's stage-storage factory at one null
check. A source-level stage/difficulty split now reproduces native's branch
publication (`mov ecx,4`, store the global, or load the global into ECX) before
score-row selection. The score/rank loads now occur after the resource-flag
test and before the continue-count clear, matching native ordering; the
200/400 power branch also has native fall-through order. A fresh selected36-TU
cold build remains1436/native1452 bytes; its latest bounded disassembly
diagnostic reports1224 raw differing bytes including linked fields. Strict
PDB-extent comparison remains nonexact and no exact credit is claimed. Snapshot
copy precedes the resource2 byte read and asset-row load; the remaining
register/instruction-form differences are recorded in the topic review. The
low-byte adjustment read emits native
`mov al`, but its mask result still uses EAX rather than ECX. The B4 table value
is now computed before queue clearing and stored afterward, matching native's
floating/clear/store sequence. The source fixture covers reuse-stage factory
failure after reuse and host-state loading; all49 focused protocol cases pass.
Notification registers, score-row scratch-register allocation, adjustment
register, factory/failure-tail layout, pause-load and sound-wait alignment
remain open.

[Secondary session release422770](RUNTIME_SESSION_RELEASE.md) is a new complete
cold exact 38-byte normal-COFF owner with all4 relocations and every byte
replaying with zero differences. It clears `g_RuntimeSceneLoading`, then
stdcall-destroys and deletes the captured secondary dialogue session; seven
replay end-menu sites call it. Its origin and nominal identity stay
indeterminate and the nonexact422290 callee earns no credit from the binding.

[Reference emitter refresh4385B0](REFERENCE_EMITTER_REFRESH.md) has complete
source and33 passing six-TU CRT protocols. This recurring service is distinct
from allocation initializer435AE0. The latest selected14-TU actual-provider
candidate is1976/1968 bytes and66/65 fields; it restores all six general-creation
call sites using six distinct AnimationVmId result slots. Strict comparison
still rejects the 8-byte oversize and one extra linked field; the bounded raw
prefix has1803 differing bytes. Native EAX/ECX layer/position ABI versus the
candidate's stack-based stdcall lowering remains unresolved. The actual
normal-COFF suspension caller preserves the stack/RET4 interface; normal
AngleMath preserves fresh cache reads. Do not repeat unchanged contexts.
Preserve full-power auxiliary creation before level equality, captured row/level,
fresh callback-dependent selection/data/file reads and final publication order.

## Latest verified checkpoint

The [runtime-session worker entry and launcher](RUNTIME_SESSION_WORKER.md) now
replay complete cold exact: entry422280/5/all1 normal-COFF relocation and
launcher430500/134/all18 primary PE/MAP/PDB fields. The omitted entry has its own
boundary/origin review. All14 four-TU CRT protocols pass using actual Stop,
real section6 and old-handle wait/close; thread creation is an observation
boundary. Publish entry/active/stop after Stop and the handle after CRT return.
Retain thread IDs on failure, fresh lock flags and exception prefixes. The entry
has no observed arguments; original nominal thread callback type remains open.

[SessionOwner44F4 callback/update paths](SECONDARY_EFFECTS.md) now have
ordinary C++ bodies for update `428270`, draw traversal `4283A0`, update callback
`4283D0` and draw callback `428430`. The focused real-CRT owner fixture passes
36 cases. The native boundaries and callback data references have separate
read-only reviews; the draw traversal's complete native extent is 45 bytes
(including six bytes of internal LEA alignment), not 40. Current normal-COFF
candidates are278/296,45/45,90/92 and26/25 bytes respectively, but byte
comparison remains nonexact; native EDI/EAX private owner-register passing is
still open. All three callback origins remain indeterminate.

[4534 three-chain creation](SESSION_OWNER_4534_CREATION.md) is complete cold exact
in one eight-TU actual-provider producer:

| Owner | Native bytes | Exhaustive linked fields | Result |
| --- | ---: | ---: | --- |
| InitializeSessionOwner4534 /449FA0 | 314 | 10 | 0 differences |
| CreateSessionOwner4534 /44A230 | 90 | 6 | 0 differences |

The6Ch allocation's timer member flags clear precedes the whole-owner clear,
stateFlags mask2 and singleton publication. Register update/draw/auxiliary at
19/60/22 and publish each pointer afterward; only then SetFrame(-1), retaining
preinitialized scale pointers. The initializer completes with0, yet ordinary
source/context naturally retains the factory's entire nonzero cleanup branch.
All26 seven-TU CRT protocols pass, including initialized/uninitialized timer
scales, allocation prefixes and actual animation cleanup.
Do not introduce synthetic failures or ABI inputs. Callback44A860 remains an
inventory gap. Draw44A870 and auxiliary44A880 now have ordinary C++ wrappers and
helper bodies;35 focused owner cases pass. Normal-COFF helper candidates are
223/593 and linked-PE PDB contributions217/592 versus native210/649; wrappers
are7/native10 bytes. Native EBX context transfer remains nonexact, so none of
the drawing helpers or wrappers receives exact credit.

The preceding [44F4 list-owner family](SESSION_OWNER_44F4_CREATION.md) is also
complete cold exact: initializer427FD0/250/all11 and factory4281C0/106/all7 in
one36-TU actual-provider producer, with32 eight-TU CRT cases. Its real LaserDataInf
member construction precedes clearing the whole490h allocation, including the
new sentinel vtable/timers. Serial becomes10000h without stateFlags mask2.
Preserve singleton/chain publication and tail464 publication after both chains.
Callback4283D0/92, draw428430/25 and helper4283A0/45 remain inventory gaps.

Earlier [43D4 creation](SESSION_OWNER_43D4_CREATION.md) and
[draw/loading services](SESSION_START_DEPENDENCIES.md) remain exact and need no
unchanged replay. ReuseReplaySessionStage43C730/396 retains complete source and
31 passing CRT cases, but its32-TU candidate380/all32 versus native396/all35
retains326 differing/missing bytes. Preserve queue reset scope and extendIndex
restoration before Push calls.

## Next reconstruction package

Resume the reviewed outer-startup dependency chain, one complete family at a
time. Read [the full1452-byte startup review](RUNTIME_SESSION_START_REVIEW.md).
The outer owner421CD0 already has complete maintained source.

1. Continue converging the complete outer421CD0/1452 owner with its
   now-sourced refresh and factory dependencies. The common-result join and the
   stage7 difficulty branch now match native control-flow topology; all49 focused
   source protocols pass. The fresh selected36-TU cold candidate is1436 bytes versus1452
   native, with1074 bounded raw differing bytes including linked fields; strict
   PDB-extent comparison still rejects it. Snapshot copy precedes the resource2
   byte read and asset-row load, while candidate register allocation differs from
   native. The B4 table value is now held in a local and published after the six
   queue clears, matching native's `fild`/`fdiv`/clear/store/fxch sequence. The
   register-only `double` division temporary still reproduces native's aligned
   eight-byte frame and all four callee-saved registers; two direct
   `CharacterRecord()` evaluations retain the memory compare/increment counter.
   Next discriminate notification registers, score-row base/field addressing,
   adjustment result register, lives/power branch layout, pause-load and sound-wait
   alignment; do not repeat
   the shared-result or earlier source-order trials.
2. Continue the callback/helper package alongside the current startup owner.
   Distinguish actual inventory gaps from the newly sourced 4534 drawing paths:

   | Owner | Current boundary/source state |
   | --- | --- |
   |44F4 update4283D0/92, draw428430/25, helper4283A0/45 | Natural C++ callbacks/traversal in `SessionOwner44f4Callbacks.cpp`; 36 focused owner cases pass; normal-COFF wrappers90/26 vs native92/25 and draw helper45/native45, no exact credit |
   |44F4 update body428270/296 | Natural C++ in `SessionOwner44f4Callbacks.cpp`; 36 focused owner cases pass; normal-COFF candidate278/native296, no exact credit |
   |4534 update44A860/7 | Inventory gap; review independently |
   |4534 draw44A870/10 + body44A4F0/210 | Natural C++ in `SecondaryEndingControllerDrawing.cpp`; 35 focused cases pass; normal-COFF helper223, linked-PE PDB217, wrappers7 vs native10, no exact credit |
   |4534 auxiliary44A880/10 + body44A5D0/649 | Natural C++ in `SecondaryEndingControllerDrawing.cpp`; 35 focused cases pass; normal-COFF helper593, linked-PE PDB592, wrappers7 vs native10, no exact credit |

   The native callback wrappers preserve the owner in EBX across helper calls;
   the ordinary C++ wrappers instead use stack-passed stdcall helper parameters
   and do not reproduce that private register transfer. Linked PE/PDB helper
   extents (217/592) do not match native extents (210/649), and wrapper extents
   are7/native10. Do not infer exactness from source-semantic tests or matching
   callback roles.

Worker entry422280/5 and its430500/134 launcher are now reviewed and exact.
Already exact worker/factory/draw/loading owners need no unchanged replay.
R04 C actor construction/state/lifetime remains an open roadmap backlog, not a
second active goal. [The roadmap](RE_ROADMAP.md) describes broader dependency
order without closing earlier native/product/runtime gates.

## Retained codegen frontiers

These are complete source checkpoints, not accepted exact units. Do not repeat
unchanged contexts or old syntax/profile trials without new evidence.

| Owner / topic | Selected complete comparison |
| --- | --- |
| StartRuntimeSession421CD0 / [outer review](RUNTIME_SESSION_START_REVIEW.md) | cold36-TU1436/native1452,1074 bounded raw differing bytes including linked fields; strict extent rejection |
| RefreshSecondaryReferenceEmitters4385B0 / [refresh](REFERENCE_EMITTER_REFRESH.md) |14-TU1976/native1968,66/native65 fields; six calls restored; 8-byte oversize and EAX/ECX ABI gap |
| StartReplaySession43AE80 / [startup](REPLAY_STARTUP.md) |60-TU1414/native1487,83/native85 fields,1402 differences; stage reads/private allocation input |
| ReuseReplaySessionStage43C730 / [dependencies](SESSION_START_DEPENDENCIES.md) |32-TU380/native396,32/native35 fields,326 differences |
| Queue422E80, rotation421A60 / [startup dependencies](REPLAY_STARTUP_DEPENDENCIES.md) |147/native153/full134;229/native219/full202 |
| First handler4329A0 / [actual files](REPLAY_MENU_FILES.md) |53-TU3384/native3428,164/native171 fields,2969 differences |
| Middle433BB0 / [modes12..19](REPLAY_PAUSE_MIDDLE.md) |3248/native3284,165 fields,2649 differences |
| Final434900 / [modes20..26](REPLAY_PAUSE_FINAL.md) |3192/native3240,162 fields,2900 differences |
| Score/name433A30 / [score](REPLAY_MENU_SCORE.md) |380/native380,17 fields,2 register bytes |
| Slot reader43C350 / [reader](REPLAY_MENU_SLOT_READ.md) |441/native441,18 fields,6 register bytes |
| Save writer43BC10 / [save](REPLAY_MENU_SLOT_SAVE.md) |1855/native1856,93 fields,1390 differences |

The canonical72-TU [actual-band dispatcher](REPLAY_MENU_ALL_BANDS.md) retains
exact432040/171/all17 and432700/10/all1; all three handler bands have source.
CreateReplaySession43B600/199/all11 is exact in its actual startup graph.
Native queue422E80 uses ESI receiver/EDI value with plain RET; initializer423250
uses ESI receiver with plain RET. Source member syntax does not establish native
LTCG register inputs. Never invent ABI inputs, inert locals or padding to match.
Other earlier frontiers remain in their topic documents and ledgers.

## Resume and selected verification

Use `scripts/repo-python` (locked Capstone5.0.6) and VC9 RTM15.00.21022.08.
Compiler/Ghidra work is serialized at nice10 on one allowed CPU with bounded
Java heap. Preserve TH12's own compiler/runtime Wine prefixes. The operator now
allows REA skills and MCP tools. Do not delegate to agents unless requested.

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
```

For a changed owner, inspect its recipe and topic, cold-build its selected unit,
then compare the complete affected extent. Current selected recovery commands:

```bash
scripts/repo-python scripts/build-match-unit.py --unit start-runtime-session
# Expected strict PDB-extent rejection at this checkpoint, not exact credit.
scripts/repo-python scripts/compare-linked-function.py --unit start-runtime-session
scripts/repo-python scripts/test-runtime-session-start.py
```

These are selected recovery commands, not a request to rebuild unchanged owners.
Worker/refresh/factory recovery commands remain in their topic documents.
Never replay the historical cohort merely because a header is shared, edit inputs
while a producer runs, or refresh receipts without a producer run. Use toolchain
--execute after setup/Wine/compiler changes. Ordinary notes need diff review and
lightweight CI; Oracle infrastructure changes additionally require full CI.

## Transfer storage and private helpers

Generated build/test families, receipts, temporary native reviews/experiments,
Python bytecode and disposable analyzer logs are removed after terminal checks.
The 2026-12-03 transfer removed the whole `build/` tree and loose experiment
files after the selected outer producer finished; no producer remains running.
Missing caches are intentional; cold-build only the next selected affected unit.
Preserve private target/game/manuals, immutable tools, both Wine prefixes,
`ghidra-project/`, operational `.analysis/factory-runtime/` configuration and
`.analysis/helpers/`. [Artifact policy](RE_ARTIFACTS.md) defines recovery boundaries.
Never use `git clean -fdx` or reinitialize the existing analyzer project.
Use `ghidra.py check`; initialize only a missing project. Import/export is bootstrap.

Ignored `.analysis/helpers/` contains small diagnostic/ledger conveniences such as
`tdis.py`, `xref.py`, `lnkdis.py UNIT`, `frontier.py UNIT` and COFF views.
They are not acceptance authority. Linkage helpers infer native targets at
candidate offsets and are unsafe when layouts differ; inspect native instructions
before saving fields. `accept.py` must follow a complete cold zero comparison and
boundary/origin review. Private experiment files are unnecessary for recovery.

[LaserLine boundary/factory path](LASER_CONSTRUCTION.md) now includes a natural
`LaserLineInf::Slot40` implementation and a passing focused real-CRT edge-wrap
fixture. The current line-boundary candidate is568/native677 bytes. The factory
source now uses a natural settings-view member function, but pinned LTCG still
does not recover the native private EDI receiver: the standalone candidate is
217/native208 bytes with two stack arguments and `RET 8`; the family-0 edge-only
candidate is150 bytes and pushes its receiver on the stack. Neither is exact.

`CreateSessionLaser` has a focused real-CRT protocol fixture covering all three
families, invalid-family serial consumption, serial-floor clamp, ID publication,
list append and the 256th/257th capacity boundary. Four affected focused suites
pass: 44F4 (36), 4534 (35), factory protocol and line-boundary wrapping. Keep the
private EDI calling convention as an explicit nonexact frontier; do not use
assembly or padding to imitate it.
