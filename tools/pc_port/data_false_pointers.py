#!/usr/bin/env python3
"""PC port: data words that tools/data_units.py drafted as symbol references but that are plain numbers.

The data-as-source drafts (src/**/_data.c) write a word as `(u_int)symbol + offset` whenever its value lies
inside the program's address range. Most such words are pointers. Some are packed table data that only looks
like an address: `unit_data_table` holds bytes 0x00, 0x1c, 0x28, 0x00 somewhere, and 0x00281c00 is inside a
function. On the PS2 the reference still assembles to the original bytes, so the build stays exact; on the PC
the symbol is somewhere else and the table is wrong (a unit drawn with model 40, text boxes at wild positions).

A word is taken as a number, not a pointer, when the two regions the drafts cover (Japan, US) agree on its
value in the original executables and

  * the drafts name it differently in the two regions (`CheckHitFallenObject + 0x2c` in one,
    `draw_sheet2D + 0x34` in the other: the same number landing on whatever is there), or
  * it points into the middle of a function (code symbols are function starts; statics have names too).

A real pointer moves with its target between the regions, or names the same symbol in both.

    python tools/pc_port/data_false_pointers.py            # report
    python tools/pc_port/data_false_pointers.py --apply    # rewrite the sources: the literal value

After --apply, prove the changed units with tools/data_check.py (both regions) and the region links.
Reads inputs/extracted/SLPM_620.05 and SLUS_200.79 and the data inventories; stdlib only.
"""
import argparse, json, re, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
REGIONS = {'jp': ('inputs/extracted/SLPM_620.05', 'config/data_inventory.json', 0),
           'us': ('inputs/extracted/SLUS_200.79', 'config/regions/us/data_inventory.json', 1)}
TOKEN = re.compile(r'^\(u_int\)([A-Za-z_]\w*)(?:\s*\+\s*(0x[0-9a-fA-F]+|\d+))?$')
ARRAY = re.compile(r'^\s*(?:static\s+)?(?:const\s+)?u_int\s+(\w+)\[(\d*)\](?:\s*__attribute__\(\(.*?\)\))?\s*=\s*\{(.*)$')


class Elf:
    def __init__(self, path):
        self.data = e = path.read_bytes()
        shoff, = struct.unpack_from('<I', e, 0x20)
        n, si = struct.unpack_from('<HH', e, 0x30)
        raw = [struct.unpack_from('<10I', e, shoff + 40 * i) for i in range(n)]
        names = raw[si][4]
        self.sections = []
        for r in raw:
            name = e[names + r[0]:e.index(b'\0', names + r[0])].decode('latin1')
            self.sections.append((name, r[1], r[3], r[4], r[5]))        # name, type, addr, offset, size
        self.text = next((a, a + s) for n_, t, a, o, s in self.sections if n_ == '.text')

    def word(self, addr):
        for name, typ, a, off, size in self.sections:
            if a and a <= addr < a + size and typ != 8:               # not SHT_NOBITS
                return struct.unpack_from('<I', self.data, off + addr - a)[0]
        return None


def active_lines(lines, region_value):
    """[(index, text)] of the lines a region compiles (the drafts use one conditional form)."""
    out, stack = [], []
    for i, line in enumerate(lines):
        s = line.strip()
        if s.startswith('#if'):
            if s != '#if DW2_REGION >= DW2_REGION_US':
                raise ValueError('unexpected conditional: ' + s)
            stack.append(region_value >= 1)
        elif s.startswith('#else'):
            stack[-1] = not stack[-1]
        elif s.startswith('#endif'):
            stack.pop()
        elif all(stack):
            out.append((i, line))
    return out


def entries(text_lines):
    """Split array body lines into (line index, start column, end column, text) entries at top-level commas."""
    for i, line in text_lines:
        col, n, depth, quote, start = 0, len(line), 0, False, None
        while col <= n:
            c = line[col] if col < n else ','
            if quote:
                if c == '\\':
                    col += 1
                elif c == '"':
                    quote = False
            elif c == '"':
                quote = True
                if start is None:
                    start = col
            elif c == '/' and line[col:col + 2] == '/*':
                end = line.find('*/', col + 2)
                col = (end + 1) if end >= 0 else n
            elif c == '(':
                depth += 1
                if start is None:
                    start = col
            elif c == ')':
                depth -= 1
            elif c == ',' and depth == 0:
                if start is not None:
                    yield i, start, col, line[start:col].rstrip()
                    start = None
            elif not c.isspace() and start is None:
                start = col
            col += 1


