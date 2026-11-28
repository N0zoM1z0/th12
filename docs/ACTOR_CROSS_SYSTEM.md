# R04/R06 contact, graze and damage dependencies

The completed item/distribution sources and the maintained ending body expose
the next required group before full actor state/creation. This register follows
actual native calls; role names are reconstruction interpretations, not original
symbols or proof of authorship. The entries below still require source.

| Entry | Bytes | Reviewed behavior / immediate prerequisites |
| --- | ---: | --- |
| 004391C0 | 304 | Bounded counter increment and +100/clamp, actual layer 23/script 144 ANM, positioned sound 44; all direct owned lower providers already exist |
| 00438370 | 561 | Contact transition: state 4, script 79 plus 32 script 80 ANMs, actual lookup/positioning, timers, optional sound 2, embedded binding and distortion flags |
| 00437980 | 244 | XY contact/near-contact test, session/state/flag gates; calls 438370 on an eligible contact |
| 00407700 | 29 | Timer current differs from previous and current modulo the supplied period is zero; no outbound calls |
| 00422C10 | 35 | Actual XYZ translation: X+32+192 doubles, Y+16 double, Z copy; no outbound calls |
| 00406DE0 | 116 | Six-entry bounded switch over two game-setting words; dispatches 4073B0/4079D0/408C10 under session-owner+3C gate |
| 00439ED0 | 1438 | Contact damage over 256 records then 128 timed areas; callbacks, VM events/release/replacement, timer predicate, translation,006DE0 dispatch and CRT trig |
| 0040FBE0 | 324 | Additional actual lower creator called by the concrete ending controller; complete semantic/ABI review pending |
| 0044AF00 | 1700 | Concrete ending controller reaches 412990,40FBE0, actual item/ANM/sound and CRT conversion; required by callback 44A890 |

## Reuse storage and existing owners

The 244/1438-byte services root their physical views at 4B4514, already declared as
`g_SecondaryActorReferences`. Do not add a second player/reference global. The
contact service reads XY at+97C/+980, a radius/config pointer at+A2C, state+A28,
timer+C400 and flags+C414. Preserve the existing partial reference view while
reviewing new typed projections; its nominal class and complete allocation stay
open. The contact distance threshold is a sum of squared radii, not an invented
square of summed radii. Ordered/unordered comparisons need raw x87 review.

The 304-byte service uses existing game-setting storage at 4B0CDC,4B0C78 and 4B0CF4.
It increments the first counter only below 99999999 and adds 100 before applying
the upper bound. It captures the actual actor ANM file, preserves the original
critical-section 9 protocol and queues sound 44 after publication. Its null-position
ANM branch is followed by an unconditional position-X read for sound: do not
invent an overall null-safe API from the inlined factory branch.

The 561-byte transition's native lookup loops operate on integer animation IDs;
decompiler float temporaries/extraout registers are not new inputs. Reuse actual
creation, lookup, VM binding and timers. Its embedded VM pointer and flag/session
reloads require complete review before source. Distortion storage is the existing
4B43CC global and session owners already have canonical declarations.

## Preserve the concrete cycle

Ending 414AF0 dispatches the actor+103C callback after clearing primary/count
drop state. Its known callback 44A890 reaches 44AF00; that controller creates
`UFO_EtBreak2` through 412990, reentering state 413840. A complete ending gate
therefore needs this R04/R06 group, not a null hook or replacement callback.

Next implement 304 using its already maintained lower providers, then the 561
transition before 244. Recover the timer/translation leaves and the real 006DE0
dispatch owners before 1438. Review concrete record callbacks before claiming
damage execution; base defaults or test returns cannot supply them. Close these
with state/creator and the concrete 1700/324 controller dependencies as one
mutually dependent execution package. Keep native frontiers, source gates,
original runtime and whole-product closure separate.
