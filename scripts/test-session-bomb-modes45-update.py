#!/usr/bin/env python3
"""Run the Session bomb modes 4 and 5 update source protocol against the VC9 real CRT."""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/session-bomb-modes45-update'
    directory.mkdir(parents=True, exist_ok=True)
    sources = (
        'src/SessionBombModes45Update.cpp',
        'src/SessionBombMode5Area.cpp',
        'src/SessionRectangleSweepWrappers.cpp',
        'src/SceneAnimationPublishing.cpp',
        'src/AnimationVmLookup.cpp',
        'src/AnimationVmEvents.cpp',
        'src/RuntimeStateLeaves.cpp',
        'src/SecondaryDamageAreas.cpp',
        'src/SecondaryInstructionPresentation.cpp',
        'src/Random.cpp',
        'src/RecordPolarPairs.cpp',
        'src/AngleMath.cpp',
        'tests/session-bomb-modes45-update.cpp',
    )
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        if source.startswith('tests/'):
            output = directory / 'driver.obj'
        compile_source(ROOT / source, output,
                       ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc'])
        objects.append(output)
    executable = directory / 'session-bomb-modes45-update.exe'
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
        raise RuntimeError('Session bomb modes 4 and 5 update link failed: ' + linked.stdout)
    PEImage(executable)
    runtime = environment.copy()
    runtime['TH12_WINEPREFIX'] = str(ROOT / '.tools/wineprefix-runtime')
    runtime['WINEPREFIX'] = runtime['TH12_WINEPREFIX']
    completed = run([str(ROOT / 'scripts/run-headless-wine.sh'),
                     os.environ.get('WINE', 'wine'), str(executable)], environment=runtime)
    (directory / 'run.log').write_text(completed.stdout)
    if completed.returncode:
        raise RuntimeError('Session bomb modes 4 and 5 update source tests failed: ' + completed.stdout)
    print('Session bomb modes 4 and 5 update source protocols passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