def scan(path, region, elf, inventory):
    """{(array, index): (line, start, end, text, original word)} for the symbol-reference entries of one file."""
    lines = path.read_text(encoding='utf-8').split('\n')
    m = re.search(r'Data of (\S+?\.c\w*)', lines[0])
    tu = m.group(1) if m else None
    act = active_lines(lines, REGIONS[region][2])
    found, k = {}, 0
    while k < len(act):
        i, line = act[k]
        m = ARRAY.match(line)
        if not m:
            k += 1
            continue
        name, rest = m.group(1), m.group(3)
        body = [(i, ' ' * (len(line) - len(rest)) + rest)]
        while '};' not in body[-1][1]:
            k += 1
            body.append(act[k])
        last_i, last = body[-1]
        body[-1] = (last_i, last[:last.index('};')])
        k += 1
        cands = [x for x in inventory if x['name'] == name and (tu is None or x.get('tu') == tu)]
        if len(cands) != 1:
            cands = [x for x in inventory if x['name'] == name]
        if len(cands) != 1:
            continue
        base = int(cands[0]['address'], 16)
        index = 0
        for li, a, b, text in entries(body):
            d = re.match(r'^\[(\d+)\]\s*=\s*(.*)$', text)
            if d:
                index = int(d.group(1))
                a += len(text) - len(d.group(2))
                text = d.group(2)
            t = TOKEN.match(text)
            if t:
                found[(name, index)] = (li, a, a + len(text), text, elf.word(base + 4 * index),
                                        t.group(1), int(t.group(2) or '0', 0))
            index += 1
    return lines, found


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    elf, inv = {}, {}
    for r, (e, i, _) in REGIONS.items():
        elf[r] = Elf(ROOT / e)
        inv[r] = json.loads((ROOT / i).read_text())['symbols']
    total, changed_files, kept = 0, 0, 0
    for path in sorted((ROOT / 'src').rglob('_data.c')):
        try:
            lines, jp = scan(path, 'jp', elf['jp'], inv['jp'])
            _, us = scan(path, 'us', elf['us'], inv['us'])
        except ValueError as err:
            print('skipped %s: %s' % (path.relative_to(ROOT), err))
            continue
        edits, numbers = [], {}
        game = 'library' not in path.parts
        for key in sorted(set(jp) | set(us)):
            j, u = jp.get(key), us.get(key)
            why = None
            if j and u and j[4] is not None and j[4] == u[4]:
                lo, hi = elf['us'].text
                if j[3] != u[3]:
                    why = 'named differently in the two regions'
                elif lo <= u[4] < hi and u[6] != 0:
                    why = 'inside a function'
            if not why and game and any(x and x[6] != 0 and x[4] is not None for x in (j, u)):
                why = 'symbol + offset in a game table'       # layout numbers; the regions differ or one has it
            if why:
                numbers[key] = why
        tables = {k[0] for k in numbers}
        for key in sorted(set(jp) | set(us)):                 # a table of numbers holds no pointers at all
            if key not in numbers and key[0] in tables and game:
                numbers[key] = 'in a table of numbers'
        for key in sorted(set(jp) | set(us)):
            j, u = jp.get(key), us.get(key)
            if key not in numbers:
                kept += 1
                continue
            for x in {(x[0], x[1], x[2], x[3], x[4]) for x in (j, u) if x and x[4] is not None}:
                edits.append(x)
            total += 1
            print('%s  %s[%d]  %s   (%s)' % (path.relative_to(ROOT), key[0], key[1],
                  ' / '.join('%s: %s = 0x%08x' % (r, x[3], x[4]) for r, x in (('jp', j), ('us', u)) if x and x[4] is not None),
                  numbers[key]))
        if a.apply and edits:
            for li, s, e, text, value in sorted(edits, reverse=True):
                assert lines[li][s:e] == text, (path, li, lines[li][s:e], text)
                lines[li] = lines[li][:s] + '0x%08x' % value + lines[li][e:]
            out, k = [], 0
            while k < len(lines):                  # a conditional whose two branches are now the same: one copy
                if lines[k].strip() == '#if DW2_REGION >= DW2_REGION_US':
                    try:
                        e1 = next(x for x in range(k + 1, len(lines)) if lines[x].strip().startswith(('#else', '#endif', '#if')))
                        if lines[e1].strip().startswith('#else'):
                            e2 = next(x for x in range(e1 + 1, len(lines)) if lines[x].strip().startswith(('#else', '#endif', '#if')))
                            if lines[e2].strip().startswith('#endif') and lines[k + 1:e1] == lines[e1 + 1:e2]:
                                out += lines[k + 1:e1]
                                k = e2 + 1
                                continue
                    except StopIteration:
                        pass
                out.append(lines[k])
                k += 1
            path.write_text('\n'.join(out), encoding='utf-8', newline='\n')
            changed_files += 1
    print('%d words are numbers, not pointers; %d symbol references kept%s'
          % (total, kept, '; %d files rewritten' % changed_files if a.apply else ''))


if __name__ == '__main__':
    main()
