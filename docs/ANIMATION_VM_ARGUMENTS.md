# Animation VM arguments and writable destinations — R02 A

`AnimationVmArguments.cpp` supplies the four complete argument/destination
owners selected by the R00 register. The associated header is a physical view
of the established VM allocation and two MainRuntime vector aliases. It does
not create storage or assert original nominal types. Existing boundary and
origin reviews precede this package; authorship remains indeterminate.

| Owner | Complete extent | Native interface |
| --- | --- | --- |
| ReadAnimationFloatArgument | `004551B0..004553E7`, 568 bytes | EAX VM; stack float selector; x87 result; RET4 |
| ReadAnimationIntArgument | `004553F0..004554C2`, 211 bytes | ECX VM; EAX selector/result; RET |
| AnimationFloatDestination | `004554D0..00455571`, 162 bytes | ESI VM; EDI operand pointer; EAX destination; RET |
| AnimationIntDestination | `00455580..004555E7`, 104 bytes | EDX VM; EAX operand/destination pointer; RET |

## Selector and storage contract

The float reader and float destination convert the input float to an integer
selector with the reviewed CRT `__ftol2_sse` at `004931E0`. Fractional values
such as 10004.75 select 10004. The integer reader/destination use integer IDs
directly. Float-to-integer cell reads use four fixed tail jumps to that same
CRT entry; only its used EAX result is asserted, not an unconditional EDX:EAX
contract for all internal fast paths.

| IDs | Float read | Integer read | Writable destination |
| --- | --- | --- | --- |
| 10000..10003 | Integer cells +3FC/+400/+404/+408 | Same integer cells | Integer only |
| 10004..10007 | Float cells +40C/+410/+414/+418 | Truncated float cells | Float only |
| 10008..10009 | Integer cells +41C/+420 | Same integer cells | Integer only |
| 10010 | Signed random range scaled by native float pi | Literal selector | Original operand |
| 10011 | Random unit | Literal selector | Original operand |
| 10012 | Signed random unit | Literal selector | Original operand |
| 10013..10015 | VM position +424/+428/+42C | Literal selector | Float only |
| 10016..10018 | MainRuntime +434/+438/+43C | Literal selector | Original operand |
| 10019..10021 | MainRuntime +458/+45C/+460 | Literal selector | Original operand |
| 10022 | Unsigned random 32-bit word | Same word interpreted as signed int | Original operand |
| 10023..10025 | VM rotation +24/+28/+2C | Literal selector | Float only |

Unmatched reads retain the literal input. Every unmatched destination returns
the exact original operand pointer, including gaps within the guarded selector
ranges. It may point directly into writable script operands. It is not replaced
by NULL, a local copy, a global pointer or a newly allocated cell. These
interfaces are distinct from the generic secondary script engine.

VM flags2 +480 bit 0 selects the primary RNG at `004CE560` when set, or the
existing secondary `g_TextRandomState` at `004CE568` otherwise. Other flags do
not change selection. R02 A gives the primary state its own extern declaration,
`g_PrimaryRandomState`; no duplicate or merged state is defined. Both readers
use the exact RNG/math providers. Destinations and literal arms consume no RNG.
MainRuntime values are aliases in the existing `g_MainRuntime` object rooted at
`004CE8E8`, bound with the actual member addends. They are not six new globals.

## Return precision and natural source

The real-CRT test with integer 16777217 exposed an incorrect assumption about
the float reader's return. Its native integer arms FILD the complete integer
and return it in ST0 without first narrowing to a 32-bit float. The unsigned
random-word arm likewise retains all 32 integer bits. Caller storage to float
is a distinct rounding operation. The maintained declaration therefore returns
double while accepting the original float selector. This is a supported source
prototype hypothesis for the actual ST0 precision, not an original symbol/type
claim or a register-forcing ABI declaration.

