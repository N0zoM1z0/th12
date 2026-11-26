# Stage script interpreter

`ExecuteStageSceneScript` reconstructs the complete logical interpreter at
`4049A0`. The reviewed owner extends through `4055CF`: 3016 executable bytes,
followed by the 19-entry opcode table at `405568` and the seven-entry oscillator
table at `4055B4`. The previous 3016-byte analyzer candidate omitted these 104
table bytes. All 685 decoded code instructions are reachable when the two
guarded dispatches are included; all 26 table destinations are instruction
starts in this owner. Only these table entries reference its interior. The next
owner begins at `4055D0`. Origin, original class names and production TU remain
indeterminate.

The native interface takes the Stage pointer on the stack, returns zero in EAX
and pops four bytes. The independent `StageScriptMachineView` projects existing
storage without changing the constructed Stage allocation. Oscillator state is
at `20`, timers at `24` and `38`, cursor at `4C`, target/position/up tweens at
`50/9C/E8`, and fog tween at `134`. The third vector tween is a TH12 addition
relative to the reviewed TH11 reference; fog consequently moves from `E8` to
`134`. Camera fog occupies `3708..3723`, including four float color channels
and the packed word.

| Opcode | Behavior |
| --- | --- |
| 0 | Hold the script cursor and clock, then apply active tweens and oscillator |
| 1 | Set script time from the second word, jump relative to `scriptBase`, reevaluate due time |
| 2 / 3 | Set camera position and update delta / start its vector tween |
| 4 / 5 | Set target offset / start its vector tween |
| 6 / 7 | Set up vector / field of view |
| 8 / 9 | Set packed fog and channels / start fog interpolation |
| 10 / 11 | Start position / target Hermite interpolation, mode 8 |
| 12 | Set low-byte oscillator mode and reset its timer |
| 13 | Store the first word at the existing runtime's `+9C0` |
| 14 | Disable a script VM for a negative script ID, otherwise reset and bind it |
| 15 / 16 | Advance normally; no interpreter side effect |
| 17 | Destroy/delete the old mesh binding, initialize distortion and create a mesh |
| 18 | Start up-vector interpolation |

Unknown opcodes advance normally. Instruction sizes are signed shorts; jumps
use the live cursor and the existing `scriptBase`, not the resource header.
Reaching a future instruction advances the script timer once. Opcode zero
bypasses that advance. Active tweens run in target, position, fog, up order.
Tween timers reset to previous `-1`, current/fraction zero, distinct from setting
the script timer to an actual frame.

Opcode 12 with zero clears only the eye offset, preserving the up vector.
Opcode 14 uses VM stride `4B4`, parameter bytes `49D/49C`, and flags at `47C`.
The maintained ANM binding owner performs another reset before execution; the
test exercises that real call chain. Opcode 17 initializes minimum/current
radii `112/192`, the `35E8` word to all ones, both normalized phases to zero,
and uses a `17 x 7` mesh for mode 1 or `17 x 17` otherwise. The observed mesh
constructor has two logical dimensions; no unused flags argument is added.
Its body is now reconstructed alongside row creation and callback publication;
see [mesh construction](STAGE_MESH_CONSTRUCTION.md).

Oscillator mode 1 uses normalized phase, cosine minus one, and a 512-frame
period. Mode 2 uses normalized sine with a doubled normalized phase for Z and
a 2048-frame period. Modes 5/6/7 use a phase shifted by the float-rounded pi;
their periods are 2048/1024/512. Mode 5 also doubles the phase for its Z sine.
Its temporary stack offset must account for the intervening push: interpreting
that slot without tracking ESP incorrectly doubles the sine result. Modes 3/4
and unknown modes leave the oscillator timer alone. Timer wrap resets after
evaluating the current frame, preserving untouched camera components.

TH11 supplied the structural reference, not target evidence. TH12's complete
CFG, calls, physical offsets, constants, switch tails and oscillator stack
slots were independently inspected using local read-only Ghidra and Capstone.
The manifest retains 92 native linked fields, including every table entry and
the compiler EH-handler binding. Complete cold comparisons are retained for
the interpreter and its actual Stage update caller. These remain frontiers;
source coverage does not establish exact code generation or native product
closure. With the actual mesh construction graph the interpreter is 3088/3120
bytes (the prior constructor-anchor context was 3116); its caller remains
1840/1742. Both formal comparisons reject the complete-owner size difference.
Candidate decoded field inventories are complete (92 and 54 respectively),
but no shifted-field diagnostic grants exact credit. The interpreter's local
allocation is `A8` versus native `A0`; its up-tween branch is emitted after
mesh handling, whereas native places that branch between up assignment and
field of view. Source grouping and genuine caller/TU context remain concrete
codegen leads. No assembly, copied bytes, padding or artificial ABI inputs were
added.

`scripts/repo-python scripts/test-stage-script.py` builds a real CRT-linked
VC9 i386 executable from the maintained interpreter, timers/tweens, angle math,
VM reset/binding and binding-block destructor. Synthetic variable-length STD
streams cover scheduling, signed strides, three vector channels, fog, Hermite
endpoints, oscillator samples/wrap, runtime storage, VM disabling/binding and
mesh replacement. ANM execution and a recording mesh constructor are explicit
fixtures in this focused driver. The mesh construction driver additionally
exercises the actual constructor, row creation and publication through the
interpreter. This does not run the diagnostic address-anchor PE, original
game or original resources, and grants no original-runtime equivalence claim.
