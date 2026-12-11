#!/usr/bin/env python3
"""Run bounded source-semantic examples with the pinned VC9 i386 compiler.

This executable contains the maintained sources, real CRT and synthetic test
inputs. It has no diagnostic address anchors or game files. It does not prove
original-game runtime equivalence, malformed-input safety or portability.
"""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/session-script-preview'
    directory.mkdir(parents=True, exist_ok=True)
    sources = ['src/SessionScriptPreview.cpp', 'src/SessionScriptPreviewLifetime.cpp',
               'src/SessionFileNameList.cpp', 'src/MenuSelection.cpp', 'src/RuntimeWorker.cpp',
               'src/RuntimeWorkerLifetime.cpp', 'src/RuntimeWorkerStart.cpp', 'src/MainRuntimeMode.cpp',
               'src/ChainRegistration.cpp', 'src/ChainRemove.cpp', 'src/ScriptTestDrawing.cpp',
               'src/AsciiSmallText.cpp', 'src/AsciiTextQueue.cpp', 'src/AnimationDocumentDestructor.cpp',
               'src/AnimationDocumentMark.cpp', 'src/SecondaryScriptScheduling.cpp', 'src/SecondaryManagerFactory.cpp',
               'src/SecondaryManagerLifecycle.cpp', 'src/SecondaryProgram.cpp', 'src/SecondaryScriptSupport.cpp',
               'src/ResourceFile.cpp', 'src/RuntimeCritical.cpp', 'tests/session-script-preview.cpp']
    objects = []
    # Reuse only objects whose full source/header and compiler-profile inputs
    # are unchanged, so retrying the focused fixture does not rebuild all TUs.
    from hashlib import sha256
    profile = ['/TP', '/O2', '/Ob1', '/MT', '/EHsc', '/Isrc']
    headers = sorted((ROOT / 'src').glob('*.hpp'))
    header_hash = sha256(b''.join(p.read_bytes() for p in headers)).hexdigest()
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        identity = sha256((ROOT / source).read_bytes() + header_hash.encode() + repr(profile).encode()
                          + (ROOT / 'config/tools.lock.toml').read_bytes()).hexdigest()
        stamp = output.with_suffix('.sha256')
        if not output.is_file() or not stamp.is_file() or stamp.read_text() != identity:
            compile_source(ROOT / source, output, profile)
            stamp.write_text(identity)
        objects.append(output)
    executable = directory / 'session-script-preview.exe'
    executable.unlink(missing_ok=True)
    msvc = linker.parents[2]
    command = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine'),
               str(linker), '/nologo', '/subsystem:console', '/machine:x86', '/incremental:no',
               '/out:' + windows_path(executable, environment),
               '/libpath:' + windows_path(msvc / 'VC/lib', environment),
               '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
               *[windows_path(obj, environment) for obj in objects], 'kernel32.lib']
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
    print('script preview source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
