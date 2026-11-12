#!/usr/bin/env python3
"""Run preserved EE GCC frontend and assembler under local QEMU; no source rewriting.
Defaults preserve the original C / -O2 / -G0 / assembler-default profile.
"""
import argparse
import hashlib
import os
import pathlib
import subprocess

# Assemblers outside the default runtime: variant directory and, where pinned,
# the SHA-256 the executable must have (checked before every use).
EXTRA_ASSEMBLERS = {
    # GNU assembler 2.10-ee-001003-1, unmodified, from decompme ee-gcc2.96.tar.xz;
    # see tools/ee-gcc-variants/PROVENANCE-001003.json. Encodes VSQRT like the original.
    '2.10-ee-001003-1': ('ee-gcc2.96', 'b8cfdb6ecb6931642914020f92a62e653378f57230eed4895f69afa050d47b5e'),
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source')
    parser.add_argument('-o', required=True)
    parser.add_argument('--opt', default='-O2')
    parser.add_argument('--flag', action='append', default=[], help='Extra frontend flag; use --flag=-OPTION')
    parser.add_argument('--small-data', type=int, default=0, metavar='N', help='Pass -G N to both frontend and assembler (default: 0)')
    parser.add_argument('--language', choices=('c', 'c++'), default='c')
    parser.add_argument('--compiler-version', choices=('2.9-ee-991111', '2.9-ee-990721', '2.9-ee-991111-01'), default='2.9-ee-991111', help='Explicit preserved frontend build')
    parser.add_argument('--assembler-version', choices=('2.9-ee-991111','2.9-ee-991111a','2.9-ee-991111-01', *EXTRA_ASSEMBLERS), default='2.9-ee-991111', help='Explicit preserved assembler; default remains unchanged')
    parser.add_argument('--asm-flag', action='append', default=[], help='Extra assembler flag; use --asm-flag=-OPTION')
    parser.add_argument('--keep-asm', action='store_true')
    args = parser.parse_args()
    if args.small_data < 0:
        parser.error('--small-data must be nonnegative')
    root = pathlib.Path(os.environ.get('DW2_EE_TOOLCHAIN', pathlib.Path(__file__).resolve().parent)).resolve()
    runner = [str(root/'qemu-i386'), str(root/'runtime/usr/lib32/ld-linux.so.2'), '--library-path', str(root/'runtime/usr/lib32')]
    source = pathlib.Path(args.source).resolve()
    output = pathlib.Path(args.o).resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    assembly = output.with_suffix('.s')
    frontend = 'cc1plus' if args.language == 'c++' else 'cc1'
    frontend_directory = root/'lib/gcc-lib/ee/2.9-ee-991111' if args.compiler_version == '2.9-ee-991111' else root.parent/'ee-gcc-variants'/('ee-gcc'+args.compiler_version.replace('2.9-ee-', '2.9-'))/'lib/gcc-lib/ee'/args.compiler_version
    subprocess.run(runner + [str(frontend_directory/frontend), '-quiet', args.opt, '-G', str(args.small_data), *args.flag, str(source), '-o', str(assembly)], check=True)
    if args.assembler_version in EXTRA_ASSEMBLERS:
        variant, digest = EXTRA_ASSEMBLERS[args.assembler_version]
        assembler = root.parent/'ee-gcc-variants'/variant/'ee/bin/as'
        if hashlib.sha256(assembler.read_bytes()).hexdigest() != digest:
            raise SystemExit('assembler %s does not have its pinned SHA-256' % assembler)
    else:
        assembler = root/'ee/bin/as' if args.assembler_version == '2.9-ee-991111' else root.parent/'ee-gcc-variants'/('ee-gcc'+args.assembler_version.replace('2.9-ee-', '2.9-'))/'ee/bin/as'
    subprocess.run(runner + [str(assembler), '-G', str(args.small_data), *args.asm_flag, '-o', str(output), str(assembly)], check=True)
    if not args.keep_asm:
        assembly.unlink()


if __name__ == '__main__':
    main()
