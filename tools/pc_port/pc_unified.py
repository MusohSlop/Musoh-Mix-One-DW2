#!/usr/bin/env python3
"""Link the five native release plans into one Windows x64 game.

The PS2 targets and their binding/ABI checks stay independent. Consume the
resolved MinGW objects before any host is linked. A translation unit that
compiles the same way has one body. Only different implementations get a
forwarding entry. The port and the Windows host are each compiled once.

Run build_unified.sh for a complete build, or pass --link for each region's
pc_link.py directory after pc_win.py has resolved its native objects.
"""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
import hashlib
import json
from pathlib import Path
import re
import subprocess

import pc_link
import pc_win
from unified_data import RegionData, check_name, contents, relocations, runtime_sections, size

ROOT = Path(__file__).resolve().parents[2]
REGIONS = ('jp', 'us', 'eu', 'fr', 'de')       # include/region.h
HOST = ROOT / 'port/host_windows'


def section_name(name):
    # pc_win.order_ctors has already recorded the input order in the suffix.
    # Record that order separately so it cannot defeat sharing.
    return re.sub(r'(\.ctors(?:\.\d+)?)\.!\d+$', r'\1', name)


def section_key(obj, i, symbols):
    name, flags = obj.sections[i]
    refs = []
    for at, ref, kind in relocations(obj, i):
        s = symbols[ref]
        refs.append((at, kind, s['name'], s['value'], s['sec'], s['scl']))
    return section_name(name), flags, size(obj, i), contents(obj, i), refs


def comdat_key(obj, index, symbols):
    """Compare the inline definition and its direct local dependencies.

    A MinGW cell can retain the same spelling after its target changed.
    Check both the cell and literal bytes, with their relocations. Stop at
    that level. A literal pool may also contain an unrelated jump table
    belonging to a different function in the same translation unit.
    """
    sections = {index}
    for _, ref, _ in relocations(obj, index):
        s = symbols[ref]
        if s['sec'] > 0 and (s['scl'] == pc_win.C_STAT or s['name'].startswith('.refptr.')):
            sections.add(s['sec'] - 1)
    return [section_key(obj, i, symbols) for i in sorted(sections)]


def fingerprint(obj, symbols):
    """Compare loaded sections, symbolic relocation targets and public names.

    Debug paths, line numbers and timestamps are not program differences.
    The bytes alone would be insufficient: two calls can have different
    callees even when both instructions still contain a zero displacement.
    """
    digest = hashlib.sha256()
    for i in runtime_sections(obj):
        digest.update(repr(section_key(obj, i, symbols)).encode())
    exports = [(s['name'], s['value'], s['sec'], s['type'], s['scl'])
               for s in obj.symbols if s['scl'] != pc_win.C_STAT and s['sec'] >= 0]
    digest.update(repr(exports).encode())
    return digest.digest()


@dataclass
class Unit:
    path: Path
    ident: str
    regions: list = field(default_factory=list)
    options: list = field(default_factory=list)
    initializer: str = ''

    def materialize(self, output):
        if not self.options:
            return self.path
        subprocess.run([pc_win.OBJCOPY, *self.options, self.path, output], check=True)
        return output


