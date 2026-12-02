# Replay end menu and secondary animation creation

ShowReplayEndMenu432850/259 and CreateReplayMenuAnimation4357C0/176 now have
complete ordinary source. They supply playback's actual end-marker dependency
and its two animation creations. Nominal types, authorship and original TU/link
partition remain unknown; source protocols, native codegen and whole-product
runtime remain separate gates. Diagnostic anchor images never execute.

## Captured menu and observable order

The service captures the existing2E0h owner at4B4510 once, rather than repeatedly
following its global slot. It sets mode4=2, then initializes/resets timers10/24 to
previous=-1, current=0 and fraction=0. An unset timer flag1 also initializes its
scale pointer to4B2ED0 and ORs1; an already initialized timer preserves its scale
pointer and other flags. The actual runtime-session flag60 is then ORed with10.
These operations reuse SessionReplayOwnerView/SceneVmTimer, without changing
their lifetime declarations or replaying historical header cohorts.

First the service reads the animation file at MainRuntime+588 and creates
script4B. It publishes the returned ID at captured owner1EC before calling
PrepareReplayMenuAnimation435750/101. That provider now has [complete separate
source and an exact request-queue dependency](REPLAY_MENU_CAPTURE.md), but remains
a fixed native stdcall ID boundary in this14-TU producer. After that call the
menu reloads owner43E4 and reads its file pointer6D44.
This different file is saved at captured menu2DC and passed to script68 creation;
the second creation does not reuse the MainRuntime file. ID1E8 is published
before actual SignalSecondaryAnimationEvent(id,3).

Actual StopSessionSoundEffects follows, then EnqueueSoundCommand on the existing
4CF4E8 queue with opcode6, value0 and the native string `Pause`. After those
calls, the service snapshots current animation time scale to2D8 and forces the
global to1.0f, then snapshots RuntimeSceneLoading4CF468 to200 and clears it.
Callbacks may replace the owner slot, runtime session, source43E4 or these final
global values; the original captured menu still receives its later fields, while
the second file and final saved values use the appropriate fresh globals.

The provisional background/menu ID names describe these uses, not original
symbols. The menu's surrounding state machine, data, animations and the saved
loading/time-scale restore path remain whole-product obligations.

## Dedicated animation factory

The176-byte helper takes ordinary logical file/script inputs and returns the
existing four-byte AnimationVmId by value. With MainRuntime flag8000 it enters
critical section9 and increments byte depth9. It increments the file's130 count,
uses actual AllocateSceneAnimationVm, ORs VM flags2/480 with1 and assigns zero
offset430/434/438. It calls actual file.BindScript and actual secondary-back
publication461350. It independently retests flag8000 before leaving/decrementing
depth9, so an interpreter callback clearing that flag skips the exit operation.
No layer override, null repair or substitute ID is introduced.

The native helper receives its file in EDI, hidden ID storage plus script on
the stack and returns with RET8. These are compiler-context obligations, not an
explicit register ABI declaration in maintained source. BindScript's native
thiscall boundary and publication's actual hidden-ID protocol also remain fixed.

TH10's AnmLoadedView creation methods corroborate the owned-file VM creation/
binding/publication structure. Its layouts, flag values, member signatures and
VC7.1 profiles do not establish TH12's ABI. An independent ordinary file-member
source control is described below; it does not justify forcing EDI.

## Boundary and origin review

The retained menu boundary has78 instructions covering all259 bytes, with5
preceding and13 following INT3 bytes. The factory has46 instructions covering
all176 bytes, with11 preceding INT3 bytes and an immediate next PUSH EAX entry
at435870 after RET8. That separate gap entry is an unaccepted hypothesis, not
factory padding. Existing boundary and indeterminate-origin classifications
remain separate from source or exactness.

Actual menu calls are41E0B1,420AC3,436EBE and playback43B9F1. The factory's
thirteen direct call sites include the menu's4328CD/8F9, the related432720
owner and later replay/menu owners. No original symbol or archive establishes
authorship from these behavioral relationships.

Whole-file raw exterior/interior review finds no menu absolute candidate. Its
eight relative coincidences412892,41703C,427C16,42A8E1,42DBEE,4326C4,43C07F
and43C089 overlap noncontrol operands or opcodes. In particular412892 is in
the MOV [EAX+40],200 at the412890 inventory gap, and43C089 overlaps the actual
43C085 call46D04A rather than its complete REL32 field. Factory absolute
coincidences at file9EA32/9F5C6 are ASCII `EXC` plus a string terminator, and
fileA2F71 overlaps the aligned floating constant atA2F70 and a following zero
byte. Its six relative coincidences41ECBF,4314B1,433F23,434D57,435087 and
43544F also overlap opcodes/immediates, including a JGE's second opcode and
MOV CL,12. No established exterior interior entry follows from these scans.

