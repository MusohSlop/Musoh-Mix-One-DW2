#!/usr/bin/env python3
"""Run preserved EE GCC frontend and assembler under local QEMU; no source rewriting.
Defaults preserve the original C / -O2 / -G0 / assembler-default profile.
The opt-in 991111b/r4 Windows tools run under wine (see WINE_TOOLS).
"""
import argparse
import hashlib
import os
import pathlib
import shutil
import subprocess
import tempfile

# Assemblers outside the default runtime: variant directory and, where pinned,
# the SHA-256 the executable must have (checked before every use).
EXTRA_ASSEMBLERS = {
    # GNU assembler 2.10-ee-001003-1, unmodified, from decompme ee-gcc2.96.tar.xz;
    # see tools/ee-gcc-variants/PROVENANCE-001003.json. Encodes VSQRT like the original.
    '2.10-ee-001003-1': ('ee-gcc2.96', 'b8cfdb6ecb6931642914020f92a62e653378f57230eed4895f69afa050d47b5e'),
}

# Frontends rebuilt from source (opt-in): static i386 cc1 and cc1plus built from GirianSeed/ee-gcc tag
# src-2.9-ee-990721 plus the patches listed in tools/ee-gcc-variants/PROVENANCE-990721-rebuilt.json.
# Variant directory and, per frontend, the SHA-256 the executable must have (checked before every use).
REBUILT_FRONTENDS = {
    # 990721 code generation; div.s/sqrt.s/rsqrt.s carry the 991111-01 "nop; nop" prefix.
    '2.9-ee-990721-divnop': ('ee-gcc2.9-990721-divnop', {
        'cc1': 'b25eef592df5b9b13009d34263f629cc866d923503edd87b28b110d4e6bd00af',
        'cc1plus': '9e95295a9fa9b6aab8bdf172cce0b5afbf3ad1f9f1e2d9f5c848c607a7a32fa3'}),
    # As -divnop, plus R5900 short-loop padding before sched1 (status/toolchain_b.md, class B).
    '2.9-ee-990721-shortloop': ('ee-gcc2.9-990721-shortloop', {
        'cc1': '66fa59e1f1e833135b96244979967bd69347e91c6949e7419674aa0887482304',
        'cc1plus': '5675451933a52e975cc59286d4ad5b46eaee455f2cae1b741cc9833f31aae000'}),
    '2.9-ee-990721-shortloop-recount': ('ee-gcc2.9-990721-shortloop-recount', {
        'cc1': 'f679158f7340d9149555e15c8464cab20cc783a3641042746504d3098a32c1d3',
        'cc1plus': '175a95dc12f927561ff47d66f040cdf71bea03c20408802e7acf399c786e44a9'}),
    # Plain 990721 with 07-reload-olddor.patch and 08-reload-inout.patch: an inherited input reload
    # deletes the earlier output-reload store only through a spill register (07), and neither a
    # combined input-output reload nor the inoperative half combine_reloads leaves deletes it (08),
    # and an equivalent register that the insn's own output lands in still gets its input reload (11);
    # 12 refuses reg_last_reload_reg inheritance of a register that is the insn's own output,
    # and 13 still records the fresh reload when its input is a constant; 14 extends 11 to an
    # equivalent register that is neither live before the insn nor a spill register.
    '2.9-ee-990721-olddor': ('ee-gcc2.9-990721-olddor', {
        'cc1': '1f9131176ce48f36784944b3edf625486328a3b445d5f0e76ea124ea2929e332',
        'cc1plus': '68b3ddff953ddd054437b20f1d5720f2b13d9402b57b2581d3405fa69edafb5b'}),
    # As -olddor, plus the -divnop div.s/sqrt.s/rsqrt.s "nop; nop" prefix.
    '2.9-ee-990721-divnop-olddor': ('ee-gcc2.9-990721-divnop-olddor', {
        'cc1': '15abc0e8922a89ca2e1e775e29bfc66a716d74fbfbe307a9764d803501904bf5',
        'cc1plus': '22f4a650b199eb33b07301e8aafed7e29a8ca8b2e0fa84e24738f2ea4e97488c'}),
    # -divnop plus the historical 4 November 1999 reload fix (15, reload_reg_free_for_value_p refuses a
    # register in reload_reg_used); none of the reconstructed rules 07 to 14.
    '2.9-ee-990721-divnop-1104': ('ee-gcc2.9-990721-divnop-1104', {
        'cc1': 'a83855ee2ca82663d96e2ec76a45f7b9bbd6e1211459a84c730e99454397e417',
        'cc1plus': 'd7db602a7edb652115015f627b8fef439d27521b15805578c670ffc35d8cfe35'}),
    # -divnop-1104 plus 16 (a reconstruction for zero-byte FAKEMATCH asm devices, not historical): after
    # reload an asm with an empty template takes no sched2 issue slot.
    '2.9-ee-990721-divnop-1104-easm': ('ee-gcc2.9-990721-divnop-1104-easm', {
        'cc1': 'a29f16b2b10e29ce230cb96e208647c91c10745d333d3bd3f75cdf1ef6d76a2f',
        'cc1plus': 'd0ff6b8514ec38b34818e51aeae00255df2044a5991a44dc22ebed05fa8761f1'}),
    # As -easm, plus 16b: every empty-template asm is deleted at the start of sched2, so it orders
    # only the passes before reload (sched1, local and global allocation).
    '2.9-ee-990721-divnop-1104-easmdel': ('ee-gcc2.9-990721-divnop-1104-easmdel', {
        'cc1': '301d5d10d8445b7258451fd60a7bfaf576b0640218c30a3340cda363be3d01e9',
        'cc1plus': '83dd0738b886b1f4bff7282aa7db58a2b2c88b6325c9420078fe1a0ee188220c'}),
    # -divnop-1104 plus 17 (reconstruction): before reload a non-volatile empty-template asm on pseudo operands
    # (outputs also inputs) takes no part in sched1 except that it stays after its operands' setters: it stays right
    # after the insn before it, readers move across it; after reload it is scheduled as stock (deps and a slot).
    # 17b: flow never deletes such an asm as dead (its outputs may be unused afterwards).
    '2.9-ee-990721-divnop-1104-eglue': ('ee-gcc2.9-990721-divnop-1104-eglue', {
        'cc1': '6d8d86ff2d558eb8a094dc976bf0ff9e3c6835cf489d799b45b26322035b9a3c',
        'cc1plus': '4d286a621393c4b81e03c7ba35c9523f019c95865c2b33b8fa1bfd1502afa52e'}),
    # As -eglue, plus 16: after reload every empty-template asm takes no sched2 issue slot (deps kept).
    '2.9-ee-990721-divnop-1104-eglue-easm': ('ee-gcc2.9-990721-divnop-1104-eglue-easm', {
        'cc1': 'a5a7e7743f36adec55ad9e6cb87421a6022ee032d6282ba66aef77262fce0e63',
        'cc1plus': 'b28793ccbfe89c8e03bce11451ae47061e81ad5bb5a0a1a9d8508ce03d254866'}),
    # -eglue plus 17c (reconstruction): such an asm is taken out of the insn chain for sched1 (its deaths go to the
    # insn before it that reads the register last; that insn stays after the asm operands' setters) and put back right
    # after the insn before it once sched1 is done, so allocation, reload and sched2 see it there. 17d: an output-less
    # empty asm with register inputs, asm("" :: "r"(v)), is no scheduling barrier and is taken out of sched1 too.
    '2.9-ee-990721-divnop-1104-edetach': ('ee-gcc2.9-990721-divnop-1104-edetach', {
        'cc1': '6c1a87180996b993727b5a0410ad20264026c9c9594ad3bde286df143a06378c',
        'cc1plus': 'a38939939abe3898a2f1b55ccd0c19b46ea3fb12cf45a0ff3b23be7af200b408'}),
    # As -edetach, plus 16: after reload every empty-template asm takes no sched2 issue slot (deps kept).
    '2.9-ee-990721-divnop-1104-edetach-easm': ('ee-gcc2.9-990721-divnop-1104-edetach-easm', {
        'cc1': '7e0b094cb42c3b9f0efb45ba8efbca63441a39a073a57175572b246ebbb98c3c',
        'cc1plus': 'ef861ac1e699f0b4eb7303463b3a1955a23343f518e5e08ec4bc15076a618a84'}),
    # As -edetach-easm, plus 16b: every empty-template asm (17c's reattached ones too) is deleted at the start of
    # sched2, so it orders only the passes before reload; before reload it is -edetach.
    '2.9-ee-990721-divnop-1104-edetach-easmdel': ('ee-gcc2.9-990721-divnop-1104-edetach-easmdel', {
        'cc1': '11af285ee5efa354b2f2424f8443f38e50fb22414423cacf4e2524264ae59ced',
        'cc1plus': 'de3e09a545903ae24196d4aff0f4a0fc26ab419454db30eb0ae9ef7ff7b19740'}),
}

