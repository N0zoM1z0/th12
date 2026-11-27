# Baseline device state — R03 C1

`InitializeRuntimeDeviceState` reconstructs the complete `451200..451520`
owner. The first cold VC9 candidate matches all 801 bytes and 37 linked fields
with zero differences. The complete primary source PE/MAP/PDB contribution and
current producer provenance are verified; no masked, prefix or size-only credit
is used. Existing reviewed boundary/origin classifications remain intact.

Target-attested read-only Ghidra review and independent canonical-byte decoding
cover every instruction, the following CC padding and zero external interior
references. Ghidra's inferred fastcall argument is a hypothesis: the owner has
no logical argument reads. Its leading PUSH ECX reserves a four-byte float
conversion temporary. Native callers ignore incidental EAX; the natural source
uses no arguments and no manufactured status result. Original nominal owner,
return declaration, authorship and production TU remain indeterminate.

## Device and state protocol

The source makes 34 ordered SDK calls: twenty render states, eight texture-stage
states and six sampler states. Every call reloads the live MainRuntime device.
All HRESULTs are ignored; no aggregate error status or early failure exit is
introduced. Source uses the pinned SDK enum declarations, not unexplained state
numbers.

The pipeline enables Z, alpha blending/testing and fog, disables lighting and
multisampling, chooses no culling, Gouraud shade, SRCALPHA/INVSRCALPHA/ADD,
ALWAYS depth comparison and alpha GREATER_EQUAL with reference one. Fog density
is 1, start/end are 1000/5000, color FFA0A0A0, table mode NONE and vertex mode
LINEAR. Float render states pass their IEEE word representation through a
natural float-to-word view. VC9 retains the native x87 store/reload sequence;
the two non-unit constants remain bound to their original scalar addresses.

Stage zero uses MODULATE for color/alpha, TEXTURE as argument one and TFACTOR as
argument two, COUNT2 texture transform and coordinate index zero. Sampler zero
disables mip filtering, selects linear min/mag filters, clamps W and wraps U/V.
This sequence does not synchronize every software cache or restore earlier
device state.

Only after all SDK calls does the source capture the current global renderer.
A nonnull renderer receives blend 7, FF at +4B5641/+4B5642/+4B5644 and null texture
at +4B563C. Other neighboring bytes remain untouched. A device callback may
replace or clear the global before this final selection; the source does not
use an earlier renderer snapshot. It does not add a software fog-flag write.

## Verification and remaining dependency

The real-CRT i386 driver runs the actual owner with synthetic SDK methods that
return E_FAIL. An independently recorded native parameter sequence checks all
34 calls, including float words. Reentrant cases replace the device after call
one and replace, introduce or clear the renderer during the final sampler call.
They verify later calls use the new device, only the final renderer's cache is
invalidated, adjacent cache cells and runtime flags stay unchanged, and all
calls still occur when the initial/final renderer is null. No owned provider is
replaced and no address-anchor PE is executed.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-runtime-device-state
scripts/repo-python scripts/compare-linked-function.py --unit initialize-runtime-device-state
scripts/repo-python scripts/test-runtime-device-state.py
```

Generated families are disposable. Surface capture `431630/194` remains the
next C1 owner, using actual R02 script binding. This exact pipeline owner does
not close device reset, frame orchestration, native-product or runtime gates.
