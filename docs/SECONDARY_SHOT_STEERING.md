# Secondary shot steering callback

The reviewed 500-byte callback at 0043A480 is referenced by the update table
word at 004AEBD8. ECX is the unused callback owner, EDX is the shot, and
all returns produce zero. The existing reviewed boundary and indeterminate
origin remain in force.

The source uses the actual SecondaryShotView and SecondaryMasterView layouts.
State 2 returns immediately. Without a master, only the cached actor pointer
is cleared. With a master and no cached actor, the callback copies the
position, searches strictly within radius 256, and captures the selected
actor's serial. Cached serial membership is checked in the master list;
missing or zero serial clears both pointer and serial, while an ineligible
actor (flags 0x21 or 0x06000000) clears only the pointer. The list check
validates serial membership, not pointer identity.

Without an eligible target, the speed increases by float-rounded 0.1 up to
16. The eligible-target path computes the wrapped direction difference using
the independently sourced angle and difference providers. From frame 60
onward the speed increases by 0.2 without a clamp or angle write. Before
frame 60, the magnitude >= float-rounded pi/4 subtracts 0.2 with a lower
limit of 4; magnitude < float-rounded pi/12 adds 0.2 with an upper limit
of 16. The middle interval retains the captured speed. The signed difference
scales by float-rounded 0.08, rounds to float, adds the current angle, rounds
again, and goes through NormalizeAngle and SetActorInstructionMotionAngle.
The speed is published after the angle call. NaN magnitude does not enter
either speed adjustment.

The selected cold VC9 /GL PE/MAP/PDB context supplies actual nearest,
position-angle, wrapped-angle and angle-setting implementations. The complete
primary contribution is 499/native500 bytes. All 17 decoded linked fields
can be bound in a read-only diagnostic, but strict extent comparison rejects.
The native master/zero registers are EBP/EBX, while the candidate uses
EBX/EBP. Clearing stores are reversed, the >=60 arm is placed early, and
the absolute-value computation has an extra spill. No exactness or native
runtime equivalence is claimed. No full-game replay was run.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-steering-shot
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-steering-shot
```

## Adjacent mathematical leaf owners

Three distinct reviewed entries at 0043AC30 (XY length, 47 bytes), 0043AC60
(XY length at offsets 0Ch/10h, 48 bytes), and 0043AC90 (XY angle, 31 bytes)
now have natural C++ using the existing motion/pair views. Their nominal
original owner and incoming references remain unknown. Each is physically
separate; the probe does not claim original caller recovery. The first shared
selector probe produced smaller unaligned frames (33/34/19 bytes), so the
canonical recipes use independent dynamic indexed-input probes. The velocity
length owner passes strict cold comparison at 48 bytes with its sole CRT
__CIsqrt field and zero differences. The independent XY pair length and pair angle recipes also pass strict
cold comparison at 47 and 31 bytes respectively, each with its sole CRT
field and zero differences. All three physical entries are exact-ledger
accepted; no original caller or authorship claim follows from this.

## Bounded source execution

`scripts/test-secondary-shot-steering.py` compiles the reconstructed callback
and its actual math, actor-selection and angle-setting providers with VC9,
links the real CRT and existing presentation dependencies, and executes the
fixture in the separate runtime prefix. The state-2 early return, missing
master, cached serial failure, ineligible cached actor, strict radius
boundary, acquisition, all three angular bands, frame-60 speed behavior and
three standalone math helpers pass. The original game is not executed by
this test, and the diagnostic linked-PE candidate is not used as a runtime.


## December 11: restore the young-shot branch and rounded magnitude

The frame-60 condition is now expressed as the native young-shot branch
followed by the older-shot speed-only arm. Converting the float difference
to double for `fabs` and explicitly rounding the absolute result back to
float recovers the native single scratch-store/reload, the double pi/4
comparison and the float pi/12 comparison; the signed difference remains
live for the final angle adjustment. The candidate now places the >=60
arm after the angle update. Selected cold comparison is 495/native500
bytes, all17 fields diagnostically bound, and 295 differing/missing byte
positions (previously499/500 and292). This is a structural improvement
in the arithmetic/branch schedule, not a reduction in the overall
positional byte difference count. The remaining 5-byte extent gap follows
the merged cached-pointer clear tail; native master/zero registers are
still exchanged. A double-magnitude-only variant lost a native field;
reversing the clearing stores or explicitly labeling the fallback gave
identical code, so those variants were discarded. The focused steering
and math source fixture passes after recompiling the changed TU and
relinking the retained real-CRT support objects.