# Assemblers rebuilt from source (opt-in): static i386 GNU as built from GirianSeed/ee-gcc tag
# src-2.9-ee-991111-01 plus patches; see tools/ee-gcc-variants/PROVENANCE-990721-rebuilt.json.
REBUILT_ASSEMBLERS = {
    # 991111-01/991111a gas (short-loop padding, FP-compare hazard NOP) with its reorder-mode
    # branch swap enabled: the "prev_pinfo && INSN_SYNC" test reads "prev_pinfo & INSN_SYNC".
    '2.9-ee-991111-01-swap': ('ee-gcc2.9-991111-01-swap', '763870773ae611bcb60110bc4508078a9bce0c5eeb00a8883d7c4f4b581dbff7'),
}

# Unmodified Windows PE tools from decompme ee-gcc2.9-991111.tar.gz (cc1 reports 2.9-ee-991111b/r4);
# see tools/ee-gcc-variants/PROVENANCE-991111b-r4.json. Every use is checked against these pins,
# and the verified bytes are what wine executes.
WINE_VARIANT = 'ee-gcc2.9-991111b-r4'
WINE_TOOLS = {
    'cc1': ('lib/gcc-lib/ee/2.9-ee-991111/cc1.exe', '124f7c6870b7facbaecbc51f0b87c0aad46db5f6ed491c21638e1da991e45be5'),
    'cc1plus': ('lib/gcc-lib/ee/2.9-ee-991111/cc1plus.exe', '65b5134f24377544bb2e5d1d2dd3436807cc50ce2ce77d759e4fca1add18f9a4'),
    # GNU assembler 2.9-ee-991111b.
    'as': ('ee/bin/as.exe', '7f504e571215fead2a15a14520bd22dc13507a1f13b479ca8c06a165f4a886a4'),
    # SN Systems ps2eeas 1.9.25.758: GNU syntax, small-data option is one word (-G<size>).
    'Ps2EeAs': ('ee/bin/Ps2EeAs.exe', 'cb5adda955e64626564212ef7e0c1434708c4e1ef423344a92ec8033306ed3aa'),
}
WINE_FRONTENDS = ('2.9-ee-991111b-r4',)
WINE_ASSEMBLERS = {'2.9-ee-991111b': 'as', 'sn-ps2eeas': 'Ps2EeAs'}
WINE_TIMEOUT = 300


