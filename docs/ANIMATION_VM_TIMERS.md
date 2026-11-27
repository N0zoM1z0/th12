# Animation VM timer services — R01 A

R01 A closes the two missing timer owners selected by the
[native dependency register](ANIMATION_VM_DEPENDENCIES.md). Both have complete
natural C++ source in `src/AnimationVmTimers.cpp`; the existing boundary reviews
remain valid. Original authorship, nominal declarations and production TU
partition remain indeterminate. No original class identity is inferred from
the shared timer layout.

| Native owner | Complete extent | Supported interface | Cold comparison |
| --- | --- | --- | --- |
| ResetAnimationVectorTweenTime | `00406340..00406373`, 52 bytes | EAX tween prefix, RET | Exact; one scale-address field |
| SubtractStageTimerFrames | `0043ADB0..0043ADC3`, 20 bytes | ESI timer, EAX signed frame amount, RET | Exact; one callee field |

## Native behavior and supported source

The reset receiver has a timer at +30. `AnimationVectorTweenTimeView` represents
that physical prefix without asserting whether the preceding three-component
values are integers or floats. Only timer previous/current/fraction/scale/flags
are accessed; tween values, duration and mode are not reset.

If flags bit 0 is clear, initialization writes fraction/current zero, previous
-999999 and the address of `g_AnimationTimeScale` at `004B2ED0`, then sets bit 0.
The final reset writes current/fraction zero and previous -1. If already
initialized, the existing scale pointer and all flag bits are retained. Native
FLDZ/FST/FSTP ordering and all stores match the compiled owner. The VM calls it
at `0045672E`, `004568FA` and `00456BF1`; incoming references also identify
callers `0040AA60` and `004154D0`, retained as later consumer leads.

The subtraction owner first negates the signed amount with 32-bit wrap, then
converts that signed result to float and calls `AddStageTimerOffset` at
`00464A20`. Unsigned subtraction followed by the native signed conversion
preserves INT_MIN without introducing signed-overflow UB. Negating the float
instead would produce the wrong sign for INT_MIN. Actual VM call `0045643B`
passes its timer at +68 in ESI and the resolved integer in EAX.

`AddStageTimerOffset` remains owned source in `StageTimerOffset.cpp` and a
separate code-generation frontier: this selected context emits 106 bytes versus
96 native bytes. Its ESI timer / stack float / RET4 interface is preserved.
Exactness of the 20-byte caller establishes its complete callee binding, not
exact acceptance of that provider. Existing `set-stage-timer` and
`add-stage-timer-offset` producer inputs are unchanged and were not replayed.
No RNG/vector aliases are consumed by these owners; their established contracts
remain in architecture without speculative or duplicate storage declarations.

## Selected producer and validation

Both units use the same cold VC9 RTM `/O2 /Ob1 /Gy /MT /EHsc /GL` context,
with `probes/animation-vm-timers-context.cpp` and the real timer-offset source.
Ordinary C++ declarations produce both native private register interfaces;
there are no fake arguments or register-forcing ABI declarations. The probe's
independent inputs retain both services. Its address-anchor executable is never
run as a game or source-semantic test.

Each entire primary-source PDB contribution has the native size. PE/MAP/PDB
ownership, producer receipt, all decoded fields and fixed internal branch
destinations pass the existing comparator with zero differences. Boundary and
origin reviews precede exact acceptance; origin remains indeterminate.

The separate real-CRT i386 test executes owned source and the real offset
provider. It checks both initialization branches, preservation of values/flags/
scale, a non-unit scale, zero and signed amounts, and INT_MAX/INT_MIN conversion.
It validates this source protocol, not original/reconstructed game equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit reset-animation-vector-tween-time --unit subtract-stage-timer-frames
scripts/repo-python scripts/compare-linked-function.py --unit reset-animation-vector-tween-time
scripts/repo-python scripts/compare-linked-function.py --unit subtract-stage-timer-frames
scripts/repo-python scripts/test-animation-vm-timers.py
```

R01 A passes its dependency gate and both new owners pass exact acceptance.
R01 B is next: six VM tween initializers. Whole-product closure and runtime
validation remain open. Rebuildable analysis/comparison/test artifacts may be
discarded as complete families under the repository artifact policy.
