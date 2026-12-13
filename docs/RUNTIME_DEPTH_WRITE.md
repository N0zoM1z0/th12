# Runtime depth-write cache and render-state forwarding

Three complete native functions adjacent to the existing fog helpers
were recovered from 00430340--00430375, 00430380--004303B5 and
004303C0--004303E1. Each ends at a RET or the observed indirect tail
transfer, with adjacent INT3 separators. Full-text relative interior
and raw image absolute interior scans found no exterior references to
their interiors. Original incoming callers and nominal source names
remain unverified.

The first two routines use the runtime cache at +994h, immediately
after the fog cache. Enable skips only if the cache is exactly one;
disable skips if it is zero. On a change, flush the actual global
render batch, read the receiver's live D3D device and update its cache
before SetRenderState(D3DRS_ZWRITEENABLE, TRUE/FALSE). Return the
COM result; the no-op branch returns zero. The caller's runtime and
the global batch device need not be the same.

The third entry always invokes the maintained batch flush, then
forwards the caller's render-state selector and value to the live
receiver device. The compiler emits the native indirect COM tail
transfer. The general forwarding routine does not alter the cached
depth-write flag.

The selected complete VC9 LTCG graph contains the actual RenderBatch
flush implementation. All three independently reviewed owners match
54/54, 54/54 and 34/34 bytes, with two native linked fields each and
zero differing bytes. The fixture uses observed COM methods and the
real batch-flush owner. It checks cache hits, noncanonical cached
values, pending/no-pending batches, distinct global and receiver
devices, replacement of the receiver device during flush, return-value
propagation and untouched adjacent storage. All real-CRT examples pass.
Original-game runtime equivalence and product caller closure remain
open.
