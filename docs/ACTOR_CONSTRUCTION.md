# EnemyInf actor and state construction

TH11 supplies a useful typed member-construction pattern. TH12's actual offsets,
allocation, initialization operations and constructor ordering were reviewed
independently before adapting it. The new construction views coexist with the
existing narrow scheduler views; they do not merge unreviewed actor behavior.

| TH12 entry | Full native bytes | Operation | Canonical status |
| --- | ---: | --- | --- |
| `004123C0` | 126 | ConstructSecondaryActorState | Exact |
| `00413230` | 819 | ConstructSecondaryActor | Frontier: 825-byte candidate |

Both complete existing extents have CFG/reference/neighbor review and no external
interior entry. There is no new inventory gap or match-size waiver. Original
member declarations, authorship and production TU partition remain open.

## Identity, allocation and physical layout

The actor vtable at 0049FC50 has complete-object locator 004AA3E4 and type
descriptor 004B2EF8 naming `.?AVEnemyInf@@`. Its hierarchy names EnemyInf then
SptInf, independently supporting the observed manager base. The actual factory
pushes **27B8h** before operator new at 004129A0 and calls the constructor at
004129B3. That allocation observation does not reconstruct the factory.

The maintained construction view has the existing 103Ch manager base, one word
at +103C, state at +1040 with observed clear extent **1774h**, and a final word
at +27B4. The actor constructor clears +103C but leaves +27B4 untouched. It does
not clear the entire 27B8h allocation. Source role names still produce different
candidate RTTI text; no exact RTTI/data or whole-product credit follows.

The state view retains four 34h motion records, sixteen VM IDs at +E0, opaque
storage at +120..1DF, sixteen separate values at +1E0, frame timer +26C,
actor node +280, two vector tweens and six
pair tweens, eight 214h records at +48C, counter +1608 and a 58h effect at +1620.
Late timers are +1690/+16A4, flags +16B8, eight slots +16CC and owner +174C.
Static checks bind extents and key offsets. Unknown bytes and tail hooks receive
no invented ownership or behavior.

TH11's state was 163Ch, IDs numbered ten and the effect prefix was 3Ch. Its
layout must not be copied unchanged into TH12. Lifetime review independently
binds the VM ID walk to +E0; the original purpose of the +1E0 values remains open.

## State member construction

The state constructor itself has an empty C++ body. Timer member constructors
clear only flags bit zero at eleven actual locations: +27C, +2CC, +318, +354,
+390, +3CC, +408, +444, +480, +16A0 and +16B4. Other timer values remain as found.
Each of the eight records clears all 214h bytes and stores sentinel -1 at +208.
Other state bytes are untouched at this stage.

Ordinary typed timer/tween/record members generate the full 126-byte owner,
including its record-construction loop and one actual memset field. No loop
counter return, fake private ABI, copied instruction sequence or inert operation
is added to force codegen.

## Complete actor initialization

The manager base supplies its vptr and two embedded stack-counter zeroes. The
derived actor installs its own vptr and constructs the state members, then
**clears all 1774h state bytes**. This erases the record sentinels just installed:
standalone state construction leaves -1, while completed actor construction
leaves those sentinels zero. Reversing these operations would change behavior.

The body resets the embedded main VM: current/root pointers refer to main,
instruction and time become zero, ID becomes -1, owner refers to the actor and
root next/previous become null. It clears only main.flags bit zero; stack data,
difficulty and other preexisting main flag bits are not blanket-cleared.

State setup stores the owner and self-node, zeros tween durations and three
motion records, sets four extent scalars to 24, writes -1 at +168C and index,
clears the effect and sets width/height to 32. The three timer member resets
initialize scale/flag as required and leave previous -1, current/fraction zero.
This is the observed member reset, distinct from global SetStageTimer's frame
assignment semantics. The other tween timers remain zero after the full clear.

Enabled becomes one and the actor borrows master.program. The real subroutine
lookup supplies current.instruction and time is zeroed again. A lookup miss
leaves a null instruction; no new error return or master/program guard is added.
Counter bit one and its first three values are cleared. Each of eight slots
gets life/frame thresholds -1 and a null life-script pointer. Finally, **all
sixteen +1E0 values become FFFFFFFFh**, replacing the earlier clear values.
The distinct VM ID cells at +E0 retain zero from the full clear.
No master-list registration or original virtual override is fabricated here.

## Compiler and ownership evidence

The actual constructor caller supplies the state initializer's native ESI
receiver naturally. Its cold pinned VC9 /GL complete primary-source PE/MAP/PDB
contribution and exhaustive memset field have zero differences over 126 bytes.
The actor source is complete but its primary contribution has 825 bytes against
all 819 required native bytes. Its early cached EBP main-subobject pointer and
store/register schedule differ; the strict full-extent guard rejects it. Native
constructor/profile/subobject lifetime context remains open. No padding or fake
register declarations relax that rejection.

The game-global EnemyInf virtual overrides remain declaration-only. Subsequent
[lifetime review](ACTOR_LIFETIME.md) supplies the actual actor destructor,
detach and binding cleanup source, now included in the construction producer.
Its address-anchor image is never executed. Private review, RTTI/allocation records,
field manifests and cold reports are under `.analysis/actor-construction/`.

## Bounded source examples

```bash
scripts/repo-python scripts/test-actor-construction.py
```

The maintained construction, program, lookup and manager-default sources link
with VC9 i386 and the real CRT. Explicit byte-pattern storage verifies the entire
standalone state mutation set, the actor's preserved tail/main bytes, root/self
links, borrowed program and both successful/missing subroutine results. It also
checks record-sentinel erasure, timer reset semantics, slot thresholds, zero VM
IDs and all sixteen separate +1E0 sentinels. Raw fixed-offset checks after real
destruction retain that distinction independently of the source field names.

Test-only virtual service bodies abort if construction calls them. Each fixture
registers its completed node before invoking the real actor/base destructor
chain, and verifies the master becomes empty afterward. Unreviewed game-global
overrides are not supplied. Full gameplay, original/reconstructed game runtime
equivalence and portability remain open.
