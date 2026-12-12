#!/usr/bin/env python3
"""Run record travel, position, velocity and retarget controls with real providers."""
import os
from pathlib import Path
from linked_image import PEImage
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/session-actor-travel-control'
    directory.mkdir(parents=True, exist_ok=True)
    sources = (
        'src/SessionActorRecordTravelControl.cpp',
        'src/SessionActorRecordBounds.cpp',
        'src/RecordPolarPairs.cpp',
        'src/StageTimerOffset.cpp',
        'src/SessionActorRecordPositionControl.cpp',
        'src/SessionActorRecordVelocityControl.cpp',
        'src/SessionActorRecordAccelerationControl.cpp',
        'src/SessionActorRecordHomingControl.cpp',
        'src/SessionActorRecordWrapControl.cpp',
        'src/AngleDifferenceCopies.cpp',
        'src/SessionActorRecordRetargetControl.cpp',
        'src/SecondaryActorGeometry.cpp',
        'src/AngleMath.cpp',
        'src/SoundEffectEnqueue.cpp',
        'src/SessionActorRecordPolar.cpp',
        'src/StageTween.cpp',
        'src/StageEasing.cpp',
        'tests/secondary-actor-hook-leaves-sdk.cpp',
        'tests/session-actor-travel-control.cpp',
    )
    objects = []
    for source in sources:
        obj = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, obj, ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc', '/Oi'])
        objects.append(obj)
    exe = directory / 'session-actor-travel-control.exe'
    exe.unlink(missing_ok=True)
    msvc = linker.parents[2]
    wine = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine')]
    command = [*wine, str(linker), '/nologo', '/subsystem:console', '/machine:x86',
               '/incremental:no', '/out:' + windows_path(exe, environment),
               '/libpath:' + windows_path(msvc / 'VC/lib', environment),
               '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
               *[windows_path(obj, environment) for obj in objects], 'kernel32.lib', '/OPT:REF']
    linked = run(command, environment=environment)
    (directory / 'link.log').write_text(linked.stdout)
    if linked.returncode:
        raise RuntimeError('source-semantic executable link failed: ' + linked.stdout)
    PEImage(exe)
    runtime = environment.copy()
    runtime['TH12_WINEPREFIX'] = str(ROOT / '.tools/wineprefix-runtime')
    runtime['WINEPREFIX'] = runtime['TH12_WINEPREFIX']
    completed = run([*wine, str(exe)], environment=runtime)
    (directory / 'run.log').write_text(completed.stdout)
    if completed.returncode:
        raise RuntimeError('source-semantic examples failed: ' + completed.stdout)
    print('record travel, position, velocity and retarget examples passed (VC9 i386, real CRT and D3DX)')


if __name__ == '__main__':
    main()
