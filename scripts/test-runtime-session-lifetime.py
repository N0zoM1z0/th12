#!/usr/bin/env python3
"""Run actual session cleanup/helpers with the VC9 i386 CRT.

Actual retained-pool, actor-file, host/references, distortion/replay owners and retention join the session, Stage, replay,
master, VM, document and chain sources. The free boundary is a fixture.
Host event dispatch, overlay allocation, recording I/O and audio
queue submission use explicit bounded fixtures. No anchor PE is executed.
"""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/runtime-session-lifetime'
    directory.mkdir(parents=True, exist_ok=True)
    sources = ['src/SessionLowerCleanup.cpp', 'src/SessionSettingValue.cpp', 'src/SessionRetainedPoolLifetime.cpp', 'src/SessionRetainedPoolRecord.cpp', 'src/SessionActorFilesLifetime.cpp', 'src/SessionHostLifetime.cpp', 'src/SessionReferencesLifetime.cpp', 'src/SessionReferencesConstruction.cpp', 'src/SessionDistortionGateLifetime.cpp', 'src/SessionReplayOwnerLifetime.cpp', 'src/SessionRetention.cpp', 'src/ChainRegistration.cpp', 'src/AnimationVmBindingOps.cpp', 'src/AnimationVmLookup.cpp', 'src/RuntimeSessionLifetime.cpp', 'src/RuntimeSessionHelpers.cpp', 'src/ReplaySessionLifetime.cpp', 'src/ReplayInputLifetime.cpp', 'src/StageSceneStorage.cpp', 'src/StageSceneLifecycle.cpp', 'src/SceneAnimationVm.cpp', 'src/ChainRemove.cpp', 'src/VmBindings.cpp', 'src/SecondaryMasterDestruction.cpp', 'src/SecondaryMasterPrecleanup.cpp', 'src/SecondaryProgram.cpp', 'src/AnimationDocumentDestructor.cpp', 'src/AnimationDocumentMark.cpp', 'tests/runtime-session-lifetime.cpp']
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, output, ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc', '/D_KERNEL32_',
            '/DWaitForSingleObject=FixtureWaitForSingleObject', '/DSleep=FixtureSleep',
            '/DCloseHandle=FixtureCloseHandle', '/DEnterCriticalSection=FixtureEnterCriticalSection',
            '/DLeaveCriticalSection=FixtureLeaveCriticalSection', '/D_GDI32_',
            '/DDeleteObject=FixtureDeleteObject', '/Dfree=FixtureFree'])
        objects.append(output)
    executable = directory / 'runtime-session-lifetime.exe'
    executable.unlink(missing_ok=True)
    msvc = linker.parents[2]
    command = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine'),
               str(linker), '/nologo', '/subsystem:console', '/machine:x86', '/incremental:no',
               '/out:' + windows_path(executable, environment),
               '/libpath:' + windows_path(msvc / 'VC/lib', environment),
               '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
               *[windows_path(obj, environment) for obj in objects], 'kernel32.lib', '/OPT:REF', '/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=_FixtureRuntimeStorage', '/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_FixtureSettingsStorage']
    linked = run(command, environment=environment)
    (directory / 'link.log').write_text(linked.stdout)
    if linked.returncode:
        raise RuntimeError('source-semantic executable link failed: ' + linked.stdout)
    PEImage(executable)  # Verifies actual PE32/i386 before executing owned code.
    # Use TH12's separate runtime prefix; this is an actual CRT-linked program.
    runtime = environment.copy()
    runtime['TH12_WINEPREFIX'] = str(ROOT / '.tools/wineprefix-runtime')
    runtime['WINEPREFIX'] = runtime['TH12_WINEPREFIX']
    completed = run([str(ROOT / 'scripts/run-headless-wine.sh'),
                     os.environ.get('WINE', 'wine'), str(executable)], environment=runtime)
    (directory / 'run.log').write_text(completed.stdout)
    if completed.returncode:
        raise RuntimeError('source-semantic examples failed: ' + completed.stdout)
    print('runtime session lifetime source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
