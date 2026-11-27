#!/usr/bin/env python3
"""Run bounded source-semantic examples with the pinned VC9 i386 compiler.

This executable contains the maintained sources, real CRT and synthetic test
inputs. SDK exports forward to Wine d3dx9_40; no owned provider is replaced.
It has no diagnostic address anchors or game files. It does not prove
original-game runtime equivalence, malformed-input safety or portability.
"""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/script-execution'
    directory.mkdir(parents=True, exist_ok=True)
    sources = [
        "src/SecondaryProgram.cpp",
        "src/SecondaryProgramFile.cpp",
        "src/SecondaryProgramExtension.cpp",
        "src/SecondaryScriptSupport.cpp",
        "src/SecondaryScriptValues.cpp",
        "src/SecondaryStackValues.cpp",
        "src/SecondaryThreadLifetime.cpp",
        "src/SecondaryManagerLifecycle.cpp",
        "src/ResourceFile.cpp",
        "src/RuntimeCritical.cpp",
        "src/ResourceTrace.cpp",
        "src/JoystickAcquireHook.cpp",
        "src/Archive.cpp",
        "src/ArchiveLookup.cpp",
        "src/ArchiveDecompress.cpp",
        "src/ByteCipher.cpp",
        "src/PbgLowLevelFileIO.cpp",
        "src/AnimationDocument.cpp",
        "src/AnimationChunk.cpp",
        "src/AnimationSprite.cpp",
        "src/AnimationTexture.cpp",
        "src/AnimationTransparentPixels.cpp",
        "src/AnimationDocumentSlots.cpp",
        "src/AnimationDocumentDestructor.cpp",
        "src/AnimationDocumentMark.cpp",
        "src/LogBuffer.cpp",
        "src/ErrorLog.cpp",
        "src/SecondaryScriptExecution.cpp",
        "src/SecondaryScriptFrame.cpp",
        "src/SecondaryThreadStart.cpp",
        "src/SecondaryScriptScheduling.cpp",
        "src/SecondaryScriptMath.cpp",
        "src/SecondaryScriptPolar.cpp",
        "src/SecondaryScriptTrace.cpp",
        "src/AngleMath.cpp",
        "tests/stage-execution-sdk.cpp",
        "tests/script-resources.cpp",
        "tests/script-execution.cpp"
    ]
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, output, ['/TP', '/DTH12_SCRIPT_EXECUTION_EXAMPLES', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc'])
        objects.append(output)
    executable = directory / 'script-execution.exe'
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
    print('installed script execution source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
