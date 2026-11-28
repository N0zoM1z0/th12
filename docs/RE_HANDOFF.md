# TH12 reconstruction handoff — 2026-11-28

Read [AGENTS.md](../AGENTS.md), this handoff, then the selected topic and ledger
rows. The current dependency package continues below. Master actor-ID lookup is now
supplied and exact. The seven host/object helpers and the subsequent presentation/
angle and UI/cleanup packages also have source. The session actor-record cleanup
chain is supplied as well. No compiler or analyzer job is left running at the
checkpoint.

## Authoritative state

[Generated progress](PROGRESS.md) is the count authority. All currently tracked
candidate boundaries and origins have been reviewed. Indeterminate origins,
executable gaps and the provisional inventory denominator remain open; completed
review does not establish original authorship or whole-game completion.

| Purpose | Authority |
| --- | --- |
| Candidate extents and source owners | `config/functions.csv` |
| Reviewed boundaries / origins | `config/function-boundaries.csv`, `config/function-origins.csv` |
| Source mappings | `config/implemented.csv`, `config/reccmp-functions.csv` |
| Accepted complete exact units | `config/matches.csv` |
| Actual source/profile/binding contexts | `config/match-units.toml` |
| Whole-product status | `config/build.toml`: explicitly a skeleton |

Maintained complete source, exact codegen, a source dependency gate, native
product closure and original/reconstructed runtime equivalence are separate.
The reconstructed game is not runnable yet. Diagnostic address-anchor images
are never executed as games. Real-CRT source examples do not close game runtime.

## Operating constraints

- Commit locally with `gpt-6.1-sol:` and keep documentation in English. The
  operator requested frequent coherent checkpoints. Do not push unless asked.
  Earlier authorization covered initial publication and a path-cleanup force
  push; it does not authorize later reconstruction pushes.
- No REA calls or sub-agents. Use repository-local tools and read-only
  `scripts/ghidra.py` analysis. Names, inferred signatures and extents from the
  analyzer are hypotheses until checked against native instructions.
- Target: ignored read-only `resources/th12.exe`, original Japanese 1.00b,
  SHA-256 `d8d644d2e64957a3031b1a1399d0502e1ddaa5252d2c4e492770ad6717827628`.
  Verify it before target-dependent work; translated/other versions differ.
- Use `scripts/repo-python` (locked Capstone 5.0.6) and pinned VC9 RTM
  15.00.21022.08. TH10's compiler/profile is not the TH12 authority.
- Compiler/Ghidra work stays serialized, nice 10, one CPU and bounded Java heap.
  Preserve TH12's own project, Java configuration and separate compiler/runtime
  Wine prefixes. See [shared tools](SHARED_TOOLS.md).
- Exact acceptance needs a complete cold target-bound comparison, every linked
  field/relocation, fixed local destinations, real callee ABI and reviewed
  boundary/origin. No masked, prefix, size-only or copied-byte acceptance.

## Current reconstruction package

The [roadmap](RE_ROADMAP.md) is at **R04 C**, with concrete R06 prerequisites.
R04 A installed resources/references and R04 B generic interpreter/frame/thread/
scheduler source gates pass. Reuse them rather than replacing their bodies.
The actor instruction dispatcher now has a complete first source candidate;
its exact codegen and concrete callback/runtime gate remain open.
Its joint context distinguishes vector4CE8D0 from pair4CE8DC; the two selected
19-byte pair resets remain cold exact after correcting the pair declaration.

