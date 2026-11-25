# Pbg session opening and directory construction

This group adopts natural TH11 C++ for the independently reviewed TH12 Pbg
session-opening, THA1 directory, entry-array and path-copy owners. Physical stream
vtable slots and the existing 16-byte session/entry views remain separate from
original class names, production TU boundaries and origin attribution.

| TH12 entry | Full extent | Operation | Status |
| --- | ---: | --- | --- |
| `0044B610` | 134 | OpenPbgFileSession | Exact |
| `0044B6A0` | 101 | OpenPbgResFileSession | Frontier |
| `0044B960` | 336 | LoadPbgSessionDirectory | Frontier |
| `0044BAB0` | 363 | ParsePbgDirectoryEntries | Frontier |
| `0044BC20` | 47 | DuplicatePbgResourcePath | Exact |
| `0044BCC0` | 9 | PbgResourceEntryView constructor | Exact |

All extents have complete native instruction/CFG, incoming-reference and neighbor
review with no external interior entry. The parser includes its six-byte loop
alignment. The nine-byte entry constructor was absent from the initial inventory;
the parser's explicit vector-constructor callback at 0044BB19 binds this physical
copy independently of any short byte-pattern resemblance.

## Opening and cleanup

Both open operations release prior session storage, allocate their actual stream
view (file 12 bytes, resource 16 bytes) and store it at session +C. File opening
logs its request, whereas resource opening does not. The directory loader opens
that stream and constructs the directory. Path copying follows only success.
The file-session path additionally calls virtual Open again with the retained
pathname and read mode; its return is ignored before reporting success. The
resource-session path retains the pathname without that second virtual call.
Failure paths preserve their distinct logging, stream disposal and release order.
After directory loading, file reopening reloads the current stream from session
+C instead of retaining the newly allocated pointer across that call.

Directory loading returns zero if the stream is absent. Otherwise it calls Open
(slot 0), reads a 16-byte header (slot 2), and scatters/XORs it using key 1Bh,
step 37h, block and limit 16. The resulting signature must be THA1 (31414854h).
The field at +4 minus 075BCD15h supplies the decompressed directory length; +8 minus
3ADE68B1h supplies its compressed length. Session count is header +C plus
F7E7F8ACh, with native 32-bit arithmetic.

The loader obtains physical size (slot 5), computes size minus compressed length,
seeks to that directory start (slot 6), allocates and reads its packed bytes,
then scatters/XORs with key 3Eh, step 9Bh, block 80h and the compressed-length
limit. Decompression receives the decoded length and a null destination. Parsing
receives the decoded bytes, session count and physical directory start. Success
publishes entries and frees both temporary buffers. Failures preserve the native
conditional frees, virtual deleting-destructor slot 7 and stream-pointer clear.
The Seek result and short-read lengths are not given new checks. The current
stream is reloaded from session +C before each native virtual operation; the
borrowed long-lived stream cache would change behavior if an earlier virtual
operation replaced the session field.

Unlike the initially inspected TH11 source, the maintained TH12 loader does not
initialize all four header words before Read. Native code initializes only the
decoded-buffer cell. A short nonzero Read must not silently acquire invented
zero-header semantics. Cipher/decompressor bodies later received independent whole-owner acceptance;
see [ARCHIVE_CODECS.md](ARCHIVE_CODECS.md). That credit comes from their own
complete comparisons, separately from these directory call sites.

## Entry ownership and exceptional construction

The parser requests count+1 actual 16-byte C++ entry objects, with the native
four-byte vector cookie and allocation-size overflow lowering. The constructor
only clears the name pointer and returns its receiver; the other metadata words
remain untouched until populated. For positive signed count, each serialized
name is scanned including its NUL, separately allocated and copied. A failed
name allocation stores null and continues parsing. The original name is scanned
again and its signed length is rounded to the next multiple of four, followed by
three DWORD metadata fields. The sentinel's +4 field records directory start and
its +8 field is zero; no new initialization of its +C field is substituted.

The real constructor callback is 0044BCC0 and the already accepted destructor
is 0044BC50. The vector constructor iterator at 0046CE49 performs exceptional
partial-array destruction. The parser's native EH handler at 00496EDB checks the
security cookie and selects FuncInfo 004AB72C (magic 19930522h, one unwind state),
then tail-calls 00491AAB. Its unwind action at 00496ED0 deletes the allocated
block. These bindings qualify the compiler-emitted EH symbol; no independent
EH runtime/data-owner or exception-runtime equivalence claim follows.

Path duplication includes the NUL in allocation size, returns null on malloc
failure and copies through that terminator on success. Its two real callers are
the opening operations, which retain their pathname in session +8 for release.

Private reviews, native CFGs, bindings, compiler logs and canonical reports are
under `.analysis/pbg-directory/`. Runtime archive validation, production linkage
and portability remain open.

## Compiler results and scope

File-session opening (134 bytes) and path duplication (47) pass cold complete
primary-TU PE/MAP/PDB comparison with all eleven/one reviewed linked fields and
zero differences. The constructor passes its complete nine-byte normal-COFF
extent with no relocations. Current source/header/tool/producer receipts remain
part of each acceptance. The three pre-existing session release/construction/
destruction owners also passed explicit cold regression after the opening-source
correction. No Oracle implementation changed.

Resource-session opening retains its native 101-byte size but moves the vtable
field from native +48 to candidate +27; exhaustive field validation rejects it.
Directory loading is 343 versus 336 bytes, reduced from the initially borrowed
364-byte candidate by restoring current-stream reloads. Parsing is 350 versus
363 after standard string intrinsics and sequential DWORD cursor advances, up
from the initial 341-byte candidate. Size guards reject both complete owners;
no slices, fictitious arguments, frame padding or field relocation waiver are
used to grant credit. Their recipes and explicit source/boundary reviews remain
maintained for further private-ABI, loop and allocation-context work.
