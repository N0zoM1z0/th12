# Actor instruction dispatcher and argument services

The actual virtual adapter 4154C0 is supplied by the
[global/adapter package](ACTOR_GLOBALS.md). Its destination, the state instruction
owner at **4154D0/17,740**, remains declaration-only. The following dependency
packages prepare that complete owner. No code prefix, guessed opcode, substitute
dispatcher or fixture virtual implementation closes it.

## Complete native dispatch register

The main dispatch sign-extends the instruction's 16-bit opcode, subtracts 256
and accepts the unsigned range 0..355: actual opcodes **256..611**. The 356-byte
map at 419890 selects one of 143 destinations from the 572-byte table at 419654.
Compact index 142 is the common default. A private decompiler switch on those
compact indices is not a switch on actual ECL opcode values.

Two other indexed jumps use five-entry difficulty tables at 4199F4 and 419A08,
both guarded by unsigned difficulty <=4. The complete owned data comprise 572
main table bytes, 356 map bytes and these two 20-byte tables: 968 bytes total.
Their destinations are actual instruction starts within the owner.

Independent recursive CFG traversal from the real entry and all three tables
covers 4,263 instructions and 16,758 code bytes without unresolved branches or
overlapping decoded instructions. The contiguous entry-through-RET span is
**16,769 bytes**, including eleven unreachable alignment bytes at 41795D (3)
and 4188A8 (8, including its unreachable short jump). Three final alignment bytes
precede the tables, completing the existing reviewed 14-byte alignment total.
Taking a 16,758-byte prefix would truncate the real cookie check and epilogue.
Keep the complete **17,740-byte owner** for every native comparison.

The full code register identifies **74 distinct direct call targets at 486
sites**, including the compiler cookie check. Main instruction/table boundaries
remain the existing reviewed ones, and original authorship stays indeterminate.
The private decompiler hypothesis has unnormalized-switch and ABI warnings;
native bounded maps, field accesses and calls govern source reconstruction.

## Six actual argument bridges

`SecondaryActorArguments.cpp` now supplies six natural state members over the
existing owner at state+174C and its current VM. These account for 205 direct
call sites in the instruction owner. Their lower generic argument/reference/
destination services already have maintained source and are reused.

| Native entry | Bytes | Actual service | Cold complete result |
| --- | ---: | --- | --- |
| 41A900 | 16 | Read indexed integer argument | 16 bytes, three register-allocation differences |
| 41A910 | 61 | Integer destination at argument zero | 61 bytes, two exchanged ADD operands |
| 41A950 | 14 | Read indexed float argument | 14 bytes, two temporary-register differences |
| 41A960 | 14 | Indexed float destination | 14 bytes, two temporary-register differences |
| 41A970 | 49 | Resolve supplied integer literal/reference | Exact |
| 41A9B0 | 57 | Resolve supplied float literal/reference | Exact |

The indexed readers delegate to the real generic VM services. Integer destination
returns null when reference bit zero is clear, forms a frame-relative address
for a nonnegative reference, and otherwise dispatches actual global pointer slot
+8. Its stack subobject and wrapping 32-bit offset are explicit. No range or
null-owner guard is added. The float destination delegates to the real indexed
generic service rather than treating floats as raw integers.

The supplied-value resolvers use the instruction's 16-bit reference mask and
the original hardware-masked i386 shift count. Clear bits retain the supplied
literal. Set bits call the real integer/float reference owner. Integer resolution
naturally retains ECX state, EAX value, one stack index and RET4, including its
stack-slot rewrite before tail-jumping to 468F70. Float resolution naturally
retains EAX state, stack index/value and RET8, with the final float store/reload
after either branch before returning ST0. Its actual callee is 468FE0.

The float conditional result matters. Initializing a separate result from value
before the mask check produced an extra entry store and a 70-byte owner. Assigning
the parameter in the conditional branch produced 57 bytes but skipped the common
float store on the clear-mask path. A natural conditional result reproduces the
full 57-byte native owner without padding, volatile temporaries, register
annotations or manufactured returns.

All six retained primary PE/MAP/PDB contributions have complete decoding and
current cold producer receipts. Each has its sole canonical generic-service
field, except integer destination, whose virtual call has no link-resolved field.
The two accepted units replay every byte and their sole REL32 with zero
differences after boundary/origin review. The other four explicitly retain
their full 3/2/2/2-byte mismatches. Equal sizes grant no exact credit and fixed
call/branch destinations remain enforced.

Whole-file raw pointer review finds no exterior interior reference for the six
owners. Full raw text scanning finds two possible opcode starts at 41A8E1 and
41A8F2, inside the actual CMP at 41A8E0 and MOV at 41A8F1 in the already supplied
threshold selector. Neither is a decoded control instruction. The two exact
resolver scopes have no raw exterior interior candidate. Existing reviewed
boundaries and indeterminate origins are unchanged.

## Bounded real-CRT checks

```bash
scripts/repo-python scripts/test-actor-arguments.py
```

The fixture links the actual six bridges, generic value services and VC9 real
CRT. Prepared physical actor/current-VM/instruction/stack storage exercises
immediate values, relative cells, actual destination write/readback, typed integer/
float pops, signed truncation, zero-mask behavior, signed zero, index-32 hardware
masking, and reloading a changed current VM. No actor constructor, virtual
substitute, address anchor or owned dispatcher replacement is linked or invoked.

Empty typed-pop behavior is deliberately distinct. Indexed integer argument reads
retain the argument-index seed on failure, while supplied integer reference
resolution retains -1. Indexed float reads retain the index's **raw bit pattern**
(index three yields float bits 00000003h); supplied float reference resolution
retains -1.0f. The wrapper must not normalize these to a shared zero/default.
All bounded examples pass. Global virtual branches require the genuine concrete
owner and remain part of the later dispatcher/runtime gate; these examples do
not substitute base defaults to execute them.

```bash
scripts/repo-python scripts/build-match-unit.py --unit secondary-actor-argument-read-int --unit secondary-actor-argument-int-destination --unit secondary-actor-argument-read-float --unit secondary-actor-argument-float-destination --unit secondary-actor-argument-resolve-int --unit secondary-actor-argument-resolve-float
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-argument-resolve-int
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-argument-resolve-float
```

## Remaining dependency order

Continue through actual service groups before supplying the complete dispatcher:

1. Inspect and supply the direct state/record setup helpers at 41C300, 41C320,
   41C350, 41C550, 41C580, 41C5E0 and 41C6A0, reusing the established timer/tween
   sources where native fields support it. Their exact roles require review.
2. Group the master/selected-actor helpers at 412500, 412530, 4126F0, 412720,
   4127B0, 4128E0, 412900, 412960 and 41A680 into bounded packages after tracing
   their real callers and storage. Do not infer ownership from adjacency alone.
3. Close the selected animation/projection services, then actual drop/session/
   projectile services exposed by this same register. In particular **412100/52
   is a drop convenience wrapper**, calling the actual item factory and drop
   distributor; it is not the existing counter reset at 4120A0. The real 40B5E0
   consumer and its 40A250 factory now belong to this dependency chain.
4. Reconstruct all main/difficulty opcode groups in the complete 4154D0 owner,
   retain its allocation/EH/cookie protocols, then compare the complete extent
   and execute the real constructor/script/controller cycle when its dependencies
   are supplied. Revisit bridge private-register frontiers in that genuine caller.

This refines the active R04 C/R06 dependency package without opening unrelated
adjacent functions. Source gates, exact acceptance, complete native product and
original-game runtime remain separate. Completed selected bridge comparison/test
families are removed; only pending dispatcher-map/callee hypotheses remain private.
