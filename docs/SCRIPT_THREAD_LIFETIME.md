# Script thread lifetime and typed stack values

Natural TH11 thread-list and stack-value source supplies four independently
reviewed TH12 owners. Release, reset and pop reproduce their complete native
owners. Push remains a complete semantic source frontier. Original names,
authorship and production translation-unit organization remain indeterminate.

| TH12 entry | Complete extent | Source operation | Canonical status |
| --- | ---: | --- | --- |
| `00411DF0` | 45 | ReleaseSecondaryAuxiliaryThreads | Exact |
| `00411E40` | 64 | ResetSecondaryMainThread | Exact |
| `00469610` | 71 | PushSecondaryValue | Frontier: 70-byte candidate |
| `00469660` | 83 | PopSecondaryValue | Exact |

## Thread ownership and reset order

A manager's root node is embedded at +1030; its VM is embedded at +8. Twelve-byte
auxiliary nodes hold VM +0, next +4 and previous +8. Release starts at the root's
next pointer, retains the next node before deletion, deletes the VM and then the
node, and follows the retained pointer. It does not free the embedded main VM,
clear root links, unlink individual nodes or inspect previous pointers. Native
operator delete is `0046CA4F`; both complete call fields are replayed. The four-byte
identity LEA before the loop remains part of the 45-byte owner.

Reset clears only bit zero of main flags, stores floating zero to main time,
clears its instruction, binds owner to the manager, assigns ID -1, clears the
word at VM +1018, and makes both current and root VM point at main. Root next and
previous become null. It preserves stack contents/top/frame, difficulty, other
flag bits, the program pointer and vtable. It does not delete auxiliary objects.
The real actor update at `00413840` invokes release then reset at `00413EC3` /
`00413ECE` and again at `00413F99` / `00413FA4`. Reset alone would lose live
auxiliary links; release alone leaves dangling root links. No new cleanup policy
is inserted into either recovered owner.

The physical VM extent is 1024h; manager extent is 103Ch. Independent allocations
at `00469113` and `00469571`, together with the field accesses, establish these
sizes. VM stack begins at +8, ID at +1010, owner at +1014, difficulty at +101C and
flags at +1020. Manager main begins at +8, program at +102C and root at +1030.
Compile-time layout checks accompany the physical views. Later
[manager lifetime review](MANAGER_LIFETIME.md) replaces the initial raw vtable
field with the independently reviewed real virtual class. This thread group
does not itself import unreviewed virtual-method bodies or constructors.

The later [SCPT program group](SCRIPT_PROGRAM.md) independently establishes the
1098h base program allocation and supplies its reviewed constructor, destructor
and installation source. Subsequent manager review adds the observed partial
construction and destruction contract; the full interpreter remains open.

## Stack value representation

The stack has 4096 payload bytes, signed top at +1000 and frame at +1004.
Push first checks signed wrapping top+4 against 4096. A nonzero type writes one
tag byte and advances top by four; zero type skips that slot. It then copies one
DWORD value and advances top by four. There is no second capacity check for the
tag-plus-value case, no negative-position check and no invented alignment rule.
The native interpreter at `00467170` passes dynamic values and actual `i`/`f`
tags; the integer push at `0046746E` passes stack = VM+8 in EAX, tag in DL and
one stack value-pointer argument, followed by RET4.

Pop checks only whether signed top-4 is negative; failure returns -1 without
writing output or changing top. On success it removes a DWORD and writes its
bits to output. Requested type zero returns the raw word without removing a
tag. Otherwise it removes another four bytes and reads that slot's first byte.
Stored `i` requested as `f` converts signed integer to float. Stored `f` requested
as `i` converts through native `__ftol2_sse` at `004931E0`, including its native
rounding behavior. Other combinations preserve copied bits. No second underflow
check, tag validation or range conversion policy is added.

Pop's native input contract is EAX stack, DL requested type, ESI output, with
RET. A conventional three-argument stdcall declaration recovers that private
contract through the pinned producer; no explicit registers or fake arguments
are used. This 83-byte physical owner was missing from the initial inventory.
The attested read-only span decodes every byte, closes every local branch at a
valid instruction boundary, has no external interior references, and ends in
RET followed by thirteen CC bytes before frame entry. No original entry
references or direct E8 callers were found, so its role is established by its
complete operations, not by a claimed runtime call site or borrowed address.
Its only external field is the reviewed float-to-integer conversion call.

## Comparison and bounded execution

All four boundaries have complete native CFG, neighboring padding and reference
review. Origins remain unknown/indeterminate independently of codegen success.
Cold pinned VC9 `/GL` PE/MAP/PDB primary-source ownership, exhaustive decoded
fields, current source/header/tool/producer receipts and every native byte agree
for the three exact owners. Push's candidate folds the destination addition
into an indexed store, whereas native first adds stack base to the destination
then stores through it. The whole-owner size guard rejects 70 versus 71 bytes.
Explicit union assignment and a volatile destination DWORD both retain the
70-byte contribution with its first difference at `+0x37`. Capturing the
value bits in a separate local before computing the destination also stays
70 bytes but diverges at `+0x2C`. The independent recipe recovers the native
EAX/DL/stack ABI; the all-typed interpreter graph still stacks the tag. Keep
the ordinary memcpy expression. No size waiver, sliced comparison or padding
is used.

The five previously exact script lookup/stop/frame helpers passed explicit cold
regression after refining the shared physical header. New private reviews,
native CFGs, caller slices, compiler logs and canonical reports are under
`.analysis/script-lifecycle/`.

```bash
scripts/repo-python scripts/test-script-helpers.py
```

This bounded test builds the actual maintained sources with VC9 i386 and the
real CRT, then runs in TH12's own runtime prefix. Synthetic examples cover empty
pop, raw/typed values, both conversion directions, unknown tags, capacity
rejection, exact-end writes, frame save/restore and the near-capacity skipped
frame save. Thread examples check selective reset, root/auxiliary lookup,
stop-before-release, release-then-reset and an empty release. These are owned
source examples, not original-game dual-runtime equivalence or malformed-stack
safety. Address-anchor comparison images are never executed.

The selected scheduler graph now also retains the existing variable-tag
stack probe. All 32 actual interpreter push calls recover the native DL
tag and stack-pointer argument contract; the 70-byte push owner remains
nonexact. The real CRT stack fixture covers tag-before-source and
live-top-before-source aliasing as well. See [interpreter context](SCRIPT_INTERPRETER.md#preserve-the-dynamic-typed-stack-calling-context).
