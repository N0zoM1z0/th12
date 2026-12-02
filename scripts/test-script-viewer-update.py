#!/usr/bin/env python3
"""Run viewer update and real helpers with explicit OS/manager service fixtures."""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/script-viewer-update'
    directory.mkdir(parents=True, exist_ok=True)
    sources = ['src/ScriptViewerUpdate.cpp', 'src/ScriptViewerUpdateServices.cpp',
               'src/MainRuntimeMode.cpp', 'src/RuntimeWorkerStart.cpp', 'src/RuntimeWorker.cpp',
               'src/ReplayInputRepeat.cpp', 'src/MenuSelection.cpp', 'src/ScriptViewerLifetime.cpp',
               'src/SessionStateLeaves2.cpp', 'src/SecondaryMasterPause.cpp',
               'src/SceneAnimationVm.cpp', 'src/RuntimeWorkerLifetime.cpp',
               'src/ChainRegistration.cpp', 'src/ChainRemove.cpp', 'src/SessionRetainedPoolRecord.cpp',
               'tests/script-viewer-update.cpp']
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        flags = ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc']
        if source == 'src/ScriptViewerUpdate.cpp':
            flags += ['/D_KERNEL32_', '/DFindFirstFileA=FixtureFindFirstFileA',
                      '/DFindNextFileA=FixtureFindNextFileA', '/DFindClose=FixtureFindClose',
                      '/Dmalloc=FixtureMalloc', '/Dmemset=FixtureMemset',
                      '/DMoveMenuSelection=FixtureMoveMenuSelection',
                      '/Dg_InputState=(*GetViewerInputState())']
        if source == 'src/ScriptViewerLifetime.cpp':
            flags.append('/Dfree=FixtureFree')
        if source == 'src/SessionStateLeaves2.cpp':
            flags.append('/Dmemset=FixtureMemset')
        if source == 'src/RuntimeWorkerStart.cpp':
            flags.append('/D_beginthreadex=FixtureBeginThreadEx')
        if source == 'src/RuntimeWorker.cpp':
            flags += ['/D_KERNEL32_', '/DWaitForSingleObject=FixtureWaitForSingleObject',
                      '/DSleep=FixtureSleep', '/DCloseHandle=FixtureCloseHandle']
        compile_source(ROOT / source, output, flags)
        objects.append(output)
    executable = directory / 'script-viewer-update.exe'
    executable.unlink(missing_ok=True)
    msvc = linker.parents[2]
    command = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine'),
               str(linker), '/nologo', '/subsystem:console', '/machine:x86', '/incremental:no',
               '/out:' + windows_path(executable, environment),
               '/libpath:' + windows_path(msvc / 'VC/lib', environment),
               '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
               *[windows_path(obj, environment) for obj in objects], 'kernel32.lib', '/OPT:REF']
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
    print('script viewer update source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
