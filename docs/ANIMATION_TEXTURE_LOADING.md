# File-loaded and uploaded animation textures

This group closes three more complete TH12 owners around the existing texture
and transparent-pixel family. TH10's natural `LoadTexture`/`LoadTextureRegion`
operations supply useful control-flow and embedded-header context. TH11's
version-7 document/texture layouts and resource-loader graph supply compatible
physical types. Every operation and TH12 difference is independently reviewed;
VC7.1 profiles, receiver layouts and unused TH10 parameters are not transplanted.

| Entry | Complete bytes | Source owner | Status |
| --- | ---: | --- | --- |
| `0045F550` | 237 | LoadAnimationTextureFile | Frontier |
| `0045F640` | 252 | UploadAnimationTexture | Exact |
| `0045F740` | 319 | UploadAnimationTextureRegion | Frontier |

## Native operations

All three paths apply the native hardware-format override: runtime +200 mask 1
maps UNKNOWN/A8R8G8B8 to format-table index 5, and R8G8B8 to index 3. The format
and stride tables remain 004A2338/004A235C. Format/index validation is not added.

File loading formats a path using the existing `%s` format (the maintained
source retains the 260-byte buffer used by neighboring resource paths), loads with
resource mode one, and returns -1 on a missing resource. It publishes sourceSize
before attempting D3DXCreateTextureFromFileInMemoryEx, using automatic dimensions
and levels, managed pool, filter one, unsigned -1 mip filter and the supplied
color key. A non-D3D_OK result frees the newly loaded buffer and returns -1.
Success clears texture flag bit zero, runs transparent-pixel processing, records
the selected bytes-per-pixel and publishes the owned source pointer. It returns
zero. The old source pointer is not released or replaced on the failure path.

Both upload operations clear texture flag bit zero, publish the supplied source
size and obtain surface level zero from the existing texture. They leave the
record's source pointer unchanged. An external encoded image uses
D3DXLoadSurfaceFromFileInMemory. Embedded data is a raw ANM chunk whose +1C field
locates its 16-byte texture header. Signed 16-bit format/width/height at +6/+8/+A
supply the source format, rectangle and pitch; pixels begin at header +10h.
The selected destination format affects bytesPerPixel independently of this
embedded source format. Upload HRESULTs remain unchecked.

The whole-surface operation passes a null destination rectangle. The region
operation uses the supplied top coordinate: its external-image rectangle is
`{0, top, surface.Width, surface.Height}`; its embedded rectangle is
`{0, top, header.width, header.height + top}`. Source rectangles start at zero.
These different bottom edges are retained without a new clamp or dimension
policy. Both operations release the surface, invoke transparent-pixel processing,
write the selected bytesPerPixel and return zero. Surface acquisition/release
retains native unchecked behavior.

TH12's explicit flag-bit clearing differs from the inspected TH10 upload source.
All maintained parameters are actually used; no TH10 placeholder argument or
private register-forcing declaration is introduced.

## Boundaries and bindings

The 237-byte file loader was absent from the initial inventory. Its complete
explicit read-only span includes security-cookie setup/check and RET8, with INT3
neighbors and no external interior entry. The two upload owners have complete
reviewed 252/319-byte extents, no tables/alignment gaps and no external interior
entries. All decoded instructions are reachable in their native CFGs. Analyzer
incoming-call lists are empty; source labels describe their actual operations,
not asserted original class names or runtime reachability.

The missing file loader also calls transparent-pixel processing at 0045F610.
Thus the earlier three-reference caller list was incomplete: its unlisted
bytes concealed a fourth physical call site. The full reviewed caller family now
includes this loader, both uploads and CreateAnimationFileTexture. No analyzer
function is created and no original bytes are changed.

The three FF25 thunks at 0046C710/0046C716/0046C6EC independently join their IAT
slots to D3DX9_40's CreateTextureFromFileInMemoryEx, LoadSurfaceFromFileInMemory
and LoadSurfaceFromMemory. Actual COM slots, resource-file/free/security helpers,
format and stride tables, runtime members and every address field have separate
binding review. The canonical resource-loader symbol is stdcall at source level;
its LTCG register assignment is recovered through the real body and a dynamic
mode caller. Specializing it to the file loader's constant mode one would remove
a real native argument and change its calling convention.

Private evidence lives in `.analysis/texture-loading/`, with candidate images in
`build/match-linked/AnimationTextureLoading`. Origin remains indeterminate.
Complete native product linkage, image decoding and runtime upload behavior
remain separate open work.

## Compiler results

Whole-surface upload passes cold complete 252-byte primary-TU PDB/PE/MAP
comparison with all eight reviewed linked fields and zero differences. The first
serialized-width expression uses the typed chunk-to-embedded-header accessor,
as in the TH10 reference; later reads use the cached header. This natural source
restores the actual LEA/indexed address calculation and register ordering.

The other two full extents remain explicit frontiers. File loading is 237/237
bytes but has six differences in frame reservation, cookie and incoming-argument
offsets (114h candidate frame versus native 10Ch). Region upload is 319/319 with
33 stack-frame/operand differences (40h versus native 38h). Full field replay
does not mask these differences. Moving local declarations or omitting EHsc
did not close them; no artificial argument, frame padding or byte patch is used.

The ordinary file/whole/region producer and a separate full reviewed texture-
caller graph are retained. The latter also includes the existing file-texture
owner, so all four native transparent-pixel callers have real source bodies.
Existing accepted translation units and producer inputs are unchanged; these
new contexts do not claim whole-game closure.

The full-caller pixel producer was cold-built after the final source changes. It
retains the same 1866-byte extent and the earlier moved local destinations, so
its strict canonical comparison still rejects it. The new whole-surface upload
passes independently; no byte credit is transferred to its callee. Lightweight
CI and diff checks pass.
