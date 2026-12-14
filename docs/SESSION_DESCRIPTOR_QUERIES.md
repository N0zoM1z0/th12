# Independent session descriptor queries

Three previously unlisted complete straight-line owners have adjacent INT3
boundaries. The mapped executable relative call/jump and whole-image absolute
reference scans found no entry/interior candidates. Original standalone
callers, nominal declarations and provenance remain unverified; no speculative
dispatch attachment is made.

| Native entry | Operation | Complete candidate/native | Fields |
| --- | --- | --- | --- |
| 00409440 | Read live distortion index at +78h | 9/9 exact | 1 |
| 00409450 | Read the selected emission descriptor script | 13/13 exact | 1 |
| 00409460 | Read the selected emission descriptor extent | 13/13 exact | 1 |

The two descriptor functions use the already established D0h row stride;
the extent is the float at +C4h of SessionActorEmissionDescriptor. The
comparison context recovers EAX index input, and the script/extent returns
in EAX/ST0 respectively. All three pinned VC9 cold primary PE/MAP/PDB
contributions replay every byte and their sole real global field. The
extent relocation binds the same descriptor array with addend C4h.

The real VC9 CRT fixture switches between two live gate owners and four
descriptor rows, checks signed script/index values and floating-point
payloads (negative zero, negative value and quiet NaN), and checks full
owner/table preservation. This is source behavior evidence, not original
game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit get-session-distortion-index --unit get-session-emission-script --unit get-session-emission-extent
scripts/repo-python scripts/compare-linked-function.py --unit get-session-emission-extent
scripts/repo-python scripts/test-session-descriptor-queries.py
```
