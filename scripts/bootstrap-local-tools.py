#!/usr/bin/env python3
"""Attach existing tool payloads and create TH12-owned runtime configuration."""
from pathlib import Path
import argparse
import json
import subprocess
import uuid

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-repository', required=True, type=Path,
                        help='existing VC9 reconstruction repository with provisioned .tools')
    args = parser.parse_args()
    source = args.from_repository.expanduser().resolve(strict=True) / '.tools'
    destination = ROOT / '.tools'
    destination.mkdir(exist_ok=True)
    selections = {name: (source / name).resolve(strict=True)
                  for name in ['ghidra', 'jdk', 'capstone', 'msvc900', 'winbind', 'factory-runtime.py']}
    for name, payload in selections.items():
        output = destination / name
        if output.exists() or output.is_symlink():
            if output.resolve(strict=True) != payload:
                raise ValueError(f'refusing to replace existing selection: {output}')
        else:
            output.symlink_to(payload, target_is_directory=payload.is_dir())
    spec_path = destination / 'shared-runtimes.json'
    if spec_path.exists():
        spec = json.loads(spec_path.read_text())
        if spec['repository_id'] != 'th12' or spec['wine_prefix'] != '.tools/wineprefix-msvc900':
            raise ValueError('existing runtime configuration belongs to another target')
    else:
        spec_path.write_text(json.dumps(dict(schema_version=1, repository_id='th12',
            owner_token=uuid.uuid4().hex, ghidra='ghidra_12.1.3_PUBLIC',
            jdk='jdk-21.0.12.1+1', wine_prefix='.tools/wineprefix-msvc900',
            wine_arch='win32'), indent=2) + '\n')
    binaries = destination / 'factory-bin'
    binaries.mkdir(exist_ok=True)
    for tool in ['wine', 'winepath', 'wineserver', 'java', 'analyzeHeadless']:
        selected = {'analyzeHeadless': 'ghidra'}.get(tool, tool)
        extra = 'extra=()\nif [[ -n "${WINEPREFIX:-}" ]]; then extra=(--prefix "$WINEPREFIX"); fi\n' if tool.startswith('wine') else 'extra=()\n'
        content = '#!/usr/bin/env bash\nset -euo pipefail\nrepo_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)\n' + extra
        content += f'exec "$repo_root/scripts/shared_runtime.py" "${{extra[@]}}" {selected} -- "$@"\n'
        output = binaries / tool
        if output.exists() and output.read_text() != content:
            raise ValueError(f'refusing to replace existing runtime wrapper: {output}')
        output.write_text(content)
        output.chmod(0o755)
    for script, arguments in [('verify-analysis-tools.py', []), ('bootstrap-ntlm-auth.py', ['--check']),
                              ('verify-toolchain.py', ['--check'])]:
        subprocess.run([str(ROOT / 'scripts/repo-python'), str(ROOT / 'scripts' / script), *arguments],
                       cwd=ROOT, check=True)
    print('TH12 tool selections ready; compiler and runtime prefixes remain repository-owned')


if __name__ == '__main__':
    main()