class Game:
    def __init__(self):
        self.units = {}
        self.data = RegionData()
        self.functions = defaultdict(dict)
        self.initializers = [[] for _ in REGIONS]
        self.link_once = {}
        self.address_cells = defaultdict(lambda: defaultdict(list))
        self.stub_data = {}
        self.objects_read = 0
        self.shared_startup = None

    def add(self, path, ident, group, region):
        obj = pc_win.Coff(path)
        if group == 'data':
            self.data.add(obj, region)
            return
        self.objects_read += 1
        symbols = {s['index']: s for s in obj.symbols}
        key = ident, fingerprint(obj, symbols)
        fresh = key not in self.units
        unit = self.units.setdefault(key, Unit(path, ident))
        unit.regions.append(region)
        if fresh:
            self.capture_initializer(unit, obj, group)
        if unit.initializer:
            self.initializers[region].append(unit.initializer)

        for name, sym in obj.defined_globals().items():
            idx = sym['sec'] - 1
            name = check_name(name)
            section, flags = obj.sections[idx]
            if flags & pc_win.SCN_LNK_COMDAT:
                if name.startswith('.refptr.'):
                    if fresh:
                        self.address_cell(obj, idx, name, symbols, unit)
                    continue
                # The linker keeps the first copy of each C++ inline function.
                choices = self.link_once.setdefault(name, {})
                if region not in choices:
                    value = comdat_key(obj, idx, symbols)
                    choices[region] = value
                continue
            if group == 'stubs' and section == '.bss':
                # Every stubs.c declares the same empty type-info records.
                pos = sym['value'], size(obj, idx)
                if name in self.stub_data:
                    if self.stub_data[name] != pos:
                        raise ValueError(f'incompatible stub data {name}')
                    if fresh:
                        unit.options.append('--localize-symbol=' + name)
                else:
                    self.stub_data[name] = pos
                continue
            if not section.startswith('.text'):
                raise ValueError(f'{ident}: unexpected public data {name} in {section}')
            if region in self.functions[name]:
                raise ValueError(f'{REGIONS[region]}: duplicate function {name}')
            self.functions[name][region] = unit

    def address_cell(self, obj, idx, name, symbols, unit):
        # MinGW calls a pointer cell .refptr.<source name>. Stage 2 may
        # have resolved that same source spelling to different originals.
        # Group the cells by what they actually point to, not by spelling.
        refs = list(relocations(obj, idx))
        if (obj.sections[idx][0] != '.rdata$' + name or len(refs) != 1 or
                refs[0][0] != 0 or refs[0][2] != 1 or any(contents(obj, idx))):
            raise ValueError(f'{obj.path}: unsupported pointer cell {name}')
        target = check_name(symbols[refs[0][1]]['name'])
        self.address_cells[name][target].append(unit)

    def separate_bindings(self):
        for name, bindings in self.address_cells.items():
            if len(bindings) == 1:
                continue
            for target, units in bindings.items():
                alias = f'{name}__dw2_{target}'
                section = f'.rdata${name}=.rdata${alias}'
                for unit in units:
                    unit.options.extend([f'--rename-section={section}', f'--redefine-sym={section}',
                                         f'--redefine-sym={name}={alias}'])

    def capture_initializer(self, unit, obj, group):
        for i, (name, _) in enumerate(obj.sections):
            if not name.startswith(('.ctors', '.dtors')) or not size(obj, i):
                continue
            # pc_link writes one list of hand-written startup functions at
            # priority 60000. It must be identical in all five link plans.
            if group == 'abi':
                if (unit.ident != 'game_ctors' or section_name(name) != '.ctors.05535'
                        or size(obj, i) != 8 or self.shared_startup is not None):
                    raise ValueError(f'{obj.path}: inconsistent shared startup list')
                self.shared_startup = unit
                continue
            # Keep unit-local C++ initializers out of the CRT's unconditional list.
            if section_name(name) != '.ctors' or size(obj, i) != 8 or unit.initializer:
                raise ValueError(f'{obj.path}: unsupported constructor list {name}')
            unit.initializer = f'dw2_init_{len(self.units)}'
            saved = '.data$' + unit.initializer
            unit.options.extend([f'--rename-section={name}={saved}',
                                 f'--add-symbol={unit.initializer}={saved}:0,global'])

    def dispatch(self):
        if self.shared_startup is None or sorted(self.shared_startup.regions) != list(range(len(REGIONS))):
            raise ValueError('expected a single startup list shared by all releases')
        self.separate_bindings()
        for name, copies in self.link_once.items():
            if any(value != next(iter(copies.values())) for value in copies.values()):
                raise ValueError(f'conflicting first COMDAT definition {name}')
        result = {}
        for name, choices in sorted(self.functions.items()):
            if name in self.link_once or name in self.data.slots:
                raise ValueError(f'ambiguous binding for {name}')
            if len({id(unit) for unit in choices.values()}) == 1:
                continue                         # ordinary, direct call
            row = ['0'] * len(REGIONS)
            for r, unit in choices.items():
                label = '_'.join(REGIONS[i] for i in unit.regions)
                entry = f'dw2_impl_{label}__{name}'
                if r == unit.regions[0]:
                    unit.options.append(f'--redefine-sym={name}={entry}')
                row[r] = entry
            result[name] = row
        return result

    def tables(self, out, targets):
        self.data.write(out)
        # Some legacy linker names contain punctuation that C disallows.
        names = {'0': '0'}
        for entry in sorted({f for row in targets.values() for f in row} - {'0'}):
            names[entry] = f'implementation_{len(names)}'
            out.write(f'extern void {names[entry]}(void) __asm__("{entry}");\n')
        out.write(f'static const game_function implementations[DW2_REGIONS][{len(targets)}] = {{\n')
        for r in range(len(REGIONS)):
            out.write('    {\n')
            for row in targets.values():
                out.write(f'        {names[row[r]]},\n')
            out.write('    },\n')
        out.write('};\n')
        for entry in sorted({e for group in self.initializers for e in group}):
            out.write(f'extern game_function {entry};\n')
        count = max(map(len, self.initializers)) + 1
        out.write(f'static game_function *const game_initializers[DW2_REGIONS][{count}] = {{\n')
        for group in self.initializers:
            out.write('    {' + ', '.join('&' + e for e in group) + ', 0},\n')
        out.write('};\n')


