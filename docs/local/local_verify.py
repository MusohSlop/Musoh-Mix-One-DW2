#!/usr/bin/env python3
"""Verify a local DW2 source checkpoint with a persistent compiled-object cache.

The full-baseline and source-selection rules are those of tools/check_changed.py.
Every selected unit goes through the original checker, even when compilation can
be skipped. To resume after interruption, reuse --cache with a fresh --out.
"""
import argparse
import concurrent.futures
import contextlib
import hashlib
import io
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))

import check_changed

verify = check_changed.verify
ORIGINAL_SHA256 = 'e78b7c84f80a598af2366556139f2e0460dba63b6aed224aa785e91ec46a025e'
BUILD_ENV = {
    'PATH', 'LANG', 'LANGUAGE', 'TZ', 'SOURCE_DATE_EPOCH', 'COMPILER_PATH',
    'CPATH', 'C_INCLUDE_PATH', 'CPLUS_INCLUDE_PATH', 'OBJC_INCLUDE_PATH',
    'DEPENDENCIES_OUTPUT', 'SUNPRO_DEPENDENCIES',
}
BUILD_ENV_PREFIXES = ('LC_', 'LD_', 'QEMU_', 'GCC_', 'PYTHON')
BUILTIN_OR_EXTERNAL = re.compile(
    rb'\b(__DATE__|__TIME__|__TIMESTAMP__|__has_include|__has_embed)\b'
    rb'|#\s*(include_next|embed)\b|\.(incbin|include)\b'
)
COMPILER_SWITCH = re.compile(r'--flag=-f(?:no-)?(?:builtin|exceptions|expensive-optimizations|gcse|inline-functions|rerun-loop-opt|strength-reduce|strict-aliasing|thread-jumps)\Z')


def digest(data):
    return hashlib.sha256(data).hexdigest()


def fingerprint(value):
    return digest(json.dumps(value, sort_keys=True).encode())


def known_compile_args(args):
    args = iter(args)
    for arg in args:
        if arg == '--small-data':
            value = next(args, '')
            if not value.isdecimal():
                return False
        elif arg == '--language':
            if next(args, '') not in {'c', 'c++'}:
                return False
        elif arg in {'--language=c', '--language=c++'}:
            continue
        elif arg in {'--compiler-version', '--assembler-version'}:
            value = next(args, '')
            # Wine and its prefix are deliberately outside this cache protocol.
            if not re.fullmatch(r'2\.(?:9|10)-ee-[0-9A-Za-z-]+', value) or value in {
                '2.9-ee-991111b-r4', '2.9-ee-991111b',
            }:
                return False
        elif not (re.fullmatch(r'--opt=-O(?:[0-3sz])?', arg) or COMPILER_SWITCH.fullmatch(arg)):
            return False
    return True


def host_cpp_paths():
    cpp = shutil.which('cpp')
    if not cpp:
        return []
    result = subprocess.run([cpp, '-print-prog-name=cc1'], capture_output=True, text=True)
    cc1 = Path(result.stdout.strip())
    if result.returncode or not cc1.is_file():
        return []
    return [Path(cpp).resolve(), cc1.resolve()]


def setup_fingerprint():
    original_digest = verify.sha256(verify.ORIGINAL)
    if original_digest != ORIGINAL_SHA256:
        raise ValueError('original executable does not match the reference SHA-256')
    runtime = Path(os.environ.get('DW2_EE_TOOLCHAIN', verify.TOOLCHAIN)).resolve()
    variants = runtime.parent / 'ee-gcc-variants'
    runtime_files = [runtime / 'qemu-i386', runtime / 'ee/bin/as']
    runtime_files += list(runtime.glob('lib/gcc-lib/ee/*/cc1*'))
    runtime_files += list((runtime / 'runtime/usr/lib32').rglob('*'))
    runtime_files += list(variants.glob('*/lib/gcc-lib/ee/*/cc1*'))
    runtime_files += list(variants.glob('*/ee/bin/as'))
    tool_files = [Path(__file__), Path(check_changed.__file__), Path(verify.__file__),
                  ROOT / 'tools/cc.py', verify.COMPILE, verify.CHECK, ROOT / 'functions.csv']
    host_tools = host_cpp_paths()
    tracked = check_changed.git('ls-files', '-z', '--', 'include', 'src').split('\0')
    headers = [ROOT / name for name in tracked
               if Path(name).suffix in check_changed.HEADERS]
    files = {str(p): verify.sha256(p) for p in sorted(set(runtime_files + tool_files + host_tools))
             if p.is_file()}
    mutable_headers = False
    for path in headers:
        data = path.read_bytes()
        files[str(path)] = digest(data)
        mutable_headers |= bool(BUILTIN_OR_EXTERNAL.search(data))
    env = {name: value for name, value in os.environ.items()
           if name in BUILD_ENV or name.startswith(BUILD_ENV_PREFIXES)}
    platform = (sys.platform, sys.version, str(Path(sys.executable).resolve()),
                os.uname().machine if hasattr(os, 'uname') else '')
    return fingerprint([str(ROOT), str(runtime), platform, original_digest, env, files]), (
        bool(host_tools) and not mutable_headers
    )