def wine_environment():
    env = dict(os.environ)
    prefix = os.environ.get('DW2_WINEPREFIX') or os.environ.get('WINEPREFIX')
    if not prefix:
        candidate = pathlib.Path(__file__).resolve().parents[3] / 'wineprefix'
        if candidate.is_dir():
            prefix = str(candidate)
    if prefix:
        env['WINEPREFIX'] = prefix
    env['WINEDEBUG'] = '-all'
    # No Mono/Gecko installer prompts, no desktop integration, no windows.
    env['WINEDLLOVERRIDES'] = 'mscoree,mshtml=;winemenubuilder.exe=d'
    for name in ('DISPLAY', 'WAYLAND_DISPLAY'):
        env.pop(name, None)
    return env


class Wine:
    """Runs pinned Windows tools, staged in a private short directory, with translated absolute paths."""

    def __init__(self, variant_root):
        self.root = variant_root
        self.env = None
        self.folder = None

    def path(self, path):
        path = os.path.abspath(str(path))
        prefix = pathlib.Path(self.env.get('WINEPREFIX') or os.path.expanduser('~/.wine'))
        if os.path.realpath(prefix / 'dosdevices' / 'z:') == '/':
            return 'Z:' + path.replace('/', '\\')
        result = subprocess.run(['winepath', '-w', path], env=self.env, stdin=subprocess.DEVNULL,
                                capture_output=True, text=True, timeout=WINE_TIMEOUT)
        if result.returncode or not result.stdout.strip():
            raise SystemExit('winepath could not translate %s' % path)
        return result.stdout.strip().splitlines()[-1]

    def tool(self, name):
        if self.env is None:
            self.env = wine_environment()
        relative, digest = WINE_TOOLS[name]
        source = self.root / relative
        data = source.read_bytes()
        if hashlib.sha256(data).hexdigest() != digest:
            raise SystemExit('wine tool %s does not have its pinned SHA-256' % source)
        if self.folder is None:
            # Short path: Ps2EeAs recurses into a stack overflow when its own module path is >= 80 characters.
            self.folder = tempfile.mkdtemp(prefix='dw2w', dir='/tmp' if os.path.isdir('/tmp') else None)
        staged = pathlib.Path(self.folder) / source.name
        if not staged.exists():
            staged.write_bytes(data)
            staged.chmod(0o755)
        if len(self.path(staged)) >= 80:
            raise SystemExit('staged wine tool path %s is too long' % staged)
        return staged

    def run(self, name, arguments, output):
        executable = self.tool(name)
        output.unlink(missing_ok=True)
        try:
            result = subprocess.run(['wine', str(executable), *[a(self) if callable(a) else a for a in arguments]],
                                    env=self.env, stdin=subprocess.DEVNULL, timeout=WINE_TIMEOUT)
        except subprocess.TimeoutExpired:
            raise SystemExit('wine %s timed out after %d s' % (name, WINE_TIMEOUT))
        if result.returncode or not output.is_file() or not output.stat().st_size:
            raise SystemExit('wine %s failed (exit %d)' % (name, result.returncode))

    def close(self):
        if self.folder:
            shutil.rmtree(self.folder, ignore_errors=True)


