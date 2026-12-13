# Animation VM tween initialization — R01 B

R01 B supplies complete natural C++ source for the six missing initializers in
`src/AnimationVmTweenSetup.cpp`. The supported physical projection in its header
reuses existing pair, integer-vector, scalar and timer layouts. It does not
change the complete VM allocation or assert original class names. Boundary
reviews precede this source package; all six origins remain indeterminate.

| Native owner | Tween / timer offset | Complete native bytes | Selected candidate | Acceptance |
| --- | --- | ---: | ---: | --- |
| ConfigureAnimationScaleTween `00425790` | +1AC / +1CC | 138 | 138 | Exact |
| ConfigureAnimationSecondaryScaleTween `00459530` | +1E8 / +208 | 138 | 138 | Exact |
| ConfigureAnimationSecondaryAlphaTween `004595C0` | +270 / +280 | 118 | 118 | Exact |
| ConfigureAnimationSecondaryColorTween `00459640` | +224 / +254 | 216 | 216 | Frontier |
| ConfigureAnimationColorTween `00459830` | +E8 / +118 | 216 | 216 | Frontier |
| ConfigureAnimationAlphaTween `004599B0` | +134 / +144 | 132 | 132 | Exact in actual ANM graph |

## Stores, capture and interfaces

All six owners set duration and zero-extended byte mode, install initial/target
values and reset their timer to current/fraction zero and previous -1. A clear
initialization bit also sets the scale pointer to `004B2ED0` and preserves other
flags. Already initialized timers retain their scale pointer. Initialization
stores, including previous=-999999 before the final reset, remain in source.

The pair owners copy two raw float words for each endpoint, including their
bit patterns. They leave both control pairs intact. The primary alpha owner
clears both integer controls; secondary alpha preserves them. Color owners
clear both integer control triples before reading the byte inputs. All three
color bytes are zero-extended. Both endpoint triples are captured before either
endpoint is overwritten, so input pointers can alias destination storage.
Color byte order is the actual physical order, without a guessed RGB reorder.

Native pair/color interfaces are EAX VM, EDX initial pointer, ECX target pointer,
stack duration and byte mode, RET8. Native secondary alpha uses EAX VM, ECX
duration, DL mode and stack initial/target bytes, RET8. Primary alpha instead
has EAX VM, ECX duration and stack mode/initial/target, RET12. Analyzer fastcall
or thiscall labels do not describe these complete interfaces.

Actual VM calls are `00456C79`/`00456CF4` for the two pairs, `00456ADD` for
secondary alpha, `00456A90`/`004569A2` for secondary/primary color, and
`004562AD`/`004569F1` for primary alpha. Pair inputs come from VM +40/+50;
color/alpha inputs come from the two packed color words and resolved operands.
`004237E0` is another incoming caller of the first pair owner. Preserve it as
a later scene consumer, without enlarging this helper producer arbitrarily.

## Complete comparisons and remaining code generation

The selected cold VC9 RTM producer uses `/O2 /Ob1 /Gy /MT /EHsc /GL`, the six
owned functions and `probes/animation-vm-tween-setup-context.cpp`. All probe
operands are real independent values; there are no ABI-forcing fake arguments.
The diagnostic address-anchor image is never executed.

The two pair owners and secondary alpha have complete primary-source PDB
contributions of the native size. Every decoded field (one scale address per
owner), PE/MAP/PDB ownership, producer receipt and fixed local destination passes
zero-difference replay. These three were the exact results in the initial
independent graph.

Each color candidate owns a complete 216-byte contribution and its scale field
binds correctly. Secondary/primary color retain 50/46 differing bytes, beginning
at offset 71. The native instructions capture target byte 2/1/0 and then
initial byte 2/1/0, whereas the aggregate conversion candidate interleaves the
captures and assigns different registers/store schedules. Capturing both complete
values preserves destination alias behavior. Moving mode after control clearing
recovered the native prefix; introducing an inline three-argument vector factory
did not recover the remaining capture schedule and was removed. Matching size
and correct external binding do not establish exactness.