def forwarding_entries(out, targets):
    """One native PE forwarding entry per varying function, like an import
    thunk. A tail jump keeps the caller's actual x64 ABI, including varargs,
    floating-point and struct returns. There is no PS2 code in these entries.
    """
    out.write('.text\n')
    for n, name in enumerate(targets):
        out.write(f'.p2align 3\n.globl {name}\n{name}:\n'
                  f'    jmp *dw2_region_targets+{n * 8}(%rip)\n')


def compile_port(out, sources, jobs):
    """Only the host-facing port uses a runtime region for every source."""
    flags = ['-O2', '-g', '-fno-pie', '-w', *pc_link.PC_FP, '-nostdinc',
             '-I', str(ROOT / 'port/include'), '-I', str(ROOT / 'include'),
             '-DDW2_PLATFORM=1', '-DDW2_HOST_WINDOWS', '-DDW2_UNIFIED']

    def build(item):
        k, path = item
        src = ROOT / path
        obj = out / (src.stem + '.o')
        error = pc_win.compile_c(src, obj, flags)
        if error:
            raise RuntimeError(f'{src}: {error}')
        pc_win.order_ctors(obj, 8000 + k)     # after the selected unit constructors
        return obj
    with ThreadPoolExecutor(jobs) as pool:
        return list(pool.map(build, enumerate(sources)))


def load_plans(paths):
    plans = {}
    for path in paths:
        plan = json.loads((path / 'win_plan.json').read_text())
        region = plan['region']
        if region not in REGIONS or region in plans or not plan.get('m64') or plan['pal']:
            raise ValueError(f'{path}: expected one non-PAL-timing x64 plan per release')
        stage = json.loads((path / 'stage1.json').read_text())
        if stage['region'] != region or stage['failed']:
            raise ValueError(f'{path}: wrong region or incomplete native compilation')
        if json.loads((path / 'abi_report_win64.json').read_text()):
            raise ValueError(f'{region}: outstanding Microsoft x64 ABI errors')
        objects = path / 'objects_win.txt'
        if objects.stat().st_mtime_ns < (path / 'win_plan.json').stat().st_mtime_ns:
            raise ValueError(f'{region}: rerun pc_win.py for the current plan')
        files = [Path(s) for s in objects.read_text().splitlines()]
        if len(files) != len(plan['units']) + len(plan['port']) + 1 or files[-1].name != 'stubs.o':
            raise ValueError(f'{region}: unexpected resolved object list')
        plans[region] = path, plan, files
    if set(plans) != set(REGIONS):
        raise ValueError('the shared game requires all five build plans')
    return plans


