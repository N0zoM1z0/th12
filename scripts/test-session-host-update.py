#!/usr/bin/env python3
"""Run selected host/retained source examples with VC9/i386 and the real CRT."""
import argparse
import os
from pathlib import Path
from linked_image import PEImage
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    examples = parser.add_mutually_exclusive_group()
    examples.add_argument('--retained-interpreter', action='store_true')
    examples.add_argument('--host-drawing', action='store_true')
    args = parser.parse_args()
    sources = ['src/SessionRetainedCompletion.cpp', 'src/StageTween.cpp', 'src/StageEasing.cpp']
    if args.retained_interpreter:
        name = 'session-retained-animation-execution'
        sources += ['src/SessionRetainedAnimationExecution.cpp', 'src/SessionRetainedAnimationTick.cpp',
                    'src/StageTimerOffset.cpp',
                    'src/EndingMessageDecode.cpp', 'src/AnimationVmOffsetById.cpp',
                    'src/AnimationVmSpriteById.cpp', 'src/SessionGrazeValue.cpp',
                    'src/SessionScore.cpp', 'src/MainRuntimeMode.cpp']
    elif args.host_drawing:
        name = 'session-host-drawing'
        sources = ['src/SessionHostDrawing.cpp', 'src/AsciiQueuedGroupedNumber.cpp',
                   'src/AsciiTextQueue.cpp', 'src/SessionDistortionBestTime.cpp',
                   'src/SessionDistortionTimingCode.cpp']
    else:
        name = 'session-host-update'
        sources.append('src/SessionHostUpdate.cpp')
    sources.append(f'tests/{name}.cpp')
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests' / name
    directory.mkdir(parents=True, exist_ok=True)
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, output, ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc'])
        objects.append(output)
    executable = directory / f'{name}.exe'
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
    print(f'{name}: source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