## Selected contexts and directed source observations

The initial13-TU source context supplies actual events/lookup, sound-stop/queue/
music and VM pool/reset/binding/publication sources, plus independent event,
sound and menu probes. Its menu260/native259/all17/full134 and factory171/
native176/all11/full151 are strict size rejections. The first112 normalized menu
bytes, including both lazy timers, agree. Reusing a local ID is replaced by
direct assignment of each factory result to its actual menu field.

A14-TU control adds actual general SceneAnimationFactory source. Menu becomes
258/native259/all17/full136, while factory remains171/all11/full151; adding that
source does not restore native file/BindScript interfaces. It is excluded from
the subsequent selected graph. The actual playback reader/callback replace that
general-factory support: the14-TU source then retains the same two diagnostics.
An independent complete14-TU ordinary file-member factory control also leaves
those sizes/field/difference counts unchanged. It is discarded, and the original
free-function source fingerprints verify against the cold producer after exact
restoration, without receipt refresh.

The all-/GL graph gives BindScript a private EDI file/EAX VM/EBX script interface,
where native requires ECX file and two stack arguments. TH12's earlier graze and
effect contexts already identify a normal-COFF support boundary for this actual
source as a directed solution to that mismatch. The selected final producer
tests that existing per-TU boundary without changing logical types, forcing
registers or inserting stack words. This restores the factory's native EDI file/
RET8 and BindScript ECX/two-stack-word protocols. The menu becomes259/all17/
full20, with only final snapshot scheduling differences at222..254. The factory
becomes169/native176/all11/full61: publication constructs directly into its
return storage instead of the native temporary-ID value extraction/copy.
Ordinary value construction from PublishSceneVmSecondaryBack(vm).value supplies
the native temporary extraction and return copy using the existing ID type. The
final complete target-bound14-TU cold producer gives factory176/all11/full11,
strict byte rejection: only offsets2/18/62/66/70/74/78/82/98/125/172 differ.
They are0Ch versus10h frame allocation and corresponding stack references;
every other byte agrees. Menu remains259/all17/full20, strict field-layout
rejection at222..254. No unit enters the exact ledger. Matching total sizes or
independently bound fields do not close these differences.

The same image preserves actual event102/all2, lookup79/all0, sound stop77/all3
and sound enqueue151/all8 with zero differences. Actual binding223/all5/full208,
secondary publication116/native123/all1/full49 and allocation198/native200/all6/
full186 remain nonexact in this selected graph. Previously accepted allocation
source is not removed from its historical ledger because this distinct context
does not reproduce it. Actual playback still gives391/native395/all19/full367
and callback5/native8/all1/full7: providing the actual end-menu source does not
resolve their missing ECX frame/return form. Their canonical two-TU recipes
remain unchanged.

Only show-replay-end-menu and create-replay-menu-animation select this new shared
producer. Historical playback, lifetime, scene-factory and sound cohorts are
not rebuilt merely because they contribute actual providers here. The selected
playback source supplies the real caller while its historical two-TU canonical
recipe remains unchanged.

```bash
scripts/repo-python scripts/build-match-unit.py --unit show-replay-end-menu \
  --unit create-replay-menu-animation
scripts/repo-python scripts/compare-linked-function.py --unit show-replay-end-menu
scripts/repo-python scripts/compare-linked-function.py --unit create-replay-menu-animation
scripts/repo-python scripts/test-replay-end-menu.py
```

## Owned source protocols

All8 seven-TU VC9 i386 real-CRT cases pass again with the final value-construction
source. The driver runs actual menu/factory,
VM allocation/reset/binding/publication and lookup. Interpreter, animation-prepare,
event, sound-stop and enqueue calls have explicit observation fixtures; those
fixtures check arguments, publication/call order and global replacements rather
than claim the full implementation of those native providers. The native selected
image separately supplies the maintained event/sound providers. No diagnostic
anchors, game data or original executable code runs in the CRT program.

Five menu cases cover all four initialized/uninitialized timer combinations,
both lock modes and replacement of the menu/session globals during first script
execution. Animation preparation replaces source43E4 before the second file read;
the sound-stop fixture replaces time scale with negative zero and loading bits
before their snapshots. Full2E0 original/replacement owner, both runtime sessions,
file, runtime and sound-queue shadows constrain unrelated bytes. Checks cover
low16 file index, script75/104, untouched layer31/32, two secondary-list IDs and
node linkage, saved signed-zero bits, preserved initialized timer scale pointers
and Pause command identity. Three separate factory cases verify unlocked/locked
creation and a callback clearing flag8000 before exit. The last example observes
the native retained depth/critical section, then explicitly balances its owned
test lock for teardown. These bounded examples remain separate from full menu
data/state closure, exception safety, native-game equivalence and portability.
