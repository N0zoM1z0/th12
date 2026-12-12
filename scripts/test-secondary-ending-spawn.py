#!/usr/bin/env python3
"""Check ending startup and retirement with real lookup, timers and sound."""
import os
from pathlib import Path
from linked_image import PEImage
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/secondary-ending-spawn'
    directory.mkdir(parents=True, exist_ok=True)
    sources = ['src/SecondaryEndingSpawn.cpp', 'src/SecondaryEndingUpdate.cpp',
               'src/SessionValueAnimationSpriteBank.cpp', 'src/SceneAnimationPublishing.cpp',
               'src/AnimationVmLookup.cpp', 'src/SoundEffectEnqueue.cpp',
               'src/StageTween.cpp', 'src/StageEasing.cpp', 'tests/secondary-ending-spawn.cpp']
    objects = []
    for source in sources:
        obj = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, obj, ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc', '/Oi'])
        objects.append(obj)
    exe = directory / 'secondary-ending-spawn.exe'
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
        raise RuntimeError('source fixture link failed: ' + linked.stdout)
    PEImage(exe)
    runtime = environment.copy()
    runtime['TH12_WINEPREFIX'] = str(ROOT / '.tools/wineprefix-runtime')
    runtime['WINEPREFIX'] = runtime['TH12_WINEPREFIX']
    completed = run([*wine, str(exe)], environment=runtime)
    (directory / 'run.log').write_text(completed.stdout)
    if completed.returncode:
        raise RuntimeError('ending startup examples failed: ' + completed.stdout)
    print('secondary ending startup examples passed (VC9 i386, real lookup, sound queue and locks)')


if __name__ == '__main__':
    main()
