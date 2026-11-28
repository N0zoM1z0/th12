# Secondary retained effects and ending controller

This package follows the concrete ending callback into 44AF00 before closing
actor state/creation. Addresses and role names describe the original Japanese
1.00b target; they do not establish original nominal classes or authorship.

## Actual dependency order

44A890/8 calls 44AF00 and returns zero. The complete controller acceptance span
is **1700** bytes through 44B5A3, including its five-entry switch table at 44B590
and two alignment bytes. The analyzer's 1678-byte body ends at 44B58D and omits
those owned bytes; do not shorten acceptance to that hypothesis. Table entries
remain fixed local destinations. Its only observed direct incoming call is the
known callback, even though the analyzer's caller summary omits that gap entry.

The controller captures canonical `g_SessionOwner4534` (4B4534), creates
`UFO_EtBreak2` through 412990 with an 80-byte cleared creation block, queues
positioned sound 6, allocates/binds/publishes script 208/layer 23 through the
actual file at canonical 4B43C8+4DEBDC, then calls **40FBE0 ten times with type 1**
and translated XYZ. It subsequently creates item types 16/17/18 according to
the two counters and handles modes -1/0/1/2/3. Real state/creator recursion,
descriptor callbacks and item/score writes must remain part of that group.

40FBE0/324 is a general retained-effect creator, not another actor constructor.
It captures existing `g_SessionOwner43d4` (4B43D4), indexes 24-byte descriptors
at 4AF160 without a bounds guard and clears the output ID before branching.
Its actual stack contract is **output ID, type, callback input; RET12**, despite
the decompiler's two-argument hypothesis. A nonnegative script creates layer 23
with null factory position/zero flags, looks up the VM, clears the output ID on
missing lookup, invokes the descriptor's genuine fastcall VM/input initializer,
then installs four fields at VM+488/+48C/+490/+494. It still dereferences that
VM after a missing lookup; no invented safe return is allowed.

Script -1 allocates and zeroes a 32-byte node, appends it to the owner+18 list,
constructs the real 16-by-16 `StageScriptMesh` and installs two descriptor fields
at node+18/+1C. Other negative scripts leave the cleared output ID. Preserve
the original allocation/exception cleanup and null-allocation behavior; the
existing real mesh constructor is available, but the creator is not yet sourced.

The seven observed descriptor rows contain these concrete initializer addresses:

| Type | Script | Initializer | Immediate requirement |
| --- | ---: | --- | --- |
| 0 | 77 | 40FD40 | Full callback boundary/source review pending |
| 1 | 0 | 4102B0/310 | Required by all ten ending-controller effects |
| 2 | 0 | 410720/187 | General creator domain remains open |
| 3 | 210 | 469750/1511 | General creator domain remains open |
| 4 | 0 | 46A250/170 | General creator domain remains open |
| 5 | 0 | 4105E0/308 | General creator domain remains open |
| 6 | -1 | 40FD40 | This branch instead appends a mesh node |

Rows also install actual update/draw/release pointers. Several point into current
inventory gaps, including type 1's 4103F0/410590/4105C0/4105D0. Their presence is
a concrete product obligation; neither null hooks nor test callbacks close it.
The seven observed rows do not authorize a new range guard or a claim that all
runtime descriptor writes/configuration inputs are known.

## List append source checkpoint

4109F0/50 is the real tail append used by the creator's mesh branch and 424240.
Target-attested read-only review accounts for all 17 linear instructions, three
direct incoming calls, no callees/interior entries and following INT3 padding.
It walks the next link to the last node, performs the ordinary insert-after
sequence and retains the incoming node's next link when the tail has no next.
It neither clears that link nor rejects self-insertion. The native head input
is EAX and node is EDX; original nominal type/TU organization remain unknown.

`SecondaryEffectList.cpp` supplies that full behavior with a checked 32-byte
record view. The first cold VC9 `/GL` context produces a complete 38-byte primary
PE/MAP/PDB contribution, with a current receipt and exhaustive zero linked fields.
The strict native 50-byte size check rejects it. Native next-field address cursor,
loop alignment and node EDX versus candidate ECX remain open; no fake calling
convention, inert padding or exact credit is introduced. Real-CRT traversal,
incoming-next retention, byte-for-byte surrounding storage and self-insertion
examples pass.

```bash
scripts/repo-python scripts/build-match-unit.py --unit append-secondary-effect-node
scripts/repo-python scripts/compare-linked-function.py --unit append-secondary-effect-node
scripts/repo-python scripts/test-secondary-effect-list.py
```

The comparison is an expected complete-size rejection. Completed list families
are removed after checkpointing; the pending controller/callback review remains
private until its useful findings and source are retained. Next supply the real
type 1 initializer and its installed callbacks before the joined creator and
state/creator/ending execution gate.
