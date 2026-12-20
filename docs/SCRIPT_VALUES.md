# Script arguments, references and destinations

Six complete TH12 accessors now have independently reviewed natural source,
using TH11's typed-stack and argument-reading forms. Integer/float reference
readers and the float destination pass complete native comparison. Three
related owners retain specific whole-owner compiler frontiers. Names describe
recovered roles; original classes, authorship and production TU partition remain
indeterminate.

| TH12 entry | Full extent | Source operation | Canonical status |
| --- | ---: | --- | --- |
| `00468E20` | 146 | ReadSecondaryIntArgument | 146 bytes, two encoding differences |
| `00468EC0` | 175 | ReadSecondaryFloatArgument | 179-byte candidate |
| `00468F70` | 100 | ReadSecondaryIntReference | Exact |
| `00468FE0` | 145 | ReadSecondaryFloatReference | Exact |
| `00469080` | 48 | SecondaryIntDestination | 48 bytes, two differences |
| `004690B0` | 89 | SecondaryFloatDestination | Exact |

## Physical instruction and global interface

An instruction header occupies sixteen bytes. The reviewed accessors read its
16-bit reference mask at +8 and four-byte argument cells at +10h + index*4.
VM +4 selects the current instruction; its embedded stack begins at +8, frame
is at VM +100C and owner is at VM +1014. Existing program/manager views
are not replaced with an unreviewed interpreter or production object graph.

An unmarked argument is returned directly. A marked integer argument supplies
a signed byte offset/reference; a marked float argument supplies its float
representation. The native mask calculation uses a variable CL shift against
the zero-extended 16-bit reference mask. The maintained expression is the
borrowed `1u << index` under pinned Windows i386, without an invented argument
bounds check. Defined portable behavior for invalid shift counts is not claimed.

Global reads dispatch through the owner's native virtual slots: integer read
+4, integer pointer +8, float read +C and float pointer +10. Their receiver uses
ordinary thiscall, with one signed reference argument on the stack. The source
interface is declaration-only; slot zero is reserved and never invoked by this
group. This group introduces no fabricated private register declarations,
manager allocations or original global storage. Later
[manager lifetime review](MANAGER_LIFETIME.md) reconstructs the actual zero-return
base defaults independently; they do not supply concrete game-global overrides.
Concrete game-global implementations remain open. The bounded tests supply
an explicitly synthetic polymorphic receiver with the same ordinary VC9 slots.

## Reference and destination semantics

A nonnegative integer reference reads at stack payload + frame + reference.
Float references use the same byte-addressed stack after the native signed
float-to-integer conversion. Fractions truncate through `__ftol2_sse`; there is
no word-index multiplication or new alignment check. Negative reference -1
requests a typed pop; other negative values dispatch to the appropriate global
reader, after conversion for floats. Comparisons preserve the native x87
ordered/unordered branches; the floating -1 literal is bound to 004A3DA8.

Typed pops use the reviewed four-byte value/four-byte tag representation.
Stored float requested as integer converts; stored integer requested as float
converts; other tags retain bits. Only the first top-4 check exists. A failed
standalone reference pop preserves its incoming -1 value. A failed argument pop
preserves the argument-index word: the integer reader returns that index, while
the float reader returns the float interpretation of its bits. The source makes
that seed explicit and does not substitute numeric floating zero or -1.

An integer destination uses argument zero and requires reference-mask bit zero.
A float destination uses its supplied index and matching mask bit. Unmarked
arguments return null. Nonnegative references return stack addresses; every
negative destination reference, including -1, calls the corresponding global
pointer slot. Destination -1 does not pop. The real actor forwarding wrapper
at 0041A960 tail-calls the float destination with VM in EDX and index in ECX.
The reference readers have separate actor forwarding paths at 0041A970 and
0041A9B0 as well as interpreter callers; these roles are not assigned from
similar byte patterns alone.

## Source form and compiler evidence

The stack's natural RelativeAddress member retains its frame-relative byte
address calculation. Using it for integer reference and float destination
recovers their native address and receiver lifetimes across conversion calls.
The float argument/destination source keeps a pointer to the actual parameter
cell instead of eagerly fetching and spilling a float before testing its mask.
The float -1 pop arm precedes global dispatch. This restores the 145-byte
float reference's complete branch layout and exhaustive field positions.

All six boundaries, complete CFGs, neighboring padding, callers and dynamic
virtual operations were reviewed against the attested native image. No external
interior entry or hidden table slice was found. The integer reference's final
indirect JMP is its actual virtual tail call, not a local branch or new owner.
Exact acceptance replays the integer reader's one conversion field, the float
reader's two conversion fields and minus-one field, and the float destination's
two conversion fields. Pinned cold VC9 `/GL`, PE/MAP/PDB primary-source ownership,
current inputs/tool receipts, exhaustive fields and every native byte agree.
No Oracle implementation changed.

