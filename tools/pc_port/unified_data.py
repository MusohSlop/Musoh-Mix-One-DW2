"""Turn the native data translation units into one set of live globals.

Input is the compiler output of the project's C data declarations. No disc
or executable is read. Under -fdata-sections, a definition normally occupies
a section by itself. An address in an initializer names another global or a
local literal pool. Retain that relationship by name, including the addend.
The final linker resolves addresses. Only the selected profile initializes
the globals, before any game constructors run.
"""
from collections import defaultdict
import re
import struct


def check_name(name):
    if not re.fullmatch(r'[A-Za-z_.$][A-Za-z0-9_.$]*', name):
        raise ValueError(f'unsupported link name {name!r}')
    return name


def size(obj, index):
    # pc_win.Coff accepts relocatable objects, with no optional header.
    return struct.unpack_from('<I', obj.b, 20 + 40 * index + 16)[0]


def alignment(obj, index):
    power = (obj.sections[index][1] >> 20) & 15
    if not 1 <= power <= 14:
        raise ValueError(f'unknown alignment in {obj.path}: {obj.sections[index][0]}')
    return 1 << (power - 1)


def contents(obj, index):
    at = obj.raw[index][0]
    return bytes(obj.b[at:at + size(obj, index)]) if at else b''


def relocations(obj, index):
    _, start, count = obj.raw[index]
    for i in range(count):
        yield struct.unpack_from('<IIH', obj.b, start + 10 * i)


def runtime_sections(obj):
    for i, (name, flags) in enumerate(obj.sections):
        if size(obj, i) and not name.startswith(('.debug', '.rdata$zzz', '.comment')):
            yield i


class RegionData:
    """Reserve the largest layout of each symbol. Keep equal initializers once."""

    def __init__(self):
        self.slots = {}
        self.literals = {}
        self.copies = defaultdict(int)
        self.pointers = defaultdict(int)
        self.external = {}
        self.owners = set()

    def literal(self, raw, align=1):
        if not raw:
            raise ValueError('empty literal pool')
        key = (raw, align)
        return self.literals.setdefault(key, f'bytes_{len(self.literals)}')

    def reserve(self, name, region, length, align):
        check_name(name)
        key = (name, region)
        if key in self.owners or length <= 0:
            raise ValueError(f'duplicate or empty data definition {key}')
        self.owners.add(key)
        ident, n, a = self.slots.get(name, (f'slot_{len(self.slots)}', 0, 1))
        self.slots[name] = ident, max(n, length), max(a, align)
        return ident

    def add(self, obj, region):
        """Record the initial bytes and pointer fields of one _data.c file."""
        by_section = defaultdict(list)
        symbols = {s['index']: s for s in obj.symbols}
        for name, entry in obj.defined_globals().items():
            by_section[entry['sec'] - 1].append((entry['value'], name))

        for i in runtime_sections(obj):
            name = obj.sections[i][0]
            defs = sorted(by_section[i])
            raw = contents(obj, i)
            if not defs:
                if name != '.rdata' or obj.raw[i][2]:
                    raise ValueError(f'{obj.path}: unexpected unnamed {name}')
                continue                        # literal pool, picked up by its references
            if defs[0][0] or (len(defs) > 1 and (raw or obj.raw[i][2])):
                raise ValueError(f'{obj.path}: unsupported shared initializer in {name}')
            if name.startswith('.text'):
                raise ValueError(f'{obj.path}: data unit contains code')

            # The icon buffer and file list can share a BSS section.
            ends = [offset for offset, _ in defs[1:]] + [size(obj, i)]
            for (start, symbol), end in zip(defs, ends):
                align = alignment(obj, i)
                if start:
                    align = min(align, start & -start)
                dest = self.reserve(symbol, region, end - start, align)
            if not raw:
                continue

            # Replace addresses, including section-relative addends, with
            # symbolic references. No absolute process address is serialized.
            image = bytearray(raw)
            for at, ref, kind in relocations(obj, i):
                if kind != 1 or not obj.amd64 or at + 8 > len(image):
                    raise ValueError(f'{obj.path}: unsupported initializer relocation {kind} in {name}')
                source = symbols[ref]
                if source['sec'] < 0 or (source['sec'] == 0 and source['value']):
                    raise ValueError(f'{obj.path}: unsupported initializer symbol {source["name"]}')
                offset = struct.unpack_from('<q', raw, at)[0] + source['value']
                if source['sec'] == 0:
                    base = check_name(source['name'])
                else:
                    j = source['sec'] - 1
                    targets = by_section[j]
                    if len(targets) == 1 and not targets[0][0]:
                        base = targets[0][1]
                    elif not targets and obj.sections[j][0] == '.rdata' and not obj.raw[j][2]:
                        base = self.literal(contents(obj, j), alignment(obj, j))
                    else:
                        raise ValueError(f'{obj.path}: ambiguous reference into {source["name"]}')
                self.pointers[dest, at, base, offset] |= 1 << region
                image[at:at + 8] = bytes(8)
            payload = bytes(image).rstrip(b'\0')
            if payload:
                self.copies[dest, self.literal(payload)] |= 1 << region

    def write(self, out):
        """Definitions and native C initializer tables for region_start.c."""
        for name, (ident, length, align) in sorted(self.slots.items()):
            out.write(f'unsigned char {ident}[{length}] __asm__("{name}") '
                      f'__attribute__((aligned({align})));\n')

        for (raw, align), ident in self.literals.items():
            out.write(f'static const unsigned char {ident}[] __attribute__((aligned({align}))) = {{\n')
            for start in range(0, len(raw), 32):
                out.write('    ' + ','.join(str(b) for b in raw[start:start + 32]) + ',\n')
            out.write('};\n')

        out.write('static const struct initial_bytes initial_bytes[] = {\n')
        for (dest, src), mask in self.copies.items():
            out.write(f'    {{{mask}, {dest}, {src}, sizeof {src}}},\n')
        out.write('};\n')

        refs = []
        for (dest, at, base, offset), mask in self.pointers.items():
            if base in self.slots:
                src = self.slots[base][0]
            elif base.startswith('bytes_'):
                src = base
            else:
                src = self.external.setdefault(base, f'ref_{len(self.external)}')
            refs.append(f'    {{{mask}, {dest} + {at}, {src} + ({offset})}},\n')
        for base, ident in self.external.items():
            out.write(f'extern unsigned char {ident}[] __asm__("{check_name(base)}");\n')
        out.write('static const struct initial_pointer initial_pointers[] = {\n')
        out.writelines(refs)
        out.write('};\n')