The original independent primary-alpha contribution was 130 bytes versus
132 native. That producer retained mode in DL with RET8, while native uses its stack
slot with RET12. The final scale field and timer branch are consequently two
bytes earlier. All parameters are real; changing the nominal ABI or adding an
unused parameter to reserve EDX is not an acceptable remedy.

The next discriminating context is the actual complete VM in R02 B: repeat the
three frontier comparisons there, preserving the independent producer. Determine
whether real caller liveness recovers primary alpha's stack mode and whether
supported vector construction/TU evidence recovers color capture scheduling.
If not, carry those precise questions into R09 caller/TU convergence; do not
sweep flags or accept the equal-sized color candidates. No previously accepted
producer graph is expanded or invalidated by this package.

## Source checks and replay

The separate VC9 i386 real-CRT test exercises all six owners. It checks unsigned
bytes above 127, raw pair payloads, negative/zero durations, mode 255, preserved
versus cleared controls, both timer initialization paths and retained scale/
flags. Two color alias scenarios check endpoint capture and control clearing
before capture. These are owned-source protocols, not original-game runtime
equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit configure-animation-scale-tween --unit configure-animation-secondary-scale-tween --unit configure-animation-secondary-alpha-tween --unit configure-animation-secondary-color-tween --unit configure-animation-color-tween --unit configure-animation-alpha-tween
scripts/repo-python scripts/compare-linked-function.py --unit configure-animation-scale-tween
scripts/repo-python scripts/compare-linked-function.py --unit configure-animation-secondary-scale-tween
scripts/repo-python scripts/compare-linked-function.py --unit configure-animation-secondary-alpha-tween
scripts/repo-python scripts/compare-linked-function.py --unit configure-animation-secondary-color-tween
scripts/repo-python scripts/compare-linked-function.py --unit configure-animation-color-tween
scripts/repo-python scripts/compare-linked-function.py --unit configure-animation-alpha-tween
scripts/repo-python scripts/test-animation-vm-tween-setup.py
```

Frontier comparisons return nonzero. R01 B passes its source dependency gate:
complete behavior, native interfaces, storage and the sole external scale alias
are supported. Three owners pass exact acceptance and three remain frontiers.
R01 C's polar/generated-storage/callback group is next. Complete generated
families are disposable under the artifact policy after findings are retained.

R02 B's [actual VM contexts](ANIMATION_VM_EXECUTION.md#actual-helper-caller-context-replays)
now replay the three retained frontiers as complete primary owners. Both colors
are 220/216 with one fully decoded field. Primary alpha is 132/132: real caller
information restores stack mode and RET12, but full strict replay still finds
35 differing bytes in mode/initial capture scheduling. These were the initial
actual-caller observations before the primary-alpha source change below.

## Match primary alpha through the actual interpreter

Both native primary-alpha call sites in `ExecuteAnimationVm` supply stack
mode and the two alpha bytes. Keep that actual caller graph; the independent
probe did not establish the private ABI. A scoped VC9 size preference restores
the ordered duration, mode and initial stores and their load registers. By
itself it emits a 129-byte contribution: the final previous-frame reset folds
to a read-modify-write `OR`. The native reset writes fraction, current and
previous in order without reading the old previous frame. A qualified final
store retains that boundary while sharing first-use initialization with the
other setup owners. The preference is local to primary alpha; its presence
in the original source or compiler profile is not claimed.

Cold `configure-animation-alpha-tween-vm-context` now passes all **132 bytes**,
including the one scale field at `+0x61`, with zero differences. The native
receiver is EAX, duration ECX, and the return pops 12 bytes. The refreshed
independent setup family also compares with zero differences; the actual VM
recipe is canonical. This does not close `ExecuteAnimationVm` or either color
setup. In the color controls,
explicit target-first capture and interleaved native lane stores left the
standalone bodies at 216 bytes with 41/46 differing positions. The actual VM
contributions were 210/216 and still stacked the receiver; making the lane
reads volatile enlarged the independent contributions instead. No color
variant is selected.