| Owner / topic | Current retained complete result |
| --- | --- |
| [State updater 413840](ACTOR_STATE_UPDATE.md) | Source through all 34 direct game providers; 4727/native 4773, all 132 candidate fields assigned versus 141 native; nonexact |
| [Actor creator 412990](ACTOR_CONSTRUCTION.md) | Complete source and owned switch/map; 610/native 582, all 14 fields assigned; state executes before master-list publication |
| [Ending controller 44AF00](SECONDARY_EFFECTS.md) | Complete source; 1752/native 1700, all 85 fields assigned; actual 44A890/8 callback is exact |
| [Actor globals / geometry](ACTOR_GLOBALS.md) | All four global overrides and three geometry leaves supplied; pointer overrides, distance and velocity angle exact; integer 1216/native 1232, float 1564/native 1364, reference angle 101/native 106 remain frontiers |
| [Instruction adapter 4154C0](ACTOR_GLOBALS.md) | Complete 11-byte normal-COFF exact; forwards to real4154D0, now a complete14,120/native17,740 frontier |
| [Argument bridges](ACTOR_INSTRUCTIONS.md) | All six supplied; 49/57-byte supplied-value resolvers exact; 16/61/14/14-byte indexed services retain 3/2/2/2-byte differences |
| [Instruction setup leaves](ACTOR_INSTRUCTIONS.md) | Both pair controls, pair timer, polar pair and normalized tilt exact; settings assignment 21/native 19 remains a frontier |
| [Actor animation factory 41C6A0](ACTOR_INSTRUCTIONS.md) | Complete 174/native 181, all 11 fields assigned; private-register/hidden-result scheduling frontier |

The actual damage/shot/area providers and all seven original retained-effect
rows also have source. Do not resume older queues which call those missing.
Their own frontiers and bounded test results remain in
[cross-system contracts](ACTOR_CROSS_SYSTEM.md), [damage](SECONDARY_DAMAGE.md)
and [effects](SECONDARY_EFFECTS.md). The complete recursive cycle remains
unexecuted: 414AF0 ->44A890 ->44AF00 ->412990 ->413840 ->ending/script dispatch.
Base defaults, null hooks, aborting owned replacements or manual publication
cannot close this gate.

## Next reconstruction package

Start with [instruction contracts](ACTOR_INSTRUCTIONS.md) and the
[current direct-callee register](ACTOR_INSTRUCTION_CALLEES.md). Its source paths
were rejoined to the live function ledger before deleting the stale private
snapshot. The complete actor-ID lookup owners are now maintained in `SecondaryActorLookup.cpp`.

1. Completed: master actor-ID existence 412500/42 and pointer lookup 412530/39.
   Cold normal-COFF full extents and each sole master DIR32 replay exactly.
   Both reject zero and traverse master+68, comparing actor+27B4. Native caller
   review binds actual dispatcher opcodes 455/456 and exterior consumers.
2. Completed source: host/object helpers 4126F0,412720,4127B0,4128E0,412900,
   412960 and 41A680. Five are complete exact; distortion release retains seven
   scheduling-byte differences and threshold setup 26/native32 retains its
   private limit ABI. Receivers are actual host 43E4, distortion 43CC, list 44F4
   and master actor threshold slots. See the instruction topic for full results.
