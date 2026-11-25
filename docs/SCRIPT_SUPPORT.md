# Script thread, lookup and stack helpers

Five complete TH12 helpers transfer from the natural TH11 SecondaryScript
implementations through a small dynamic producer. Every complete owner passes
cold VC9 `/GL` canonical comparison. The names describe recovered roles;
original declarations, authorship and production TU partition remain unknown.
Later [manager review](MANAGER_LIFETIME.md) binds that base class's native RTTI
name to SptInf and supplies its independently reviewed virtual lifetime.

| TH12 entry | Complete extent | Source owner |
| --- | ---: | --- |
| `0x004691B0` | 36 | `FindSecondaryThread` |
| `0x004691E0` | 31 | `StopSecondaryThreads` |
| `0x004694F0` | 126 | `FindSecondarySubroutine` |
| `0x004696C0` | 64 | `BeginSecondaryStackFrame` |
| `0x00469700` | 41 | `EndSecondaryStackFrame` |

## Physical fields and native behavior

The thread list is rooted at manager +1030. Each 12-byte node contains VM +0,
next +4 and previous +8. Lookup begins at the root node and compares VM +1010
with the requested ID. Stop begins at the root's next node and clears each VM's
instruction pointer at +4; it neither clears the root VM nor deletes nodes.
The reviewed native caller at `00467170` uses lookup at four distinct sites
and invokes stop separately. Lookup's complete 36-byte extent includes seven
alignment bytes omitted from the analyzer's discontiguous instruction ranges.

Subroutine lookup reads a signed count at program +8 and the table pointer at
+8C. Table entries contain name +0 and body +4, stride eight. It binary-searches
with case-sensitive strcmp and returns body +16 on equality, otherwise null.
The native compiler inlines strcmp into this owner. The entry has callers in
the manager/program setup paths as well as script execution; it is not assigned
from byte shape alone.

The stack has a 4096-byte payload, signed top +1000 and frame +1004. Frame entry
adds the requested byte count to top with native 32-bit wrapping arithmetic,
rejects a result >=4096, updates top, conditionally pushes the previous frame,
then sets frame to the saved original top. The raw push separately requires
top +4 <4096. Consequently a successful frame entry can skip saving the old
frame near capacity; the reconstructed source preserves that behavior and does
not add a new negative-size check.

Frame exit saves the current frame, conditionally restores an old frame value
from top -4 when that signed position is nonnegative, and always sets top to
the saved current frame. It returns zero even when the conditional pop is
skipped. Both frame operations are called from `00467170`.

`SecondaryScriptCore.hpp` checks the reviewed physical offsets at compile time.
Subsequent [thread and typed-value review](SCRIPT_THREAD_LIFETIME.md) establishes
the VM/manager allocation extents and the VM's embedded stack, and refines those
physical views. Later [SCPT program review](SCRIPT_PROGRAM.md) establishes the
program's base allocation, file table and virtual lifecycle. No TH11 interpreter virtual
method placeholders are imported. These stack operations continue to accept
their own independent stack pointer.

## Compiler and acceptance evidence

The producer takes independent manager, program, stack, name, value and operation
inputs. Its ordinary calls recover native EAX receivers, ECX IDs/frame sizes,
and the subroutine lookup's stack filename with RET4. The source uses normal
typed C++ signatures; no extra ABI argument or explicit register code is needed.

All five owners have no external linked fields. The comparator still decodes
and checks that absence, preserving every local branch destination and internal
alignment byte. Acceptance requires full primary-source public PDB contributions,
PE/MAP/PDB identity and current source/header/tool/producer receipts, followed by
zero differences over each complete target extent. Full flow, incoming references
and neighbors were reviewed with no external interior entries. No Oracle code
was changed. Private reviews, cold build logs and canonical reports are under
`.analysis/script-support/`.

Thread release/reset and typed pop now have separate whole-owner acceptance;
typed push remains a 70/71-byte frontier. The remaining interpreter, wider manager
lifecycle and full program loading graph remain open. These compile-only images
are not a runnable game or runtime script validation.

Subsequent [argument/reference review](SCRIPT_VALUES.md) adds the declaration-only
global-access interface and instruction view, plus complete integer/float
reference and float-destination acceptance. No game-global virtual body is
imported. Separate bounded VC9/CRT examples exercise actual maintained accessors
with a synthetic polymorphic receiver.
