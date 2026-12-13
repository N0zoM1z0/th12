#pragma once

struct ReferenceActiveEmitter;

// The two native movement workers share the global reference owner but
// receive an individual emitter at the existing +8 physical projection.
void __stdcall UpdateReferenceOrbitingEmitter(ReferenceActiveEmitter *emitter);
void __stdcall UpdateReferenceTrailingEmitter(ReferenceActiveEmitter *emitter);