The integer argument now has only two residual bytes in its second pop-cursor
update: native emits `add esi,-4`, while the candidate emits `sub esi,4`. The
operations have identical signed cursor semantics, but the canonical byte
comparison still rejects them. A dedicated natural C++ integer-argument pop
helper isolates this cursor form; its first decrement retains a signed local,
while the second uses unsigned modulo addition before converting the byte
cursor back to the stack's signed field. The shared generic typed-pop path
remains unchanged, preserving the independently exact integer-reference
owner. The full integer-argument extent remains 146 bytes. The float argument
keeps an explicit index seed
in a moved local and produces 179 versus 175 bytes; the candidate parameter-cell
pointer also uses a different register. The integer destination's two differences
exchange its final base/offset ADD order. Neither matching size nor semantic
source earns exact credit for these three frontiers. No slices, padding or
linkage waivers are used.

Private attested reviews, caller slices, CFGs, compiler diagnostics and complete
canonical reports are under `.analysis/script-values/`. All affected historical
script owners are explicitly replayed cold after the shared header refinement.

## Bounded owned-source examples

```bash
scripts/repo-python scripts/test-script-values.py
```

The test links the maintained sources with pinned VC9 i386 and the actual CRT,
then runs in TH12's separate runtime prefix. It checks immediate versus marked
arguments, frame-relative offsets, fractional float offsets, both typed-pop
conversion directions, empty-pop seed preservation, all four global slots,
negative-reference conversion, null destinations and -1 pointer dispatch without
popping. Fixtures contain synthetic instructions, stacks and a polymorphic
global receiver. No original game input or diagnostic address anchor is run.
These source examples supplement codegen acceptance; original-game dual-runtime
validation, malformed-stack safety and portability remain open.


### December 11: integer destination address-order trials

The pending 00469080 experiment was completed rather than left in the
worktree. Explicit unsigned frame/reference addition, chained byte-pointer
addition and addition of the integer-converted stack address all produced
the same complete 48-byte contribution. The last variant was cold-built
and strictly compared: differences remain at +26/+28 (decimal), with the
same candidate digest as the previous two variants. Retain the simpler
RelativeAddress member expression. No exact-ledger promotion or source
change is justified by these trials. The variant's receipt is not current
after restoring the baseline; regenerate the selected unit if needed.

### Untracked manager-shaped forwarding entries

The code between the reviewed manager default virtuals includes six
CC-separated forwarding/accessor candidates absent from the inventory.
Each uses a current-VM pointer at receiver `+4`, unlike the dispatcher
actor's extra owner hop at `+174Ch`.

| Entry | Bytes | Observed target/operation |
| --- | ---: | --- |
| `00411CC0` | 10 | INT argument call to `00468E20`; ECX receiver, EAX index |
| `00411CD0` | 55 | Integer destination zero, including its negative-reference virtual path |
| `00411D10` | 8 | Float argument tail jump to `00468EC0`; EAX receiver, ECX index |
| `00411D20` | 8 | Float destination tail jump to `004690B0`; EAX receiver, ECX index |
| `00411D30` | 43 | Int operand mask and conditional tail jump to `00468F70` |
| `00411D60` | 51 | Float operand mask, optional call to `00468FE0` and rounded return |

The preceding 15-byte candidate at `00411CA0` clears the two stack cursor
fields (`+1000h`, `+1004h`) through EAX. Bounded `.text` E8/E9 and raw
absolute-reference scans find no incoming sites to these starts. That is
not proof of reachability, authorship, or complete incoming coverage. The
edges into the shared script value owners are native; a path from the
canonical scheduler or dispatcher to these wrappers has not been found.
Do not invent a runtime edge to force their calling convention into a
selected graph.

### Limit the float argument's index seed to the typed-pop path

Literal, stack-offset and global-reference reads do not use an index seed.
Create the `SecondaryValue` only in the `-1.0f` arm, where a failed typed
pop returns the argument index as a raw float word. The real interpreter
caller then emits the first conversion and the minus-one field at
native offsets **45/65** (previously 49/69). The third field remains at
155 instead of 151: the 179-byte body still materializes the index in
its result home later in the pop arm, instead of using the index already
saved on the native stack. In the retained caller graph the complete
role-bound diagnostic goes from 151 to 89 differing positions. Cold
primary replay reproduces **179/175**, all three fields and 89 differing
positions; strict comparison rejects the extent.

The retained `RunSecondaryScript` body is unchanged at 7,174 bytes:
all non-link bytes and the complete field identities, positions and
local destinations agree across the two provider re-links. The actual actor
dispatcher relink also retains its 17,624-byte extent, 486 calls and
interval deviation 192. Binding the index as the pop output directly
instead pushes it on the stack in the
private ABI, and the byte-copy variant also introduces a copy-back.
The 185-byte failure-only seed variant grows a separate epilogue; the
size-preference control outlines the pop. None is selected.

The interpreter's integer argument provider retains the native extent and
conversion position. Signed, word-sized and byte-cursor controls either
leave the two differing bytes alone or change other operand encodings.
Using the already shared pop did not reproduce the native `add -4`.

The VC9/CRT value and interpreter fixtures pass. Four argument indices
exercise the empty seed word, conversion of an integer not representable
in binary32, negative-zero transfer, and preservation of the lower stack
word. The independent integer and float reference readers and float
destination still compare with zero differences in the refreshed cold
value graph. The actual actor float-argument forwarding wrapper, thread
start, polar pair and actor scheduler also pass their scoped complete
cold replays.