3. Presentation/angle owners 402410,402F20,4061B0,408910,409310 now have complete
   source. All but the perspective selector are exact; that selector has eight
   private-register differences. Continue the remaining actual animation/
   projection and drop/session/projectile dependencies in the same register.
   The animation/UI group 421740/55,422C40/69,43E250/225 now has complete source,
   as does master cleanup 414C60/350. Cache 422C40/69 is complete exact; the three
   other owners retain full comparison frontiers. **421740 is script 0/layer 23**:
   actual factory 4615A0 takes layer EAX, position ECX and script on the stack.
   The previous script 23 label was incorrect. See [UI/cleanup contracts](ACTOR_INSTRUCTION_UI.md).
   Completed source: boundary predicate 40D560/93 ->single-record transition
   40C8B0/494 ->session-record sweep 40D230/96. Predicate 93 is full normal-COFF
   exact; callers 291/native494 and 95/native96 remain explicit frontiers.
   Completed source: retained constructor 41F900/732 and replacement 41FBE0/180,
   reusing maintained 41CD90 destruction and real lower providers. Complete
   cold 663/native732 and 162/native180 comparisons remain nonexact; all 24/eight
   fields, EH/cookie and missing bytes were reviewed. See
   [retained construction](SESSION_RETAINED_ANIMATION.md).
   Completed source: actual session-object+14 providers 42A800/604,42BD90/741,
   42E3E0/460. Cold full 583/604,689/741,450/460 comparisons remain nonexact:
   29/32/24 uniquely bound fields, full579/721/418 differing/missing positions.
   Both line owners count samples; only 42BD90 clips effects (radius16). The node
   owner processes every third 14h-stride node and returns0; all use actual item/
   ANM providers and paired exact 42E880 where needed. Object+0C is transition
   state (all three write1), not a class selector.
   Keep 42A800's full 604 bytes, including three alignment bytes. Its purported
   float argument is reused integer stack+8 scratch; follow the documented
   native stack lifetimes. 428670/428750 call slot+14;4286F0 uses slot+1C.
   Actual mixed-list source examples now pass all three bodies, a state1 skip,
   both lock branches and real effect publications. Synthetic input vtables do
   not close native family construction or original/reconstructed equivalence.
   Completed exact: actual list callers 428670/121 (normal-COFF, both DIR32)
   and 428750/47 (linked-PE, sole DIR32, natural caller recovers EBX/EDI). Full
   cold zero-difference owners, boundary/origin/caller review and actual-provider
   list/timer examples pass. Reset includes state1 objects, binds/preserves the
   timer scale as appropriate and clears protection before (1,0); filtered pass
   skips state1 and forwards both inputs, ignoring callback results.
   The distinct slot+1C providers and exact4286F0 caller are now supplied below.
   Continue actual factory/session dependencies; preserve next+8 before every
   virtual call.
   Actual slot+1C providers are 42A1F0/1537,42B750/1594,42DF00/1240 (not adjacent
   278-byte owners). First prerequisite supplied/exact: 42E820/93 rectangle
   predicate, all four constant DIR32, separate from byte-identical40D560.
   Actual node-area calls pass radius32; ordered edges/NaNs pass real-CRT examples.
   Completed exact: base427EC0/123 and line constructor428520/62 used for actual
   splitting; full primary PE/MAP/PDB owners, all3/5 fields, actual ESI/EAX input
   contexts and bound normal107-byte ECX VM constructor replay exactly. All21
   actual base virtual bodies also match complete normal-COFF; their compiler
   table order matches the native21 entries. [Native RTTI](LASER_CONSTRUCTION.md)
   proves LaserLineInf/LaserInfiniteInf/LaserCurveInf directly derive LaserDataInf.
   Base actual-CRT poisoned-storage/timer/unlink examples pass; concrete family
   dispatch remains open. Actual line initializer4287C0/758 now has complete
   nominal Slot04 source: cold primary673/native758, all16 fields uniquely bound,
   full729 differing/missing positions including85 absent bytes; nonexact.
   Its caller context independently preserves full exact VM107/Reset315 and
   binding185/selector59 providers, but not the whole initializer/runtime gate.
   The nominal LaserLineInf::Transition now owns the complete line body; its
   physical-view adapter has no native mapping. All three affected cold owners
   were compared completely and actual-provider source examples pass.
   All three nominal area owners now have complete source in LaserArea.cpp/
   LaserCurveArea.cpp:
   cold1606/native1537 (40/42 fields),1632/native1594 (50/49),1160/native1240
   (43/43), with full1489/1445/1116 differing/missing positions; none is exact.
   All branches, endpoint/flags/NaN/return contracts, full child settings and
   publication-before-virtual-initialization order are retained in
   [area contracts](LASER_AREA.md). Actual-provider real-CRT curve examples pass
   both locks, first-hole/record-copy/flags2/unordered paths using physical direct
   inputs; no family constructor/vtable fixture closes native split execution.
   Completed exact4286F0/95 in SessionObjectAreaService.cpp: cold full primary
   PE/MAP/PDB, sole master DIR32 and every byte zero-difference, natural ESI
   center/RET12. Aggregate center copy preserves raw NaN/negative-zero bits;
   three float assignments were a discarded95-byte/15-difference draft.
   All9 actual call sites and boundary/origin/raw-interior review pass; separate
   real-CRT empty/state1/raw-center examples pass without callbacks or vtable
   fixtures. Actual mixed native-family execution remains open. Other line virtual
   bodies and descriptor data must close before live split construction; no fixture vtable or inherited
   default closes a concrete override. Family constructors428560/73 and4285B0/62
   are now cold complete exact, all6/5 fields, with bound exact base123/VM107.
   Infinite writes extension+2C=8 before VM construction; preserve its untouched
   +65C and curve+F9C/+FA0. Actual428450/208 now has complete CreateSessionLaser
   source: cold217/native208, all7 fields uniquely bound, full87 differences
   including9 extra bytes. Candidate keeps settings stack/RET8 versus native
   EDI/RET4 and reloads last; revisit in genuine dispatcher callers. Same-context
   base123/line62/infinite73/curve62/VM107 all replay complete exact.
   Both actual initializers now have complete nominal source in
   LaserFamilyInitialization.cpp: cold482/native543 and736/native815, all13/16
   fields uniquely bound, full514/786 differing/missing positions including
   61/79 missing bytes. Neither is exact. Infinite preserves timers/velocity,
   writes constant2 to+70 and overwrites+80 with input ID. Curve allocates
   nodeCount*56 then*20 via actual malloc, fills full nodes and sets protection30/
   second timer-1. Newly inventoried curve selector42E6D0/19 is complete cold
   normal-COFF exact (zero relocations); signed variant+480 ignores incoming
   sprite/descriptor. Actual interpreter/binder selector examples pass both
   timer states and short extremes. In this initializer context, complete
   base123, family constructors73/62, VM107/Reset315, preserving185 and selectors
   59/19 all independently replay exactly, with every field. See
   [family initializer contracts](LASER_FAMILY_INITIALIZATION.md).
   Completed source: actual record-circle40CAA0/312 and rectangle40CF60/717,
   after supplying the circle's actor dependency414F40/369. Cold complete primary
   comparisons retain317/312 (11 fields,299 differences),676/717 (28 fields,670
   differences) and369/369 (11 fields,25 differences); none is exact. The actor
   frame/save frontier remains despite equal extent. Real counter/item ABI and
   renderer-dependent lookup are retained. Actual-provider real-CRT examples
   pass gates/filter/NaNs/live callback position/colors/publication/both locks;
   canonical color table ownership and native family construction remain open.
   See [record-area contracts](SESSION_ACTOR_RECORD_AREA.md).
   Continue remaining dispatcher direct-callee register consumers in roadmap
   order. Actual item/drop wrapper412100/52 is now cold complete exact: all4
   fields, natural ESI/EAX inputs and real lower ABI retained. Filtered actor
   cleanup414DC0/369 has complete source; cold137/369 with all4 fields versus17
   native, full357 differing/missing positions including232 missing bytes.
   Ob2 inlines the timer instead of the factory and stays a discarded frontier.
   Both reuse actual lower providers; bounded real-CRT examples cover drop
   consumption, filtered marking/effects and timer advancement in both locks.
   See [drop/filtered-cleanup contracts](ACTOR_INSTRUCTION_DROPS.md).
   Completed exact raw score40E730/41: cold primary PE/MAP/PDB in the actual
   End caller context, zero fields/every byte/native ECX-stack-RET4. Normal COFF
   stays43/41; genuine callers recover the native folded stack IMUL. Signed
   divide/wrap/upper-cap real-CRT examples pass. End40E5E0/321 has complete source:
   cold271/321, all18 candidate fields versus19 native, full272 differing/missing
   positions including50 missing bytes. Lookup79/GetOffset27/release66/event102
   independently replay complete exact in that context; End's score inlining,
   saves/counter scheduling and sound ECX-versus-EDX remain frontiers. Actual
   ANM/host/score/record/sound examples pass active/inactive/success/failure/
   replay/callback order and captured gate/live success cases in both locks.
   Actual start40E060/1400 requires the text chain first. Pixel helpers44DC20/
   165 and44D8B0/872 now have complete source: cold149/165 (3 relocations,147
   differing/missing positions) and863/872 (12 fields versus11 native,830
   differences). Neither is exact. Actual-CRT pixel/format/neighbor/row examples
   pass;16-bit fill halves means while32-bit does not, and bottom uses full
   surface height. See [pixel contracts](TEXT_SURFACE_PIXELS.md).
   Completed GDI/texture source44E660/631 and44E8E0/392: cold primary637/631
   and403/392, all24/18 fields versus25/19 native, full611/388 differing positions
   including6/11 extra bytes. Neither is exact. Outlined text/x stack/RET32
   versus native ECX/EDX/RET24, frames/output-slot/field/loop scheduling remain
   frontiers. Actual Win32 GDI, Wine D3D9 COM/D3DX9_40 upload and real-CRT examples
   pass seven paths under Xvfb, including empty/pair text, fonts, min height,
   width clamp, real pixels, saved font/metadata and teardown. Synthetic font/
   format data does not close canonical ownership or original runtime. See
   [GDI rendering contracts](TEXT_SURFACE_RENDERING.md).
   Completed sprite adapter4606B0/172: cold primary170/native172, all6 fields,
   full152 differing/missing positions including2 missing bytes. Native frame/
   incoming registers and lower outlined ABI remain frontiers. Actual GDI/D3D/
   CRT adapter examples pass early heights1/8, default0/negative, height9,
   fractional/negative RECT conversion and both paths. See [sprite text](SPRITE_TEXT.md).
   Completed right-aligned formatter460800/225: cold primary227/225, all6
   fields uniquely bound, full112 differing/extra positions including2 extra
   bytes. Natural VM member retains ESI and8Ch buffer/cookie frame; original
   buffer capacity stays unproved. Adapter argument/register scheduling remains
   nonexact. Real CRT/GDI/D3D seven-case formatter examples pass literal-x pixel/
   texture equivalence, mixed varargs, solid/empty/skip, final flags1 and size
   capture before a valid %n write; successful upload HRESULTs are required.
   See [sprite/formatter contracts](SPRITE_TEXT.md).
   Completed Start40E060/1400: cold primary1264/1400 including all seven
   table entries, all60 fields versus68 native, full1340 differing/missing
   positions including136 absent bytes. EAX index/stack name/RET8 and1Ch frame
   versus native ECX/EAX/RET4 and8-byte frame remain frontiers. General factory/
   text/sound inputs are retained; fixed-position drafts that specialize callees
   are discarded. No exact addition. Actual-provider22-case CRT/ANM/GDI/D3D
   examples pass both locks, all stage pairs/thresholds, replay0/1/2, real125/126
   children, names as formats, timer/score/record/sound ordering and captured
   gate/live actor-stage changes across upload. See the session topic below.
   The earlier centered label was wrong;4608F0 is the separate centered service.
   Formatter argument3 is font choice, not Y.
   Reuse existing TextSurface/resources and actual Win32/D3DX/COM providers;
   no null sprite or fake text service closes native construction/runtime. See
   [session/distortion contracts](SESSION_DISTORTION.md), then reference-angle
   factory40A250/update40AA60/consumer40B5E0 cycle. Its first three prerequisites
   are now cold complete normal-COFF exact: request409400/33 (sole memset REL32),
   newly inventoried actual record selector40D430/59 (both descriptor DIR32+4)
   and paired polar40D640/30 (zero relocations). Full boundary/origin/caller/raw
   scans and actual-CRT poisoned-storage/selector/polar leaf examples pass.
   Selector uses record9F4/9F6 through VM+4B0; five actual installations are
   reviewed. The complete recursive cycle now has source in SessionActorEmission.cpp:
   factory2060/native2064 (59 decoded fields,55 symbol-bound and4 unresolved
   private pi addresses left unchanged;1720 differences), updater3320/2932
   (all74 fields,3094 differences) and consumer132/136 (all4 fields,72 differences).
   Complete PDB owners and every table/byte-map byte are compared; no exact added.
   Header request/record/control/descriptor projections retain real offsets and
   raw integer/concurrency/packed-byte behavior. Actual CRT/ANM factory/control/
   recursion groups pass both locks, real child publication, outer cursor
   overwrite, low-word event wrap, masks/NaNs/timers and callbacks. Pool storage
   and resources are inputs; host initialization/registered callbacks stay open.
   VM Reset315/binder185/vector reset52/SetTimer59/Random153 retain full zero-
   difference support replays; request33 remains cold normal exact. See
   [emission contracts and recovery](SESSION_ACTOR_EMISSION.md). Next complete
   the full dispatcher. Keep concrete
   laser virtual/data/native-family execution as the separate R06 gate. Do not execute diagnostic factory/area anchor images.
   See [construction/factory contracts](LASER_CONSTRUCTION.md).
   New initializer prerequisites now exact: preserving binder454EE0/185 (all4
   linked fields) and newly inventoried sprite callback428AC0/59 (both DIR32+4).
   Preserving binding does not Reset; capture one script pointer for start/PC.
   Sprite callback uses signed words+450/+452 and actual17-by-3 mappings in each
   D0h descriptor row; first negative mapping means identity. Canonical table
   extent/data remains open. See [initializer contracts](LASER_LINE_INITIALIZATION.md)
   before revisiting Slot04 codegen and the still-open concrete dispatch path.
   Actual ANM/real-CRT preserving-bind/selector examples pass both timer states,
   retained VM fields, script/sprite effects, identity fallback and full failure
   clears. Synthetic descriptor rows do not supply the native data owner.
   **412100/52 is an item/drop wrapper**, not counter reset 4120A0. Reference-angle consumer 40B5E0/136 and its
   factory 40A250 are concrete later caller-context obligations.
