#!/usr/bin/env python3
"""Run actual base-construction/unlink source examples with the VC9 real CRT.

This is not native family construction or original/reconstructed equivalence.
No concrete virtual override, owned vtable or game provider is replaced.
"""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/laser-data-construction'
    directory.mkdir(parents=True, exist_ok=True)
    objects = []
    for source in ('src/LaserDataConstruction.cpp', 'src/LaserDataDefaults.cpp',
                   'tests/laser-data-construction.cpp'):
        output = directory / (Path(source).stem + '.obj')
        # Keep the driver distinct from the reconstructed owners.
        if source.startswith('tests/'):
            output = directory / 'driver.obj'
        compile_source(ROOT / source, output,
                       ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc'])
        objects.append(output)
    executable = directory / 'laser-data-construction.exe'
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
        raise RuntimeError('source example link failed: ' + linked.stdout)
    PEImage(executable)
    runtime = environment.copy()
    runtime['TH12_WINEPREFIX'] = str(ROOT / '.tools/wineprefix-runtime')
    runtime['WINEPREFIX'] = runtime['TH12_WINEPREFIX']
    completed = run([str(ROOT / 'scripts/run-headless-wine.sh'),
                     os.environ.get('WINE', 'wine'), str(executable)], environment=runtime)
    (directory / 'run.log').write_text(completed.stdout)
    if completed.returncode:
        raise RuntimeError('source examples failed: ' + completed.stdout)
    print('laser base construction/unlink source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
