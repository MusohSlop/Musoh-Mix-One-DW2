#!/usr/bin/env python3
"""Check the local DW2 repository, reference, and runtime without starting a build."""

import argparse
import hashlib
import os
from pathlib import Path
import platform
import re
import shutil
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[2]
REFERENCE = Path('inputs/extracted/SLPM_620.05')
REFERENCE_SHA256 = 'e78b7c84f80a598af2366556139f2e0460dba63b6aed224aa785e91ec46a025e'


def runtime_files():
    ee = Path('tools/ee-gcc')
    variants = Path('tools/ee-gcc-variants')
    yield ee / 'qemu-i386'
    yield ee / 'runtime/usr/lib32/ld-linux.so.2'
    yield ee / 'ee/bin/as'
    yield variants / 'ee-gcc2.9-991111a/ee/bin/as'
    yield variants / 'ee-gcc2.9-991111-01/ee/bin/as'
    yield variants / 'ee-gcc2.9-990721/ee/bin/as'
    yield variants / 'ee-gcc2.96/ee/bin/as'
    yield variants / 'ee-gcc2.9-991111-01-swap/ee/bin/as'
    for location, version in (
        (ee, '2.9-ee-991111'),
        (variants / 'ee-gcc2.9-990721', '2.9-ee-990721'),
        (variants / 'ee-gcc2.9-991111-01', '2.9-ee-991111-01'),
        (variants / 'ee-gcc2.9-990721-divnop', '2.9-ee-990721'),
        (variants / 'ee-gcc2.9-990721-shortloop', '2.9-ee-990721'),
        (variants / 'ee-gcc2.9-990721-shortloop-recount', '2.9-ee-990721'),
        (variants / 'ee-gcc2.9-990721-olddor', '2.9-ee-990721'),
        (variants / 'ee-gcc2.9-990721-divnop-olddor', '2.9-ee-990721'),
    ):
        directory = location / 'lib/gcc-lib/ee' / version
        yield directory / 'cc1'
        yield directory / 'cc1plus'
    yield Path('tools/mips-binutils/runtime/usr/bin/mipsel-linux-gnu-objdump')


def host_errors():
    if platform.system() != 'Linux' or platform.machine() != 'x86_64':
        yield 'Use x86_64 Linux or an x86_64 WSL2 distribution.'
    try:
        libc = os.confstr('CS_GNU_LIBC_VERSION')
    except (AttributeError, OSError, ValueError):
        libc = None
    version = re.fullmatch(r'glibc (\d+)\.(\d+)(?:\.\d+)?', libc or '')
    if not version or tuple(map(int, version.groups())) < (2, 38):
        yield 'The pinned host binutils require glibc 2.38 or newer.'
    if sys.version_info < (3, 11):
        yield 'Use Python 3.11 or newer.'
    if not shutil.which('git'):
        yield 'Install git in the Linux environment.'
    cpp = shutil.which('cpp')
    if not cpp:
        yield 'Install cpp in the Linux environment.'
    elif subprocess.run([cpp, '-x', 'c++', '-P', '-'], input='', text=True,
                        capture_output=True, check=False).returncode:
        yield 'Install C++ preprocessing support (g++ on Ubuntu and Debian).'


def project_errors(root, full):
    for name in ('tools/check.py', 'tools/cc.py', 'functions.csv', 'status/ledger.json'):
        if not (root / name).is_file():
            yield f'Missing project file: {name}'
    for name in runtime_files():
        path = root / name
        if not path.is_file():
            yield f'Missing runtime file: {name}'
        elif not os.access(path, os.X_OK):
            yield f'Runtime file is not executable: {name}'
    elf = root / REFERENCE
    if not elf.is_file():
        yield f'Missing reference ELF: {REFERENCE}'
    elif sys.version_info >= (3, 11):
        try:
            with elf.open('rb') as stream:
                digest = hashlib.file_digest(stream, 'sha256').hexdigest()
            if digest != REFERENCE_SHA256:
                yield f'Reference SHA-256 mismatch: expected {REFERENCE_SHA256}, read {digest}'
        except OSError as exc:
            yield f'Could not read reference ELF: {exc}'
    if full and not (root / 'artifacts/sdk_assisted/dw2-sdk-matching/progress-sdk-assisted.json').is_file():
        yield 'Restore SDK-assisted snapshot 008 for the full census.'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, default=ROOT, help='restored repository directory')
    parser.add_argument('--full', action='store_true', help='also require the full census SDK inputs')
    args = parser.parse_args()
    repo = args.repo.resolve()
    errors = [*host_errors(), *project_errors(repo, args.full)]
    if shutil.which('git'):
        result = subprocess.run(['git', '-C', str(repo), 'rev-parse', 'HEAD'],
                                capture_output=True, text=True, check=False)
        if result.returncode:
            errors.append('The selected folder is not a restored Git checkout.')
    if errors:
        for error in errors:
            print(error, file=sys.stderr)
        return 1
    print(f'Preflight passed for {repo}')
    print(f'HEAD {result.stdout.strip()}')
    print(f'Reference SHA-256 {REFERENCE_SHA256}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
