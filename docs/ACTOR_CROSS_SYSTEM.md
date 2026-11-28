# R04/R06 contact, graze and damage dependencies

The completed item/distribution sources and the maintained ending body expose
the next required group before full actor state/creation. This register follows
actual native calls; role names are reconstruction interpretations, not original
symbols or proof of authorship. Graze now has complete source; the other entries
below still require source.

| Entry | Bytes | Reviewed behavior / immediate prerequisites |
| --- | ---: | --- |
| 004391C0 | 304 | RegisterSecondaryGraze; complete source, all22 fields replay at native positions; ten stack-byte differences remain |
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

## Graze source checkpoint

`SecondaryGrazeSettingsView` projects the actual fields at canonical settings
base 4B0C40 +38/+9C/+B4. The existing 88h prefix declaration, its source and accepted
producers stay unchanged. The real-CRT driver backs that same canonical symbol
with one completeB8h input projection through the existing data-alias pattern;
there is no second settings global or replacement owned provider.

The source retains signed count saturation, wrapping +100 before the signed
upper clamp, captured actor-file input, the actual critical-section 9 protocol,
layer 23/script 144 allocation/binding/publication and positioned sound 44. The
null ANM branch uses a real three-float zero vector copy, as observed natively;
the final sound still reads the input X unconditionally. Ordinary binding may
clear the pre-bind flags, and a missing/busy script still reaches publication
and sound. No range guard, null-return policy or dropped branch is added.

```bash
scripts/repo-python scripts/test-secondary-graze.py
scripts/repo-python scripts/build-match-unit.py --unit register-secondary-graze
scripts/repo-python scripts/compare-linked-function.py --unit register-secondary-graze
```

The initial all-/GL context emits a complete 303-byte primary MAP/PDB owner with
22 decoded fields, all bound to the native destination multiplicities. Its
BindScript call uses private EAX/EBX/EDI inputs instead of native thiscall ECX
with two stack arguments. Compiling only the actual script-binding support TU
as ordinary COFF restores that native entry contract. The retained primary
is 304/native 304; exhaustive decoding and all 22 canonical fields now replay at
their native offsets. Complete comparison still finds ten byte differences:
+2,+18,+138,+142,+146,+150,+154,+158,+242,+300. They are the 0Ch versus native 10h
local allocation and the corresponding input/zero-vector/result-slot/epilogue
displacements. No padding, inert local, fake ABI or stack masking closes them,
so no exact row is added. This context does not establish the original TU split;
use the genuine state/contact callers before further convergence experiments.

The 46-provider real-CRT graph passes both lock modes with actual interpreter,
VM reset/binding/allocation/publication and sound enqueue. It checks count/value
saturation, signed/wrapping cases, unchanged settings bytes, translated XYZ,
sound metadata/pan, repeated effects even when both counters stay capped, and
publication/sound after rejected scripts. Prepared renderer/file/settings inputs
are explicit; this is the bounded graze source gate, not bootstrap, native exact,
original-game runtime or whole-product closure. Native 74-instruction/304-byte
boundary and indeterminate origin decisions remain intact.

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

Next implement the561 transition before244 using actual ANM/timer/sound and
distortion providers. Recover the timer/translation leaves and the real006DE0
dispatch owners before 1438. Review concrete record callbacks before claiming
damage execution; base defaults or test returns cannot supply them. Close these
with state/creator and the concrete 1700/324 controller dependencies as one
mutually dependent execution package. Keep native frontiers, source gates,
original runtime and whole-product closure separate.
