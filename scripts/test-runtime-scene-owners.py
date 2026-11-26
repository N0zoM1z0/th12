#!/usr/bin/env python3
"""Run bounded source-semantic examples with the pinned VC9 i386 compiler.

This owned executable uses actual five-owner dispatch, ending destructors,
worker lifetime, chain removal, VM construction and animation document cleanup.
Win32/free, recording/startup and the remaining secondary-session destructor
use bounded fixtures.
The real VC9 i386 CRT supplies allocation and memory release. No anchor PE or
original game code is executed, and full game equivalence is not established.
"""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/runtime-scene-owners'
    directory.mkdir(parents=True, exist_ok=True)
    sources = ['src/AsciiSceneLifetime.cpp', 'src/GameplaySceneLifetime.cpp', 'src/ReplayInputLifetime.cpp', 'src/ReplaySessionLifetime.cpp', 'src/RuntimeSceneOwners.cpp', 'src/EndingSceneLifetime.cpp', 'src/TitleSceneLifetime.cpp', 'src/AnimationVmEvents.cpp', 'src/AnimationVmLookup.cpp', 'src/RuntimeWorker.cpp', 'src/RuntimeWorkerLifetime.cpp', 'src/ChainRemove.cpp', 'src/SceneAnimationVm.cpp', 'src/AnimationDocumentDestructor.cpp', 'src/AnimationDocumentMark.cpp', 'tests/runtime-scene-owners.cpp']
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, output, ['/TP', '/O2', '/Ob1', '/MT', '/EHsc', '/Isrc', '/D_KERNEL32_',
            '/DWaitForSingleObject=FixtureWaitForSingleObject', '/DSleep=FixtureSleep',
            '/DCloseHandle=FixtureCloseHandle', '/DEnterCriticalSection=FixtureEnterCriticalSection',
            '/DLeaveCriticalSection=FixtureLeaveCriticalSection', '/D_GDI32_',
            '/DDeleteObject=FixtureDeleteObject', '/Dfree=FixtureFree'])
        objects.append(output)
    executable = directory / 'runtime-scene-owners.exe'
    executable.unlink(missing_ok=True)
    msvc = linker.parents[2]
    command = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine'),
               str(linker), '/nologo', '/subsystem:console', '/machine:x86', '/incremental:no',
               '/out:' + windows_path(executable, environment),
               '/libpath:' + windows_path(msvc / 'VC/lib', environment),
               '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
               *[windows_path(obj, environment) for obj in objects], 'kernel32.lib']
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
    print('runtime scene owners source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
