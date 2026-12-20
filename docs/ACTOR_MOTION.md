# Shared actor and projectile motion

The maintained motion group follows TH11's physical record and natural C++
operations, with independent TH12 complete-owner and caller review. These
helpers are shared by actor state, script changes and other moving objects;
their names do not establish an original nominal class or translation unit.

| TH12 entry | Operation | Native bytes | Cold candidate/status |
| --- | --- | ---: | --- |
| 00464D50 | AdvanceSecondaryMotion | 84 | Exact |
| 00464DB0 | ComposeSecondaryMotion | 243 | 236-byte frontier |
| 00464EB0 | RecomposeSecondaryMotion | 202 | Exact |
| 00465320 | QuantizeSecondaryMotionPosition | 99 | 88-byte frontier |
| 00464780 | RotateSecondaryMotionPair | 86 | 90-byte frontier |
| 00465280 | SecondaryMotionAngleDifference | 101 | Exact |
| 00465390 | SecondaryMotionPair::SetPolar | 30 | Exact (inline-asm FSINCOS) |

Advance and angle difference pass complete cold comparison, including all
three callee fields for advance and all three constant fields for angle
difference. Recomposition now passes with all eight linked fields. Other
frontiers fail complete-size guards; no Oracle behavior changed.

## Physical record and actual callers

The record is 34h bytes: position at +0, velocity or polar center at +C,
Cartesian speed or angular increment at +18, angle +1C, radius +20,
radial velocity +24, tilt +28, ellipse ratio +2C and flags +30. The standalone
view agrees with the earlier actor construction record in size and offsets.
The construction header and historical producers are unchanged.

State update at 00413840 advances local +68 and offset +9C when their tweens
are inactive, composes both, then calls world composition at 00413700.
The latter calls the same composition helper on world +34. The secondary
instruction dispatcher at 004154D0 has five recomposition calls after polar,
center or ellipse state changes. A separate moving-object caller at 00407B80
advances and composes its embedded record at +4. These sites distinguish the
recomposition operation from a second frame advance.

## Motion operations

Advance selects on flag bit zero. Cartesian mode computes XY velocity from
angle and speed, then clears Z velocity. Polar mode adds radial velocity to
radius and updates angle from angular increment plus angle. TH12 calls
`NormalizeAngle` **twice** on that sum; TH11's single-call source is insufficient.
Each normalization has its own bounded correction count, so the extra call can
change finite inputs even when ordinary small angles look identical.

Compose adds all three velocity components to position in Cartesian mode.
In polar mode it constructs an XY offset and adds the polar center. Flag bit
one selects ellipse scaling: take the one-turn signed angle difference from
tilt, normalize twice, construct a radius vector, scale its X component by
ellipse ratio and rotate it by tilt. Z becomes center Z plus a **double positive
zero**, rather than a bitwise copy; this matters for signed zero. Both modes
finish by quantizing XY. Recompose uses that same polar reconstruction when
enabled and always quantizes XY, but does not add Cartesian velocity.

The caller's saved radius is an argument for the later polar call. The angle
difference helper actually consumes two floats and returns RET8; no unused
third parameter is introduced from the caller's temporary outgoing stack area.

### Match recomposition through a shared polar center

After constructing the circular or elliptical offset, use one reference to
`velocity` for all three polar-center reads. VC9 now stages the rounded X
and Y components before publishing them and keeps the double positive-zero
operand at native `+ABh` instead of `+AEh`. Taking the center by value grows
the candidate to 226 bytes; changing the final aggregate assignment to
`memcpy` preserves the former schedule and 26 role-bound differences.

The selected cold primary is **202/202 exact**, including the native EBX
receiver, all seven callee fields and the positive-zero operand. Advance's
84-byte owner stays exact in the same image. Eight VC9/CRT cases cover both
polar modes, positive and negative center Z, and both signed zeros. They
check that only position changes, including when the center retains negative
zero and the published Z is positive zero. This verifies the primary graph;
the dispatcher and other callers can still choose different private registers.
The scoped cold polar-primitive, world-position and script-viewer update
replays also pass. Retained relinks leave the complete dispatcher and
actor-state callers unchanged. Their recomposition providers still differ
from the native primary, at 199 and 196 bytes respectively.

### Keep the composer's circular X continuation distinct

The 236-byte composition provider still folds the circular X addition
into the elliptical continuation. Native computes it immediately after
circular `SetPolar` and branches to the shared rounded store. Sharing a
center reference alone leaves the folded continuation, and splitting a
named float result produces two extra round/reload instructions at the
join (244 bytes). The double-result and shared-position controls still
fold the addition. Distinct branch-local offset and position objects
instead expand the body to 286 bytes and clone the positive-zero field.
None replaces the selected composition source.

## Math boundaries

Angle difference at 00465280 uses double representations of float-rounded pi
and two pi. Each strict comparison can apply at most one turn correction.
It does not repeatedly normalize arbitrary large differences. The three return
paths round the result to float. Its constants are independently verified at
004A3CD8 and 004A3CD0.

Quantization at 00465320 multiplies X/Y by double 100, stores each scaled value
as float, applies the VC9 float `floor` overload, stores the rounded float and
divides by double 100. Negative values round downward. Z and other record fields
survive. The native owner has a 40h-aligned stack frame; ordinary source frame
generation remains a codegen frontier.

Rotation at 00464780 rounds sine and cosine to float before its component
arithmetic and rereads input X after storing output X. Aliased input/output is
therefore observable; an alias-safe temporary matrix operation would change it.
The native frame alignment and x87 scheduling remain separate codegen questions.

The pair member at 00465390 receives ECX and returns RET8. It is exact as the
inline `__asm` FSINCOS primitive shared by every physical polar-pair owner: one
reduction, extended products and two float stores. C `sin`/`cos` forms compile
to separate FCOS/FSIN and an EAX receiver.

## Verification scope

All seven extents have independent instruction/CFG/return/neighbor review and
no external interior entries. No candidate boundary or denominator is changed.
The compile-only producer uses actual maintained callees and independently
varying inputs, with exhaustive linked fields and primary PE/MAP/PDB ownership.
No diagnostic address-anchor image is run.

Motion producers preserve the polar member's observed ordinary thiscall boundary
by compiling that real support TU as normal COFF. The fully LTCG trial changed
its receiver to ESI and also changed its callers; no dummy parameter or forced
private convention is used. The member body remains a separately compared
frontier. An exact caller's target-bound callee field is not proof of exact
callee code. The angle-difference owner has a small independent dynamic caller,
so its three actual constant symbols remain visible to canonical replay.

```bash
scripts/repo-python scripts/test-secondary-motion.py
```

The source examples use pinned VC9 i386, the real CRT and the separate TH12
runtime prefix. Cases cover negative quantization, Cartesian composition versus
recomposition, both advance modes, the second normalization, circle/ellipse
composition, signed zero, rotation aliasing, one-turn angle boundaries and NaN
comparison fallthrough. This is bounded source-semantic validation; original
whole-game runtime equivalence, FP exception behavior and portability remain open.
