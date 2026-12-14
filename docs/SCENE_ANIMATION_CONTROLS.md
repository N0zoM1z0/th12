# Independent scene animation scale and instruction controls

Three previously unlisted native functions have natural C++ owners on the
reviewed SceneAnimationVmView layout:

| Address | Operation | Complete bytes |
| --- | --- | ---: |
| 004063E0 | Set Y scale and OR transform dirty bit 8 | 17 |
| 00406400 | Set X scale and OR transform dirty bit 8 | 17 |
| 00406430 | Test non-null instruction pointer | 12 |

The two setters retain EAX receiver, stacked float and RET4. The predicate
retains ECX receiver and returns a normalized integer. The scale dirty bit
is consumed by the existing world animation drawing owner; the instruction
field at +3F0 is independently populated by script binding. The three complete
INT3-bounded extents have no external E8/E9 entry/interior candidate. A single
unaligned raw .rdata value for 00406400 crosses adjacent float words and is
not established as a reference. No original standalone callers or nominal
declarations are established; origin remains indeterminate.

The selected pinned VC9 cold producer retains all three complete primary
PE/MAP/PDB contributions; strict comparison gives zero linked fields and
zero differing bytes for each. The real CRT fixture tests zero and negative
zero, negative and positive scales, five flag patterns, both instruction
states, and all adjacent VM bytes. This is owned-source evidence, not
original-game runtime equivalence.
