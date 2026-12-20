#!/usr/bin/env python3
"""Test retained-item worker paths with real VC9/i386 CRT and timer code.

The tested executable uses fixture animation and pickup effects; it contains
no diagnostic address anchors or original game code.
"""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/secondary-item-update'
    directory.mkdir(parents=True, exist_ok=True)
    sources = [
        'src/SecondaryItemUpdate.cpp', 'src/SecondaryItemUpdateCallback.cpp',
        'src/SecondaryItemAnimation.cpp', 'src/SecondaryItemEndingTransition.cpp',
        'src/SecondaryActorGeometry.cpp', 'src/SecondaryDropMath.cpp',
        'src/StageTween.cpp', 'src/StageTimerOffset.cpp',
        'src/StageEasing.cpp',
        'tests/secondary-item-update.cpp',
    ]
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, output, ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc'])
        objects.append(output)
    executable = directory / 'secondary-item-update.exe'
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
    print('secondary item update source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