4. Complete first source:4154D0/17740 now covers all163 handled opcodes and
   default through its actual providers. Cold primary14,120/native17,740, complete
   native836 fields versus602 candidate fields (597 uniquely bound; five private
   pi/two-pi fields left raw), full16,964 differing/missing positions including
   3,620 missing bytes. Native ECX/RET,308h frame and143 destinations differ from
   stack/RET4,4B8h and115. Strict ownership rejects; no exact addition. The
   generic decoder's256-index limit is also an explicit frontier; a read-only
   bounded356-map/115-table/complete-code diagnostic accounts for the whole
   candidate without changing the Oracle. See [complete dispatcher](ACTOR_DISPATCHER.md).
   Its remaining dependency gate includes the actual callback tables: six update
   owners41AA70/41B5F0/41B740/41BB40/41BD20/41BF50, damage41ABA0 and contact41B4D0.
   Contact41B4D0/280 is newly inventoried after full80-instruction, table-entry,
   boundary/raw-interior and indeterminate-origin review; its complete source is
   now maintained with the other seven callbacks.
   Completed exact prerequisites:4014F0/207 ASCII queue and4015C0/80 formatter,
   cold primary PE/MAP/PDB full zero-difference replay, zero/four exhaustive
   fields and actual formatter/queue context. Explicit byte-loop207/25 is a
   discarded draft; natural strcpy reproduces the full queue. Real-CRT raw bits,
  320-slot/255-byte boundary, varargs, empty and live count/options/full-capacity
   ordering examples pass. See [ASCII queue](ASCII_TEXT_QUEUE.md).
   Completed source437A80/637 rotated contact: cold primary623/637, all7
   fields uniquely bound, full491 differences including14 missing bytes. Natural
   float overloads recover native trig rounding and EAX/RET12;14h/34h locals and
   floating spill/branch order remain frontiers. Actual transition/ANM/CRT
   examples pass equality, rotations, NaNs, signed/inner-only gates and both
   locks. Unlike the circle, rectangle returns1 only when calling the real
   transition. See [rotated contact](ROTATED_CONTACT.md).
   **Completed first source:all eight actual state callbacks**, split into
   query/score, contact/damage and laser dependency groups. Track41BF50/193 is
   now cold complete exact with all4 fields and same-context exact79 lookup;
   the other seven remain nonexact.
   Native ECX/RET is modeled by compiler-checked four-byte state member pointers;
   actual observed table runs now reference all eight maintained members.
   Full native results, raw Z/stack-lifetime and data obligations are in
   [callback contracts](ACTOR_INSTRUCTION_HOOKS.md). Query/score actual CRT/SDK
   examples pass first-match/final-record/sentinel/NaN/score/format/options paths.
   State construction126 remains cold exact; updater4727/native4773 has all132
   candidate fields bound, full4469 differences including46 missing bytes.
   Combined ring/contact actual damage/graze/ANM examples now pass both locks:
   31 samples/compression/cap/negative damage, signed multiples of3, double
   script144 graze publication and the actual inner transition.
   The native first-match early return and independent real lookup inputs now
   close Track193; repeated actual CRT/SDK examples pass. Updated complete
   ring362/native348 and contact278/native280 retain all12/11 fields and
   full294/267 differences; neither is exact.
   **Next:continue the remaining callback vector/local-lifetime and genuine
   incoming-context frontiers, then concrete laser virtual/data closure for
   live split/create/scatter.** Reuse
   actual providers. No fixture callback/vtable or null lower service closes
   the gate. Revisit private ABI/frontiers in genuine callers and execute the
   real constructor/script/controller cycle afterwards.

