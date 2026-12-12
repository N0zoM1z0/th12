# Session retained-pool lifetime

The complete pool at `4B44F0` contains2664 records at14, with stride9D8.
Factory425B10 proves a666FE4h allocation. Their666FC0-byte product agrees with
the existing session retention clear. The trailing count/cursor words remain
at666FD8/666FE0, with unknown words at666FD4/666FDC. Original nominal identities,
authorship, usable capacity, TU partition and native product linkage remain open.

| Complete owner | Native bytes | Candidate bytes | Linked fields | Result |
| --- | ---: | ---: | ---: | --- |
| Parent constructor425890 | 57 | 57 | 5 | Exact |
| Record constructor4258D0 | 40 | 40 | 2 | Exact with host address-use context |
| Record destructor425900 | 63 | 63 | 2 | Exact |
| Startup425940 | 189 | 189 | 6 | Exact |
| Parent destructor425A00 | 270 | 270 | 24 | Exact |
| Factory425B10 | 198 | 198 | 11 | Exact |
| Global release425C00 | 28 | 28 | 3 | Exact |

Seven target-bound cold primary PE/MAP/PDB owners match with845 bytes and all53
linked fields. The constructor copy425890..4258C8 was absent from the initial
Ghidra inventory. An explicit read-only span review establishes all16 reachable
instructions, returned extent, CC neighbors and zero external interior entries.
It is added independently without changing the analyzer database or refreshing
the maintained historical inventory. All other boundaries and origins were
also reviewed individually against the verified Japanese 1.00b target.

## Record and parent construction

Each record has actual VM members at0/4B4 and timers at988/99C. Construction calls
both VM constructors and clears timer flags998/9AC. Other ranges stay opaque.
The destructor automatically releases the second VM's generated storage92C,
then the first VM's478, clearing both pointers unconditionally after each free.
These are real C++ members, without separate invented buffer ownership.

The parent automatically constructs the whole record array, then clears all
666FE4 bytes, sets flag2 and publishes4B44F0. Thus VM sprite defaults and timer
initialization state are overwritten exactly as in the target. Its inline
header definition preserves native construction inside the198-byte factory
and also produces the independent57-byte constructor copy. The earlier
actor-file factory's outlined-constructor frontier provides the evidence for
examining this source distinction; no padding or fake register ABI is used.

The record TU uses the /EHsc compiler candidate, with actual VM source, while
the parent TU uses /EHs. This preserves the native record's two-free sequence
without an EH frame and the parent's protected array lifetime. The flags and
TU split are tested candidates, not recovered original declarations. The first
record context produced44/40: the actual VM constructor selected private ESI,
where native uses ECX, adding register preservation. A second controlled
context includes actual host construction. Its VM arrays take the VM constructor
address for real C++ vector construction; both true factories are retained by
dynamic inputs. That actual address use preserves the native ECX callee and
the full record constructor now matches40/40 with both fields and zero differences.
Source declarations and constructor body are unchanged. The separate host
probe creates no claim about an original combined production entry point.
Keep the first44-byte context as a nonaccepted diagnostic and the accepted
host-context recipe distinct; no fixed callee binding or ABI guard is relaxed.

Applying the same concrete address-use context to the earlier actor-file
record constructor recovers full59/59 and its one linked call field. The
actor-file source and declarations are unchanged; its original61-byte context
remains a nonaccepted diagnostic. Startup stays253/248 even in the new context,
so the private acquisition/log register frontier remains open. This bounded
comparison supplies one additional exact owner without extending old recipes
or replaying unrelated cohorts.

## Startup, destruction and retention

Startup allocates real24h chain elements and registers update22/draw27, with
the owner as callback context. It returns0. The factory retains its full native
failure-cleanup branch and captured allocation; the source adds no allocation
guard absent from the target.

Destruction captures the chain manager independently for each removal and reads
the runtime lock flag independently before entry and after removal. It then
clears4B44F0 before automatic array destruction visits record2663 through0,
secondary then primary VM within each. Counter/cursor words are left as they
were. Global release captures/deletes the original owner and preserves a
replacement published during VM frees.

The session's retention branch retains its native raw clear of exactly the
record range and clears only count/cursor afterwards. It runs no record
destructors during that clear; unknown prefix and trailing words stay intact.
The existing physical prefix is preserved and checked against the complete
owner's layout, avoiding unrelated changes to older source contexts.

## Verification

The dedicated real VC9 i386 CRT driver executes actual pool/record, VM and
chain sources. It checks dirty-storage record construction, native timer
offsets, parent defaults being overwritten, priorities, all5328 reverse VM
frees, late pointer/global publication and independently changing manager,
draw field and lock flags. The registered [item-update callback](SECONDARY_ITEM_UPDATE.md)
is now real and its pause/forwarding behavior is checked. Its worker, the draw
callback, Win32 and allocator hooks are fixtures. The actual-session driver now exercises the real pool
destructor after nested replay cleanup publishes a later owner, and checks
retention on an actual complete pool allocation. Neither driver runs an anchor
PE or proves original/reconstructed whole-game equivalence.

The affected session, dispatcher and outer producers were cold-rebuilt with
both real pool TUs. Their complete primary owners remain1139/1135,138/141 and
439/431, with all116/16/35 candidate fields source-bound and no exact credit.
Independent continue26 and sound-stop77 keep zero differences after their
affected cold replay; overlay stays83/88. Lightweight CI, generated progress
and diff checks pass. The final receipt audit finds every configured family
current, with none missing or stale. Current comparison families, frozen
reports and passing CRT logs are retained; reproducible test binaries are pruned.

Current attested review, complete native/candidate decoding, cold comparisons
and nonacceptance field inventories are under `.analysis/session-retained-pool/`.
Original production TU context, callback bodies and native product/runtime
closure remain open. The lower cleanup leads below are now sourced in the
subsequent checkpoint; the accepted record-construction context is recorded above.

A bounded read-only review of the five remaining lower cleanups is retained
in `remaining-review.txt`. Owner4280D0 drains its18-linked list after two chain
removals: next is saved before vtable slot10, current links are reread for
unlinking, then the captured node is deleted. Owner43DC30 clears4B4524 before
freeing/clearing490. Owner44A120 removes three chains, clears4B4534 before
releasing the ID at3C, then clears that ID. Owner40FA30 first marks file10
animations using the captured renderer,
then removes two chains and clears4B43D4. Owner406930 has selection-dependent
release, three chain removals, child504, data500 and final generated storage4C4.
The earlier notes omitted the file marker and overstated the chain count.
These leads are now implemented and compared in
[lower session cleanup](SESSION_LOWER_CLEANUP.md); this pool checkpoint itself
does not grant them additional exact credit.
