# Secondary integer counter operations

The arithmetic and two setters borrow natural TH11 source, with independent
TH12 native review. Two adjacent prefix query/reset bodies are also maintained.
The shared source view describes observed offsets and operations; the original
nominal class, full enclosing allocation and authorship remain unknown.

| TH12 entry | Complete bytes | Operation | Canonical producer |
| --- | ---: | --- | --- |
| `00411FD0` | 13 | SetSecondaryCounterScaled | Linked PE |
| `00411FE0` | 16 | SetSecondaryCounterFlag | Linked PE |
| `00412050` | 61 | SubtractSecondaryCounter | Linked PE |
| `00412090` | 8 | IsSecondaryCounterPositive | Normal COFF |
| `004120A0` | 15 | ResetSecondaryCounterValues | Linked PE |

All five complete owners are exact. Four were initial inventory gaps. Explicit
read-only Ghidra spans decode every instruction, check adjacent bytes and report
no external interior references. The existing subtraction boundary, local CFG
and actual call at `00413E9A` inside the actor state updater were independently
reviewed. The flag setter ends at `00411FEF` immediately before the next small
entry; no nonexistent alignment bytes are included or required.

## Physical prefix and arithmetic

The reviewed prefix has value +0, opaque words +4/+8, scaled value +C, baseline
+10 and flags +14. The view does not establish the size or ownership of an
enclosing actor. The nearby generic getters/setters remain separate unreviewed
entries; proximity alone does not classify them as this original class.

Subtract checks only flags bit zero. With that bit clear, it subtracts amount
from value and returns value. With the bit set, it subtracts amount from scaled
and calculates:

```text
base7 = wrap32(baseline * 7)
delta = signed32(wrap32(scaled - base7))
value = signed32(wrap32(trunc_toward_zero(delta / 7) + baseline))
```

All multiplication, subtraction and final addition retain Win32 modulo-2^32
behavior through explicit unsigned intermediates. The division is signed and
truncates toward zero, including negative remainders. There is no saturation,
minimum-value clamp, extra guard or floating-point rounding policy. The native
multiply-high signed-division sequence is compiler output from ordinary `/ 7`,
not assembly or copied instruction data.

SetScaled stores wrapped seven-times-amount at +C without changing value or
baseline. SetFlag replaces only flags bit zero with the input's low bit: input
two clears it, rather than being normalized to C++ true. Other flag bits survive.

IsPositive returns the full integer 0/1 for signed value greater than zero.
ResetValues clears flag bit one, then stores zero to +0, +4 and +8 in that order.
It preserves scaled, baseline and all other flag bits, and is not treated as a
complete constructor. A chained assignment produced the same 15-byte extent but
six differences in store order; three ordinary source assignments recover the
native order without byte patches or inert operations.

## Compiler and acceptance scope

The linked producer uses dynamic independent kind, counter and amount inputs.
Natural member functions expose the native private conventions: subtraction
uses ECX receiver/EAX amount; scaling EDX receiver/EAX amount; the flag setter
uses EAX receiver with its actual stack input; reset uses EAX receiver. No
fastcall replacement or extra register-forcing arguments are declared.

Cold pinned VC9 /GL acceptance binds each complete primary-source contribution
to PE/MAP/PDB and current source/header/tool/producer receipts. These four owners
contain zero address fields; complete bytes and ownership remain mandatory.
The positive query separately passes complete normal-COFF comparison with zero
relocations. No Oracle implementation or canonical guard changed. Current
private review and cold reports are under `.analysis/secondary-counter/`.

## Source examples

```bash
scripts/repo-python scripts/test-secondary-counter.py
```

The maintained counter source links with the pinned VC9 i386 compiler and real
CRT, without game inputs or address anchors. Bounded examples check plain
subtraction, low-bit replacement, negative remainders, negative baseline, wrapped
INT_MIN/INT_MAX arithmetic, signed positivity and reset field preservation.
The arithmetic expectations are fixed observable values, not calls to a second
copy of the source formula. Full actor integration, original/reconstructed game
runtime equivalence and portability remain open.