Dispatch facts already established: actual opcodes 256..611 map through 356 bytes
at 419890 into 143 destinations at 419654; two five-entry difficulty tables are
4199F4 and 419A08. Full CFG covers 4263 instructions/16758 reachable code bytes.
The contiguous entry-through-RET prefix is **16769**, followed by 3 alignment
bytes and 968 owned data bytes. Code-byte count is not a prefix length: using
16758 truncates the cookie check/epilogue. All 74 direct targets/486 call sites
are retained in the scoped register. Decompiler compact case IDs are not opcodes.

Preserve raw-bit pair controls, pair timer+20, actual session-settings receiver,
normalized tilt+28, negative-layer retention and primary-front publication.
Native 41C6A0 captures the unlock flag then copies local ID to hidden output;
the candidate publishes directly to that output before the flag test. Both
write before unlock, but the scheduling difference remains an exact obligation.
Argument empty-pop seeds differ between indexed reads and supplied references;
float index seeds preserve raw bits. Details and failed hypotheses are in the
linked topics and [knowledge base](KNOWLEDGE_BASE.md).

## Verification and cache recovery

The lookup/helper package passed complete selected native comparisons, full
boundary/origin/caller review and the real-CRT `test-actor-instruction-hosts.py`
driver through actual animation lookup/release providers. Exact additions are
recorded only after full zero-difference replay. Distortion and threshold
frontiers intentionally fail strict comparison. The subsequent presentation/angle
package passed complete selected native comparisons and its actual-provider,
Wine-SDK real-CRT driver; camera selector remains a full 62-byte/eight-difference
frontier. The expanded actual-ANM driver also covers UI storage, guarded host
script 0/layer 23 publication and master cleanup through actual factory/interpreter/
timer providers. Source fixtures from the incorrect draft are not native evidence.
The same driver now also passes the session-record rectangle/transition/sweep
examples through actual providers, including callback ordering and active final
slot exclusion. The retained constructor/replacement driver additionally passes
all four scripts, timer/field defaults, old release, publication/index/settings
order and real cleanup dependencies, in both lock branches. Its expanded mixed
list executes all three real transition bodies and skips state1; separate source
examples check protection, sample counts, clipping and actual item-ring effects.
Both actual list services additionally pass empty/state1/protected lists, reset
of transitioned objects, timer scale/flag preservation and real item/effect counts.
The separate actual-base driver passes poisoned full454h storage/guards, cleared
vtable, canonical timer fields and genuine middle/tail unlink behavior. It links
all actual base methods and never supplies a concrete-family vtable replacement.
Native family construction, original/reconstructed equivalence and full
actor-cycle execution remain open. Earlier animation-factory and
argument fixture findings remain in the topic documents; no whole-game runtime
claim follows from these bounded tests.