def link_inputs(plans, out):
    """Merge section-relative aliases and the CRT names used by build.sh."""
    combined = {}
    for key in ('aliases', 'aliases_inner'):
        lines = {}
        for _, plan, _ in plans.values():
            for line in Path(plan[key]).read_text().splitlines():
                if ' = ' in line:
                    name = line.split(' = ', 1)[0].strip()
                    if lines.setdefault(name, line) != line:
                        raise ValueError(f'conflicting {key} for {name}')
        dest = out / (key + '.ld')
        dest.write_text(''.join(line + '\n' for line in lines.values()))
        combined[key] = str(dest)
    required = set()
    for path, _, _ in plans.values():
        required.update((path / 'win_undef.txt').read_text().split())
    (out / 'win_undef.txt').write_text(''.join(n + '\n' for n in sorted(required)))
    (out / 'win_link.ld').write_text(pc_win.link_script(combined))
    (out / 'width.txt').write_text('64\n')


def build(args):
    pc_win.target(True)
    out = args.out.resolve()
    (out / 'unified.json').unlink(missing_ok=True)
    plans = load_plans([p.resolve() for p in args.link])
    objects = out / 'objects'
    objects.mkdir(parents=True, exist_ok=True)
    game = Game()
    sources = plans['us'][1]['port']
    # Keep each release's own input order. In particular, never infer the
    # Japanese object list from the US one, or a French save layout from EU.
    for region in ('us', 'jp', 'eu', 'fr', 'de'):
        path, plan, files = plans[region]
        if sources != plan['port']:
            raise ValueError(f'{region}: inconsistent native port inputs')
        for unit, f in zip(plan['units'], files):
            game.add(f, unit['id'], unit['group'], REGIONS.index(region))
        game.add(files[-1], 'stubs', 'stubs', REGIONS.index(region))

    targets = game.dispatch()
    with (out / 'region_tables.inc').open('w') as inc:
        game.tables(inc, targets)
    with (out / 'forward.s').open('w') as asm:
        forwarding_entries(asm, targets)

    def materialize(item):
        k, unit = item
        return unit.materialize(objects / f'unit_{k}.o')

    with ThreadPoolExecutor(args.jobs) as pool:
        items = list(pool.map(materialize, enumerate(game.units.values())))
    items.extend(compile_port(objects, sources, args.jobs))

    tables = objects / 'region_start.o'
    subprocess.run([pc_win.CC, '-O2', '-g', '-fno-common', '-I', out, '-I', ROOT / 'port/include',
                    '-c', HOST / 'region_start.c', '-o', tables], check=True)
    pc_win.order_ctors(tables, 0)
    thunks = objects / 'forward.o'
    subprocess.run([pc_win.CC, '-c', out / 'forward.s', '-o', thunks], check=True)
    items.extend([tables, thunks])
    link_inputs(plans, out)
    (out / 'objects_win.txt').write_text(''.join(f'"{p}"\n' for p in items))
    summary = dict(regions=REGIONS, inputs=game.objects_read, unique=len(game.units),
                   port=len(sources), functions=len(game.functions), selected=len(targets),
                   data=len(game.data.slots), initializers=list(map(len, game.initializers)))
    (out / 'unified.json').write_text(json.dumps(summary, indent=2) + '\n')
    print(json.dumps(summary))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--link', action='append', required=True, type=Path)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--jobs', type=int, default=6)
    build(parser.parse_args())
