#!/usr/bin/env python3
"""Run the host update with VC9/i386, real CRT and observable boundary fixtures."""
import os
from pathlib import Path
from linked_image import PEImage
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/session-host-update'
    directory.mkdir(parents=True, exist_ok=True)
    objects = []
    for name in ('src/SessionHostUpdate.cpp', 'src/SessionRetainedCompletion.cpp',
                 'src/StageTween.cpp', 'src/StageEasing.cpp', 'tests/session-host-update.cpp'):
        output = directory / (Path(name).stem + '.obj')
        compile_source(ROOT / name, output, ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc'])
        objects.append(output)
    executable = directory / 'session-host-update.exe'
    executable.unlink(missing_ok=True)
    msvc = linker.parents[2]
    wine = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine')]
    linked = run([*wine, str(linker), '/nologo', '/subsystem:console', '/machine:x86',
                  '/incremental:no', '/out:' + windows_path(executable, environment),
                  '/libpath:' + windows_path(msvc / 'VC/lib', environment),
                  '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
                  *[windows_path(obj, environment) for obj in objects], 'kernel32.lib', '/OPT:REF'],
                 environment=environment)
    (directory / 'link.log').write_text(linked.stdout)
    if linked.returncode:
        raise RuntimeError(linked.stdout)
    PEImage(executable)
    runtime = environment.copy()
    runtime['TH12_WINEPREFIX'] = str(ROOT / '.tools/wineprefix-runtime')
    runtime['WINEPREFIX'] = runtime['TH12_WINEPREFIX']
    completed = run([*wine, str(executable)], environment=runtime)
    (directory / 'run.log').write_text(completed.stdout)
    if completed.returncode:
        raise RuntimeError(completed.stdout)
    print('session host update source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
