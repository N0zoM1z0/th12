# Animation transparent-pixel processing

TH12's transparent-pixel owner is now independently reviewed and maintained in
`src/AnimationTransparentPixels.cpp`. Its natural TH11-derived loops needed an
additional TH12 format branch. The four inline neighbor accumulators also have
separate reviewed physical out-of-line copies. These source mappings do not
establish original authorship or production translation-unit boundaries.

| Entry | Full extent | Operation | Status |
| --- | ---: | --- | --- |
| `0045ED50` | 30 | AccumulateAnimationArgbPixel | Exact |
| `0045ED70` | 45 | AccumulateAnimationA1Pixel | Exact |
| `0045EDA0` | 45 | AccumulateAnimationA4Pixel | Exact |
| `0045EDD0` | 41 | AccumulateAnimationA8Pixel | Exact |
| `0045EE00` | 1866 | FixAnimationTextureTransparentPixels | Frontier |

## Native algorithm and TH12 difference

The owner obtains surface level zero, queries its description, locks it, then
scans rows and columns in place. Zero-alpha pixels receive RGB sums from the
left, right, preceding-row and following-row neighbors whose alpha is nonzero.
Each neighbor contributes once regardless of alpha magnitude. Sums are divided
by their unsigned count only when count exceeds one; zero neighbors therefore
produce zero color without dividing by zero. The original alpha bits remain
unchanged. Processing proceeds in row order without a second image buffer.

Formats UNKNOWN (0) and A8R8G8B8 (21) share the four-byte branch. A1R5G5B5 (25)
and A4R4G4B4 (26) have their own two-byte loops. TH12 additionally handles
**A8R3G3B2 (29)**, absent from the inspected TH11 implementation: alpha is the
high byte; red/green/blue occupy 3/3/2 bits in the low byte. The native masks,
shifts, unsigned averaging and bitfield stores establish this branch separately.
The pinned SDK's D3DFORMAT constants independently agree with these numbers.

Row addressing retains signed pitch division by the pixel size and the native
pointer arithmetic. Boundary checks suppress missing neighbors; there is no
new clamping, alpha weighting, diagonal sampling or error recovery. UnlockRect
and surface Release run after every format dispatch, including unsupported
formats. The native HRESULTs from GetSurfaceLevel/GetDesc/LockRect are unchecked.

The three original accumulators describe the corresponding native channel
extraction. The fourth checks the high alpha byte before loading the packed
16-bit value. Every helper updates the three DWORD sums and count only when
alpha is nonzero. The reviewed physical copies lie immediately before the
fixer and have no incoming analyzer references: the large owner contains the
inlined operations. They are not invented call boundaries inside that owner.
ARGB/A4 also have byte-identical copies near text rendering at 0044D860/0044D880;
those distinct physical entries receive no additional credit here.

## Repaired boundary and compiler frontier

The initial 1813-byte inventory stopped at the final RET (0045F514). The full
owner continues through three alignment bytes, five DWORD destinations at
0045F518..0045F52B and a 30-byte format-to-destination map at 0045F52C..0045F549.
Six following INT3 bytes separate the next owner at 0045F550. The five analyzer
DATA references into case arms originate inside this repaired full extent;
there are no additional external interior entries. A decoded CFG separately
accounts for executable instructions, alignment, indirect dispatch and tables.
Four helper entries were missing entirely from the initial inventory and are
added only after full explicit-span and neighbor review.

The maintained producer retains the texture-source family, and ordinary C++
lets LTCG select the actual EAX texture argument. The new candidate also owns
1866 bytes, but its frame is 40h versus native 44h and its case destinations
move: native offsets 1C8/38A/54A/6F5 become 1C0/37A/536/6F7. Canonical comparison
rejects those moved local destinations. Equal length and a byte-rebinding
diagnostic do not earn an exact claim. The remaining real native texture callers
at 0045F640/0045F740, plus the missed loader at 0045F550, now have independent
review in [ANIMATION_TEXTURE_LOADING.md](ANIMATION_TEXTURE_LOADING.md). The
additional direct call at 0045F610 was absent from the initial analyzer graph.

All four helpers pass cold complete primary-TU PDB/PE/MAP comparison with their
full byte extents and zero linked fields. Their natural declarations and
inlining remain separate from the actual private register assignments.
Private span/CFG/table, cold-build and comparison evidence is retained under
`.analysis/animation-pixels/`; images are under
`build/match-linked/AnimationTransparentPixels`.

## Oracle byte-map coverage

The former decoder rejected the last map byte as a truncated x86 instruction.
It now recognizes the specific CMP/JA/MOVZX/indirect-JMP structure only when
register flow and unsigned bounds agree, the map terminates at the complete
owner boundary, all map values select a relocated DWORD entry, both table
references and every destination have PE relocation evidence, and all code
destinations are instruction starts before the tables. The code/table boundary
must itself be an instruction boundary. The map is classified as data; its bytes
are still compared in full. No field roster, local-destination check, PDB/receipt
gate or trailing byte is waived.

Synthetic positive/negative controls cover complete replay, final-map-byte
mutation, guard/register/bound errors, missing relocations, invalid destinations,
out-of-range indices, omitted fields and cropped/extended PDB ownership.
The real fixer passes the stricter data classification and still fails the
independent local-destination check. Runtime texture behavior and whole-product
integration remain separate open claims.

Nine existing exact texture/chunk/document-slot owners affected by this source
migration passed explicit cold complete replay. Full CI passes both public Oracle
suites, including the new byte-map controls. The two affected document-load
frontiers were rebuilt as well and retain their 450/454 and 128/124 sizes.
