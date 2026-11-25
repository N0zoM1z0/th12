# Pbg sessions and disk opening

These complete TH12 owners adapt the corresponding natural TH11 source after
independent target boundary, call-site, data-binding and code-generation review.
Each passes cold VC9 `/GL` canonical comparison. Generic-support authorship and
the original translation-unit partition remain indeterminate.

| TH12 entry | Complete extent | Source owner |
| --- | ---: | --- |
| `0x0044B5F0` | 16 | `PbgResourceSessionView` constructor |
| `0x0044B600` | 10 | `PbgResourceSessionView` destructor |
| `0x0044B710` | 109 | `ReleasePbgResourceSession` |
| `0x0044B8E0` | 51 | `GetPbgArchivedResourceSize` |
| `0x0044BDA0` | 238 | `PbgLowLevelFileView::Open` |
| `0x0044C050` | 121 | `ResolvePbgDiskPath` |

## Session layout and lifetime

The session has four DWORD fields: directory entries +0, signed search count
+4, temporary path +8 and polymorphic stream +C. The constructor clears all
four; the destructor calls release. Native initialization at `00497820` passes
constructor `0044B5F0` and destructor `0044B600` to the vector constructor
iterator, with count 20, stride 16 and base `004CF2B0`. Registered teardown at
`00497A20` passes the same destructor, count, stride and base to the vector
destructor iterator. These code references establish array-lifecycle callbacks;
they are not an exception metadata table or an independently accepted data owner.

The compile-only producer uses ordinary C++ array construction/destruction with
a dynamic count. This preserves callback entries through the native compiler's
vector lifecycle. A direct-call-only producer allowed different constructor and
destructor specialization. Release's ESI receiver emerges from the ordinary
caller graph; no fabricated argument or explicit register instruction is used.

Release logs and frees the temporary path, destroys the 16-byte directory
elements with the already reviewed element destructor `0044BC50`, deletes the
array allocation, then deletes the stream through virtual slot 7. It clears the
four fields, retaining the native repeat test/store around the trace call.
The bound trace `0044BCD0` is a one-RET owner; its format at `004A21F0` is
`info : %s close arcfile\r\n`, including the terminator in the inspected data.
The native file vtable at `004A22DC` places Open in slot 0 and the previously
recovered deleting destructor `0044BD20` in slot 7.

Archive size lookup walks 16-byte directory entries, uses `_stricmp` on each
name and returns the matched unpacked size at entry +8. An absent directory,
nonpositive signed count or absent name returns zero. The source uses the
existing archive view. Its native EAX receiver and EBX filename are private
linked-code conventions recovered through the small lookup producer graph.

## Disk mode and path behavior

Open first closes the existing handle through slot 1. It scans for lowercase
`r`, `w` or `a`: read selects OPEN_EXISTING, write deletes the original supplied
filename before selecting CREATE_ALWAYS, and append selects OPEN_ALWAYS and
seeks to the end after successful creation. CreateFileA uses FILE_SHARE_READ and
FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN. Failure returns AL zero;
success returns AL one.

The target re-reads the current mode byte after selecting a mode, including
after DeleteFileA. Preserve this check. The initial borrowed loop returned on
the terminator and omitted that later read, producing a 223-byte candidate.
The reviewed loop restores the complete 238-byte owner, including its native
stack frame, saved registers and security-cookie check.

The vtable's physical slot-0 reference requires the standard member-call entry.
The producer exposes Open through an ordinary typed volatile member-function
pointer; a direct-call-only graph had allowed a private LTCG convention. The
original game's full vtable/TU organization is still open.

Path resolution copies any filename containing a colon directly. Otherwise it
queries GetModuleFileNameA with MAX_PATH, truncates after the last backslash,
and appends the requested name. The source retains the native unguarded
`slash[1]` store even when the preceding missing-separator branch clears the
destination. These are native reconstruction behaviors, not portable path APIs.

## Comparison scope and remaining work

Canonical acceptance checks current source/header/producer/tool receipts,
complete primary-source public PDB contributions, matching PE/MAP/PDB identities
and every decoded linked field. All complete boundaries were independently
reviewed without external interior entries. Runtime/IAT bindings join the pinned
TH12 image; size equality alone grants no credit. No Oracle implementation was
changed. Private reviews, lifetime/vtable checks, compiler logs and full reports
are under `.analysis/pbg-support/`.

Session opening, directory loading/parsing, path copying and entry construction
now have independent source review; see [PBG_DIRECTORY.md](PBG_DIRECTORY.md).
File opening, path copy and entry construction are exact; the remaining larger
owners retain explicit compiler frontiers. The existing
probe-only decompressor at `0044C710` has a 472-byte native owner versus a
473-byte current candidate, with differing register/spill code. Scatter/gather
at `004639D0`/`00463AF0` have 284-byte native owners versus 293-byte candidates.
Their differences remain recorded; none receives source/exact credit here.
The harness images are compile/comparison artifacts. Whole-game linkage,
runtime archive validation and portability remain open.
