# Runtime Direct3D device creation

The complete reviewed owner450CC0/1338 is recovered in
RuntimeDeviceCreation.cpp. It uses the actual IDirect3D9 and
IDirect3DDevice9 methods and existing runtime, log, camera and viewport
providers. Independent physical projections leave the nominal runtime
class and original TU identity open. Compile-time offsets check the
view/projection matrices5Ch/9Ch, viewportDCh, present parametersF4h,
adapter mode19Ch, mode bytes1E2h/1E5h/1EBh, settings200h, refresh
state57Ch/580h/584h, flags590h, capabilities59Ch, and tail cells
B0Ch/B30h/B40h. All fourteen original CP932 log strings are preserved
byte-for-byte as ordinary C++ literals.

Capture adapter display mode, choose the observed fullscreen/windowed
format and presentation interval, retaining the native 60Hz check,
color-depth byte default, refresh override and option handling. The
parameters start zeroed and select 640x480, D16 auto depth/stencil and
a lockable back buffer. Try hardware-vertex HAL, software-vertex HAL
and software-vertex REF in order (settings bit2 skips the HAL paths).
On failure, the original refresh/interval retry branches are retained;
there is no invented retry cap. The terminal error writes through the
actual error logger, releases the interface if present and returns1.

On success copy the whole present-parameter block, compute the view
and projection using the actual tangent and D3DX APIs, install both
transforms and viewport, query device capabilities and issue the original
capability warnings. Check A8R8G8B8 only on the eligible HAL path; update
flags/settings on its exact HRESULT-zero test. Initialize actual device
state and viewport, then clear the native frame cells. The distance
calculation preserves the observed positive quotient rounded to float
before negation via a scoped const volatile read; original qualification
remains unknown. Native unchecked COM results and retry semantics are
retained.

Initial selected cold contribution1288/native1338, 114/115 candidate
fields bound vs116 native, with a negative constant folded from the
camera quotient. The rounded-distance and separate eye-coordinate
initialization restore the positive native constant, separate float
loads and camera stack layout. Final fresh selected cold contribution
1329/native1338 bytes; all115 candidate external fields role-bind to
116 native fields, with one compiler-shared flags access. Normalized
shifted positional diagnostic1239 differences. Strict complete extent
comparison rejects; no exact credit. Real logging, tangent, device-state
and viewport providers participate. D3DX entry anchors and the linked
comparison image are not a runnable game. No live graphics-device or
original runtime parity claim, and no assembly or artificial padding.
