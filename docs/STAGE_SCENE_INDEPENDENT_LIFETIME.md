# Independent Stage scene lifetime and loader entries

Three complete native owners use the existing StageSceneStorageView
allocation and the actual destructor and loader.

| Address | Operation | Bytes |
| --- | --- | ---: |
| 00402FE0 | Destroy, scalar delete, return original address | 18 |
| 00403000 | Null-guarded destroy and scalar delete | 18 |
| 00403EF0 | Invoke actual loader and normalize result to zero/-1 | 17 |

The first owner intentionally has no null check. The second is an
ordinary C++ delete expression with no return value. The loader adapter
has the independent private EAX Stage input and stacked filename;
its real lower service uses the stacked Stage and EAX filename. The
return is normalized, not a substitute loader implementation.

All three spans end in RET/RET4, bounded by INT3. Executable E8/E9 and
full-file DWORD scans reveal no external entry or interior references
except an unaligned window 004A3D6D across the established doubles
16.0 and 32.0 at 004A3D68/70, which is not an actual reference to
00403000. Original standalone callers and nominal declarations remain
indeterminate.

The ordinary independent caller retains the actual factory, dynamic
resource acquisition and both lifetime paths. A fresh selected cold
VC9 /GL graph strictly replays all three complete primary PE/MAP/PDB
contributions, 18/18, 18/18 and 17/17 bytes, all five linked fields
and zero differing bytes. No fake register parameters, assembly or
padding are used.

The affected actual CRT Stage lifecycle fixture recompiles the new
source and changed driver, then links its unchanged providers. Five
new cases cover loader success, returned address identity, guarded
null release, real owned-chain/resource release and both load failure
paths. All previous lifecycle examples and the new cases pass.

    scripts/repo-python scripts/build-match-unit.py --unit delete-stage-scene-storage
    scripts/repo-python scripts/compare-linked-function.py --unit delete-stage-scene-storage
    scripts/repo-python scripts/compare-linked-function.py --unit release-stage-scene-storage
    scripts/repo-python scripts/compare-linked-function.py --unit load-stage-scene-storage-checked
    scripts/repo-python scripts/test-stage-lifecycle.py
