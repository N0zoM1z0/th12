#!/usr/bin/env python3
"""Run the Session bomb mode1 motion source protocol against the VC9 real CRT."""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/session-bomb-mode1-motion'
    directory.mkdir(parents=True, exist_ok=True)
    sources = (
        'src/SessionBombMode1Motion.cpp',
        'src/SecondaryActorNearest.cpp',
        'src/SecondaryActorTrackingFlags.cpp',
        'src/SecondaryActorPositionAngle.cpp',
        'src/SecondaryActorPairLength.cpp',
        'src/AngleDifferenceCopies.cpp',
        'src/AngleMath.cpp',
        'src/SessionCenteredRectangle.cpp',
        'src/SecondaryInstructionPresentation.cpp',
        'src/SecondaryMotion.cpp',
        'src/SecondaryMotionMath.cpp',
        'src/SecondaryMotionAngle.cpp',
        'src/SecondaryMotionPolar.cpp',
        'src/StageTween.cpp',
        'src/StageEasing.cpp',
        'src/AnimationVmLookup.cpp',
        'tests/session-bomb-mode1-motion.cpp',
    )
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        if source.startswith('tests/'):
            output = directory / 'driver.obj'
        compile_source(ROOT / source, output,
                       ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc'])
        objects.append(output)
    executable = directory / 'session-bomb-mode1-motion.exe'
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
        raise RuntimeError('Session bomb mode1 motion link failed: ' + linked.stdout)
    PEImage(executable)
    runtime = environment.copy()
    runtime['TH12_WINEPREFIX'] = str(ROOT / '.tools/wineprefix-runtime')
    runtime['WINEPREFIX'] = runtime['TH12_WINEPREFIX']
    completed = run([str(ROOT / 'scripts/run-headless-wine.sh'),
                     os.environ.get('WINE', 'wine'), str(executable)], environment=runtime)
    (directory / 'run.log').write_text(completed.stdout)
    if completed.returncode:
        raise RuntimeError('Session bomb mode1 motion source tests failed: ' + completed.stdout)
    print('Session bomb mode1 motion source protocols passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