```bash
git status --short --branch
git log -5 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/bootstrap-game.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
# Existing analyzer project, without bootstrap inventory export:
scripts/repo-python scripts/ghidra.py check
# Recreate only an actual selected comparison when needed:
scripts/repo-python scripts/build-match-unit.py --unit create-actor-animation-vm-id
scripts/repo-python scripts/compare-linked-function.py --unit create-actor-animation-vm-id
# This retained frontier intentionally rejects the complete owner size.
```

Linked comparison emits structured output and has no `--json` option. Use
explicit `--unit` selectors; shared headers alone do not justify replaying an
entire historical cohort. `ci.py --full` is for Oracle infrastructure changes.

## Storage at transfer

Completed selected `build/` families, comparison/test binaries and receipts are
removed after verification. Earlier private
`.analysis/actor-virtual/` hypotheses and Python caches have been removed. Their
useful findings remain in maintained topics, the direct-callee register, source,
recipes and Git. Cache absence neither removes historical exact acceptance nor
asserts a current producer receipt. Cold-build a selected unit before comparing.

Preserved: private game/manual inputs, canonical target, pinned tool selections,
both TH12 Wine prefixes, analyzer project, operational `.analysis/factory-runtime/`
Java state, and every maintained source/test/probe/script/recipe checkpoint.
No backup archive of disposable outputs was created. See
[artifact retention](RE_ARTIFACTS.md). Never use `git clean -fdx`.
