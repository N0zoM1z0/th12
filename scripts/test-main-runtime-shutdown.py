#!/usr/bin/env python3
"""Run bounded source-semantic examples with the pinned VC9 i386 compiler.

This owned executable uses the actual outer cleanup, worker, pause/chain and VM
sources with the real CRT. SDK entry names and the free boundary are redirected
to bounded fixtures. The larger runtime backing aliases the partial root symbol
only in this test. It is not an anchor PE or a runnable reconstructed game.
"""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/main-runtime-shutdown'
    directory.mkdir(parents=True, exist_ok=True)
    sources = ['src/MainRuntimeShutdown.cpp', 'src/RuntimeWorker.cpp', 'src/RuntimeWorkerLifetime.cpp', 'src/PauseRecordRelease.cpp', 'src/ChainRemove.cpp', 'src/SceneAnimationVm.cpp', 'tests/main-runtime-shutdown.cpp']
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, output, ['/TP', '/O2', '/Ob1', '/MT', '/EHsc', '/Isrc', '/D_KERNEL32_',
            '/DWaitForSingleObject=FixtureWaitForSingleObject', '/DSleep=FixtureSleep',
            '/DCloseHandle=FixtureCloseHandle', '/DEnterCriticalSection=FixtureEnterCriticalSection',
            '/DLeaveCriticalSection=FixtureLeaveCriticalSection', '/D_GDI32_',
            '/DDeleteObject=FixtureDeleteObject', '/Dfree=FixtureFree'])
        objects.append(output)
    executable = directory / 'main-runtime-shutdown.exe'
    executable.unlink(missing_ok=True)
    msvc = linker.parents[2]
    command = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine'),
               str(linker), '/nologo', '/subsystem:console', '/machine:x86', '/incremental:no',
               '/out:' + windows_path(executable, environment),
               '/libpath:' + windows_path(msvc / 'VC/lib', environment),
               '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
               *[windows_path(obj, environment) for obj in objects], 'kernel32.lib',
               '/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=_FixtureRuntimeStorage']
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
    print('main runtime shutdown source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