Float cells and literal inputs promote their existing float values. The source
assigns each random unit/range result to the float parameter before promotion.
Both the initial float-returning and revised double-returning candidates are
544 instead of 568 bytes: their three native post-call FSTP/FLD pairs are absent.
The reviewed native RNG providers already return rounded float results, so this
remaining caller-store question is code generation in the actual provider/TU
context, rather than a reason to narrow integer returns or invent volatile
stores. The double declaration retains the supported precision contract, but
does not close that 24-byte frontier by itself.

One bounded primary-TU `/fp:strict` experiment, with ordinary provider profiles,
emitted an 868-byte float reader while leaving the three other sizes unchanged.
It does not reproduce the native rounding placement and is not an adopted
profile. No broad flag sweep, volatile precision storage, dummy arguments or
padding was added to maintained source. The test separately materializes the
returned value as float to distinguish caller narrowing from the unrounded
integer return. The next discriminating context is the actual VM in R02 B.

## Ownership and validation

Every complete extent includes its private jump table, byte map and alignment.
The integer reader owns a 12-entry table and 23-byte map; the float destination
owns an 11-entry table and 22-byte map. Integer destination owns ten table
entries, and the float reader owns all 26 entries. Fixed local destinations,
map bounds and fallback entries are retained, not merely normalized away.

| Selected unit | Candidate/native bytes | Result |
| --- | --- | --- |
| read-animation-int-argument | 211/211 | Exact; all 21 fields |
| animation-float-destination | 162/162 | Exact; all 14 fields |
| animation-int-destination | 104/104 | Exact; all 11 fields |
| read-animation-float-argument | 544/568 | Frontier; full candidate decode covers 48 fields |

The three exact owners pass complete primary PE/MAP/PDB-bound zero-difference
replay, including all table/map bytes and fixed local destinations. The float
reader's complete-size mismatch is rejected before exact replay; no partial
extent or masked diagnostic receives exact credit.

All four selected units use one cold VC9 RTM `/O2 /Ob1 /Gy /MT /EHsc /GL`
producer with actual `Random.cpp` and `AnimationRandom.cpp` plus the independent
probe. Each owner must have a complete primary-source PDB contribution. The
native manifests cover 48/21/14/11 decoded fields respectively, including all
local table/map addresses and entries, CRT tails, RNG providers and globals.
No address-anchor diagnostic executable is run.

The separate real-CRT driver exercises routing and writable operand behavior,
integer-to-float precision, truncated references, VM position/rotation writes,
read-only global aliases, selector gaps, both RNG states and nonconsuming
fallbacks. It uses real RNG/math sources and synthetic input state, without a
replacement interpreter or random-service fixture. It is a source protocol
check, not original/reconstructed game equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit read-animation-float-argument --unit read-animation-int-argument --unit animation-float-destination --unit animation-int-destination
scripts/repo-python scripts/compare-linked-function.py --unit read-animation-float-argument
scripts/repo-python scripts/compare-linked-function.py --unit read-animation-int-argument
scripts/repo-python scripts/compare-linked-function.py --unit animation-float-destination
scripts/repo-python scripts/compare-linked-function.py --unit animation-int-destination
scripts/repo-python scripts/test-animation-vm-arguments.py
```

R02 A passes its source dependency gate; three owners pass exact acceptance and
the float reader remains an explicit frontier. R02 B is next: implement the
entire `00455630..004588EF` VM and compare all 12,992 bytes, all dispatch arms, its table and every linked field. Preserve the
existing selected helper contexts while adding the actual VM context. R01 B/C
frontiers have explicit revisit obligations there and in R03/R09; partial
interpreter opcode coverage cannot pass its source dependency gate.

R02 B's [actual VM context](ANIMATION_VM_EXECUTION.md#actual-helper-caller-context-replays)
cold-replays the float reader as a complete primary owner. It remains 544/568
with all 48 candidate fields decoded and fails the strict complete-size gate.
The independent three exact helper producers are unchanged. Returned ST0
precision does not prove the original nominal float/double declaration; real
production declaration/TU convergence remains open in R09.