def replace_file(path, data):
    """A cancelled or concurrent invocation must never expose a partial artifact."""
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as file:
        temporary = Path(file.name)
        try:
            file.write(data)
            file.flush()
            file.close()
            temporary.replace(path)
        finally:
            temporary.unlink(missing_ok=True)


class ObjectCache:
    def __init__(self, path, setup, cpp_cacheable, build):
        self.path = path
        self.setup = setup
        self.cpp_cacheable = cpp_cacheable
        self.cold_build = build
        self.counts = dict(hits=0, misses=0, bypassed=0)
        self.lock = threading.Lock()

    def count(self, kind):
        with self.lock:
            self.counts[kind] += 1

    def build(self, unit, out):
        src = Path(unit['source'])
        data = src.read_bytes()
        tool = unit['build']['tool']
        if (tool not in {'cc', 'compile'} or (tool == 'cc' and not self.cpp_cacheable)
                or not known_compile_args(unit['build']['args']) or BUILTIN_OR_EXTERNAL.search(data)):
            self.count('bypassed')
            return self.cold_build(unit, out)
        binding = unit.get('bindings')
        key = fingerprint([self.setup, str(src), digest(data), unit['build'], unit['functions'],
                           unit['check'], str(binding), verify.sha256(binding) if binding else None])
        cached = self.path / (key + '.o')
        stamp = self.path / (key + '.sha256')
        try:
            obj = cached.read_bytes()
            valid = obj.startswith(b'\x7fELF') and digest(obj) == stamp.read_text().strip()
        except (OSError, UnicodeError):
            valid = False
        if valid:
            target = out / 'obj' / (verify.safe(unit['id']) + '.o')
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(obj)
            self.count('hits')
            return target, None
        self.count('misses')
        target, error = self.cold_build(unit, out)
        if error is None:
            obj = target.read_bytes()
            try:
                replace_file(cached, obj)
                replace_file(stamp, (digest(obj) + '\n').encode())
            except OSError as exc:
                print(f'could not retain cached object for {unit["id"]}: {exc}', file=sys.stderr)
        return target, error


def run_verifier(base, out, cache, jobs):
    """Reuse the original selection, include checks, regression guard, and reporting.

    Workers launch only when the original loop asks for its first unit, after all
    selection and dependency checks. The core verifier still reads their results
    in original unit order and remains responsible for every acceptance decision.
    """
    select = check_changed.select
    load_wave = verify.load_wave
    check_unit = verify.check_unit
    saved_build, saved_subprocess, saved_toolchain = verify.build, verify.subprocess, verify.TOOLCHAIN
    selected = set()
    units = []
    futures = {}
    executor = concurrent.futures.ThreadPoolExecutor(max_workers=jobs)

    def remember_selection(*args):
        before, current, targets = select(*args)
        selected.update(targets)
        return before, current, targets

    def remember_units(*args):
        result, warnings = load_wave(*args)
        units.extend(unit for unit in result if unit['sidecar'] in selected)
        return result, warnings

    def queued_check(unit, output, inventory):
        if not futures:
            for candidate in units:
                future = executor.submit(check_unit, dict(candidate), output, inventory)
                futures[candidate['id']] = future
        return futures[unit['id']].result()

    capture = io.StringIO()
    fresh = not out.exists() or (out.is_dir() and not any(out.iterdir()))
    try:
        check_changed.select = remember_selection
        verify.load_wave = remember_units
        verify.check_unit = queued_check
        verify.build = cache.build
        with contextlib.redirect_stdout(capture):
            status = check_changed.main(['--base', base, '--out', str(out)])
    finally:
        executor.shutdown(wait=True, cancel_futures=True)
        check_changed.select = select
        verify.load_wave, verify.check_unit = load_wave, check_unit
        verify.build, verify.subprocess, verify.TOOLCHAIN = saved_build, saved_subprocess, saved_toolchain
    report = json.loads(capture.getvalue())
    report['local_cache'] = dict(cache.counts, jobs=jobs)
    rendered = json.dumps(report, indent=2) + '\n'
    if fresh and (out / 'report.json').is_file():
        replace_file(out / 'report.json', rendered.encode())
    print(rendered, end='')
    return status


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', required=True, help='committed full-verification baseline')
    parser.add_argument('--out', required=True, type=Path, help='fresh report and object directory')
    parser.add_argument('--cache', required=True, type=Path, help='persistent cache directory outside the checkout')
    parser.add_argument('--jobs', default=2, type=int, choices=range(1, 4), help='parallel units (default 2)')
    args = parser.parse_args()
    out, cache = args.out.resolve(), args.cache.resolve()
    if cache.is_relative_to(ROOT) or ROOT.is_relative_to(cache):
        parser.error('--cache must be outside the checkout and not contain it')
    if out.is_relative_to(cache) or cache.is_relative_to(out):
        parser.error('--cache and --out must be separate directories')
    try:
        setup, cpp_cacheable = setup_fingerprint()
        cache.mkdir(parents=True, exist_ok=True)
        objects = ObjectCache(cache, setup, cpp_cacheable, verify.build)
        return run_verifier(args.base, out, objects, args.jobs)
    except (ValueError, OSError, subprocess.CalledProcessError) as exc:
        print(f'local verification: {exc}', file=sys.stderr)
        return 2


if __name__ == '__main__':
    sys.exit(main())
