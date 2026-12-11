#!/usr/bin/env python3
"""Preprocess a source with the project headers, then compile it with tools/ee-gcc/compile.py.

    python3 tools/cc.py SRC -o OBJ [-I DIR] [-D NAME[=VALUE]] [compile.py flags...]

Runs `cpp -P -undef -nostdinc -I<root>/include [-I...] [-D...]` on SRC, writes the result next to
OBJ (OBJ with suffix .i, or .ii for --language c++), and passes it unchanged to compile.py together
with every remaining flag. compile.py and its defaults are not modified; this wrapper only resolves
#include/#define so that shared headers (include/ee_macros.h) can be used. Exit status is that of
the failing step (cpp or compile.py).
"""
import argparse
import pathlib
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
COMPILE = ROOT / 'tools' / 'ee-gcc' / 'compile.py'


def preprocess(source, output, include_dirs=(), defines=()):
    command = ['cpp', '-P', '-undef', '-nostdinc', '-I', str(ROOT / 'include')]
    for directory in include_dirs:
        command += ['-I', str(directory)]
    for define in defines:
        command.append('-D' + define)
    command += [str(source), '-o', str(output)]
    return subprocess.run(command).returncode


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('source', type=pathlib.Path)
    parser.add_argument('-o', required=True, type=pathlib.Path)
    parser.add_argument('-I', dest='include', action='append', default=[], type=pathlib.Path)
    parser.add_argument('-D', dest='define', action='append', default=[])
    args, rest = parser.parse_known_args(argv)
    language_cxx = '--language=c++' in rest or any(
        a == '--language' and b == 'c++' for a, b in zip(rest, rest[1:]))
    output = args.o.resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    preprocessed = output.with_suffix('.ii' if language_cxx else '.i')
    code = preprocess(args.source, preprocessed, args.include, args.define)
    if code:
        return code
    return subprocess.run([sys.executable, str(COMPILE), str(preprocessed), '-o', str(output), *rest]).returncode


if __name__ == '__main__':
    sys.exit(main())