def windows(path):
    return lambda wine: wine.path(path)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source')
    parser.add_argument('-o', required=True)
    parser.add_argument('--opt', default='-O2')
    parser.add_argument('--flag', action='append', default=[], help='Extra frontend flag; use --flag=-OPTION')
    parser.add_argument('--small-data', type=int, default=0, metavar='N', help='Pass -G N to both frontend and assembler (default: 0)')
    parser.add_argument('--language', choices=('c', 'c++'), default='c')
    parser.add_argument('--compiler-version', choices=('2.9-ee-991111', '2.9-ee-990721', '2.9-ee-991111-01', *WINE_FRONTENDS, *REBUILT_FRONTENDS), default='2.9-ee-991111', help='Explicit frontend build (preserved, or opt-in rebuilt)')
    parser.add_argument('--assembler-version', choices=('2.9-ee-991111','2.9-ee-991111a','2.9-ee-991111-01', *EXTRA_ASSEMBLERS, *WINE_ASSEMBLERS, *REBUILT_ASSEMBLERS), default='2.9-ee-991111', help='Explicit preserved assembler; default remains unchanged')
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
    wine = Wine(root.parent/'ee-gcc-variants'/WINE_VARIANT)
    try:
        if args.compiler_version in WINE_FRONTENDS:
            wine.run(frontend, ['-quiet', args.opt, '-G', str(args.small_data), *args.flag, windows(source), '-o', windows(assembly)], assembly)
            # The Windows frontend writes text-mode CRLF; keep the same lines with LF.
            assembly.write_bytes(assembly.read_bytes().replace(b'\r\n', b'\n'))
        elif args.compiler_version in REBUILT_FRONTENDS:
            variant, digests = REBUILT_FRONTENDS[args.compiler_version]
            digest = digests[frontend]
            executable = root.parent/'ee-gcc-variants'/variant/'lib/gcc-lib/ee/2.9-ee-990721'/frontend
            if hashlib.sha256(executable.read_bytes()).hexdigest() != digest:
                raise SystemExit('frontend %s does not have its pinned SHA-256' % executable)
            # Statically linked i386 executable: run under qemu-i386 without the bundled loader.
            subprocess.run([str(root/'qemu-i386'), str(executable), '-quiet', args.opt, '-G', str(args.small_data), *args.flag, str(source), '-o', str(assembly)], check=True)
        else:
            frontend_directory = root/'lib/gcc-lib/ee/2.9-ee-991111' if args.compiler_version == '2.9-ee-991111' else root.parent/'ee-gcc-variants'/('ee-gcc'+args.compiler_version.replace('2.9-ee-', '2.9-'))/'lib/gcc-lib/ee'/args.compiler_version
            subprocess.run(runner + [str(frontend_directory/frontend), '-quiet', args.opt, '-G', str(args.small_data), *args.flag, str(source), '-o', str(assembly)], check=True)
        if args.assembler_version in WINE_ASSEMBLERS:
            tool = WINE_ASSEMBLERS[args.assembler_version]
            small_data = ['-G%d' % args.small_data] if tool == 'Ps2EeAs' else ['-G', str(args.small_data)]
            wine.run(tool, [*small_data, *args.asm_flag, '-o', windows(output), windows(assembly)], output)
        elif args.assembler_version in REBUILT_ASSEMBLERS:
            variant, digest = REBUILT_ASSEMBLERS[args.assembler_version]
            assembler = root.parent/'ee-gcc-variants'/variant/'ee/bin/as'
            if hashlib.sha256(assembler.read_bytes()).hexdigest() != digest:
                raise SystemExit('assembler %s does not have its pinned SHA-256' % assembler)
            subprocess.run([str(root/'qemu-i386'), str(assembler), '-G', str(args.small_data), *args.asm_flag, '-o', str(output), str(assembly)], check=True)
        else:
            if args.assembler_version in EXTRA_ASSEMBLERS:
                variant, digest = EXTRA_ASSEMBLERS[args.assembler_version]
                assembler = root.parent/'ee-gcc-variants'/variant/'ee/bin/as'
                if hashlib.sha256(assembler.read_bytes()).hexdigest() != digest:
                    raise SystemExit('assembler %s does not have its pinned SHA-256' % assembler)
            else:
                assembler = root/'ee/bin/as' if args.assembler_version == '2.9-ee-991111' else root.parent/'ee-gcc-variants'/('ee-gcc'+args.assembler_version.replace('2.9-ee-', '2.9-'))/'ee/bin/as'
            subprocess.run(runner + [str(assembler), '-G', str(args.small_data), *args.asm_flag, '-o', str(output), str(assembly)], check=True)
    finally:
        wine.close()
    if not args.keep_asm:
        assembly.unlink()


if __name__ == '__main__':
    main()
