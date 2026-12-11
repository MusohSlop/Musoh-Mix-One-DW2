#!/usr/bin/env python3
"""Read-only inventory of a DW2 disc image for the PC port (docs/pc_port/disc_inventory.md).

Reads the raw Mode 2 track and the matching executable, never writes game bytes. Output is a JSON
summary of file names, sector ranges, counts, sizes and 8-byte magic signatures only.

usage: python -I tools/pc_port/disc_inventory.py --bin TRACK1.bin --elf inputs/extracted/SLUS_200.79
       --out summary.json
"""
import argparse, collections, json, re, struct, sys
from pathlib import Path

SECTOR, PAYLOAD, BLOCK = 2352, 24, 2048


class Track:
    def __init__(self, path):
        self.f = open(path, 'rb')
        self.f.seek(0, 2)
        self.sectors = self.f.tell() // SECTOR

    def sub(self, lba):
        self.f.seek(lba * SECTOR + 16)
        return self.f.read(8)

    def read(self, lba, n=1):
        out = []
        for i in range(n):
            if lba + i >= self.sectors:
                break
            self.f.seek((lba + i) * SECTOR + PAYLOAD)
            out.append(self.f.read(BLOCK))
        return b''.join(out)


def both32(b, o):
    return struct.unpack_from('<I', b, o)[0]


def walk_iso(t):
    pvd = t.read(16)
    assert pvd[1:6] == b'CD001', 'no ISO9660 PVD'
    root = pvd[156:190]
    files = []

    def walk(extent, size, path):
        data = t.read(extent, (size + BLOCK - 1) // BLOCK)
        o = 0
        while o < len(data):
            ln = data[o]
            if ln == 0:
                o = (o // BLOCK + 1) * BLOCK
                continue
            rec = data[o:o + ln]
            ext, sz, flags = both32(rec, 2), both32(rec, 10), rec[25]
            name = rec[33:33 + rec[32]]
            o += ln
            if name in (b'\0', b'\1'):
                continue
            nm = re.sub(r';\d+$', '', name.decode('ascii'))
            if flags & 2:
                walk(ext, sz, path + nm + '/')
            else:
                files.append(dict(path=path + nm, lba=ext, size=sz))
    walk(both32(root, 2), both32(root, 10), '/')
    return sorted(files, key=lambda f: f['lba'])


class Elf:
    def __init__(self, path):
        d = self.d = Path(path).read_bytes()
        shoff = struct.unpack_from('<I', d, 32)[0]
        shnum, shstr = struct.unpack_from('<HH', d, 48)
        secs = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * 40) for i in range(shnum)]
        names = d[secs[shstr][4]:secs[shstr][4] + secs[shstr][5]]
        nm = lambda o, t: t[o:t.index(b'\0', o)].decode('latin1')
        self.sec = {nm(s[0], names): s for s in secs}
        sym = self.sec['.symtab']
        st = secs[sym[6]]
        tab = d[st[4]:st[4] + st[5]]
        self.syms = []
        for i in range(sym[5] // 16):
            n, v, sz, info, _, _ = struct.unpack_from('<IIIBBH', d, sym[4] + i * 16)
            self.syms.append((v, sz, nm(n, tab), info & 15))
        self.obj = {n: (v, sz) for v, sz, n, t in self.syms if t == 1}

    def words(self, name, count=None):
        v, sz = self.obj[name]
        for s in ('.data', '.rodata', '.sdata'):
            h = self.sec[s]
            if h[3] <= v < h[3] + h[5]:
                n = sz // 4 if count is None else count
                return list(struct.unpack_from('<%dI' % n, self.d, h[4] + v - h[3]))
        raise KeyError(name)

    def cstr(self, va):
        for s in ('.rodata', '.data', '.sdata'):
            h = self.sec[s]
            if h[3] <= va < h[3] + h[5]:
                o = h[4] + va - h[3]
                return self.d[o:self.d.index(b'\0', o)].decode('latin1')


def magic_type(b):
    """Type guess from the first bytes of a file or entry."""
    if len(b) < 16:
        return 'short'
    w = struct.unpack_from('<4I', b)
    if b[:8] == b'IECSsreV':
        return 'SCEI HD sound bank header (Vers/Head/Vagi/Smpl/Sset/Prog)'
    if b[:8] == b'IECSuqeS':
        return 'SCEI SQ sequence (MIDI)'
    if b[:4] == b'\0\0\1\xba':
        return 'MPEG-2 program stream (PSS)'
    if b[:4] == b'\x7fELF':
        return 'IRX (ELF, IOP module)' if struct.unpack_from('<H', b, 16)[0] == 0xff80 else 'ELF'
    if b[:5] == b'RESET':
        return 'IOP replacement image (ROMDIR)'
    if b[:4] == b'PS2 ':
        return 'model: "PS2 " container'
    if w[0] == 0x10 and w[1] in (8, 9, 2, 3, 0, 1):
        return 'texture: TIM (%s)' % {8: '4bpp+CLUT', 9: '8bpp+CLUT', 2: '16bpp', 3: '24bpp', 0: '4bpp', 1: '8bpp'}[w[1]]
    if w[0] == 0x800 and w[1] == 44100 and w[2] == 2:
        return 'BGM stream header (0x800, 44100 Hz, 2 ch)'
    if not any(b[:16]):
        return 'zero-led (headerless, e.g. SPU ADPCM body)'
    return 'other'


def entry_type(t, lba):
    return magic_type(t.read(lba)[:64])


def tables(elf, ld_sectors):
    """16-byte {sector, count/size, x, 0} tables in the executable that point into LINKDATA.BNS."""
    out = {}
    bad = re.compile(r'TAG|TexInfo|Col$|_rgb|^gstatus|^oid$|^ost$')
    want = re.compile(r'(_sec|File|_file|_tim|_model|_mdl_sec)$|^_n[A-Z]\w*(Eve|Cam|Csv)')
    for v, sz, n, t in elf.syms:
        if t != 1 or sz < 16 or sz % 16 or bad.search(n) or not want.search(n) or n == 'msBgmFile':
            continue
        try:
            w = elf.words(n)
        except KeyError:
            continue
        ents = [tuple(w[i:i + 4]) for i in range(0, len(w), 4)]
        ok = [e for e in ents if e[1] and e[0] < ld_sectors and e[3] == 0]
        if len(ok) >= 0.8 * len(ents):
            out[n] = (16, ents)
            continue
        # 8-byte {sector, count} pairs (event, camera and csv tables), zero pairs allowed.
        pairs = [tuple(w[i:i + 2]) + (0, 0) for i in range(0, len(w), 2)]
        ok = [e for e in pairs if (e[1] and e[0] < ld_sectors and e[1] < 0x1000) or e[:2] == (0, 0)]
        if len(ok) == len(pairs) and any(e[1] for e in pairs):
            out[n] = (8, pairs)
    # Anonymous .rodata initialisers of local tables (e.g. load_stage_graph_data's per-stage
    # {sector, count, 0, 0} arrays): runs of at least 4 entries with 2+ distinct sectors.
    h = elf.sec['.rodata']
    named = [(v, v + sz) for v, sz, n, t in elf.syms if t == 1 and sz]
    o = 0
    while o + 16 <= h[5]:
        a = h[3] + o
        run = []
        while o + 16 <= h[5]:
            e = struct.unpack_from('<4I', elf.d, h[4] + o)
            if e[2] or e[3] or not ((0x20 <= e[0] < ld_sectors and 0 < e[1] < 0x1000) or e[:2] == (0, 0)):
                break
            run.append(e)
            o += 16
        if len(run) >= 4 and len({e[0] for e in run if e[1]}) >= 2 and                 not any(v <= a < w for v, w in named):
            out['rodata@%x' % a] = (16, run)
        if not run:
            o += 4
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--bin', required=True)
    ap.add_argument('--elf', required=True)
    ap.add_argument('--out', required=True)
    a = ap.parse_args()
    t, elf = Track(a.bin), Elf(a.elf)
    files = walk_iso(t)
    for f in files:
        f['type'] = entry_type(t, f['lba']) if f['lba'] < t.sectors else 'beyond data track (CD-DA)'
        f['form'] = t.sub(f['lba']).hex() if f['lba'] < t.sectors else None
    by = {f['path']: f for f in files}
    res = dict(track1_sectors=t.sectors, files=files)

    # LINKDATA.BNS: no internal index; addressed by tables in the executable.
    ld = by['/LINKDATA.BNS']
    lds = (ld['size'] + BLOCK - 1) // BLOCK
    names = [elf.cstr(p) for p in elf.words('gDataFileName')]
    res['gDataFileName'] = names
    tabs = tables(elf, lds)
    cover = bytearray(lds)
    ltab = {}
    for n, (stride, ents) in sorted(tabs.items(), key=lambda kv: elf.obj[kv[0]][0] if kv[0] in elf.obj else int(kv[0].split('@')[1], 16)):
        unit = 'bytes' if n.startswith('ms') else 'sectors'
        types = collections.Counter()
        total = 0
        for e in ents:
            if not e[1] or e[0] >= lds:
                continue
            nsec = (e[1] + BLOCK - 1) // BLOCK if unit == 'bytes' else e[1]
            total += nsec
            for s in range(e[0], min(lds, e[0] + nsec)):
                cover[s] = 1
            types[entry_type(t, ld['lba'] + e[0])] += 1
        ltab[n] = dict(address=hex(elf.obj[n][0]) if n in elf.obj else '0x' + n.split('@')[1], stride=stride, entries=sum(1 for e in ents if e[1]),
                       size_unit=unit,
                       sectors=total, types=dict(types),
                       third_field=sorted({e[2] for e in ents})[:4])
    res['linkdata_tables'] = ltab
    res['linkdata_sectors'] = lds
    res['linkdata_covered_by_tables'] = sum(cover)
    # Sweep every sector for recognisable starts, and classify uncovered runs.
    starts = collections.Counter()
    seq = 0
    gaps = collections.Counter()
    run = None
    runs = []
    for s in range(lds):
        b = t.read(ld['lba'] + s)[:64]
        ty = magic_type(b)
        if ty not in ('other', 'zero-led (headerless, e.g. SPU ADPCM body)'):
            starts[ty] += 1
        if b[:8] == b'IECSuqeS':
            seq += 1
        if not cover[s]:
            if run is None:
                run = [s, ty]
                b0 = b[:8].hex()
            elif s == lds - 1:
                pass
        elif run is not None:
            gaps[run[1]] += s - run[0]
            runs.append((run[0], s - run[0], run[1], b0))
            run = None
    if run is not None:
        gaps[run[1]] += lds - run[0]
        runs.append((run[0], lds - run[0], run[1], b0))
    res['linkdata_sector_starts'] = dict(starts)
    res['linkdata_uncovered_sectors_by_first_type'] = dict(gaps)
    res['linkdata_uncovered_runs'] = runs

    # BGM.BNS: track offsets (sectors) in msBgmFile.
    bgm = by['/BGM.BNS']
    bs = (bgm['size'] + BLOCK - 1) // BLOCK
    offs = elf.words('msBgmFile')
    tracks = []
    so = sorted(set(offs))
    for i, o in enumerate(so):
        h = struct.unpack_from('<5I', t.read(bgm['lba'] + o))
        end = so[i + 1] if i + 1 < len(so) else bs
        tracks.append(dict(sector=o, sectors=end - o, header=[hex(x) for x in h],
                           seconds=round((end - o - 1) * BLOCK / (h[1] * h[2] * 16 / 28), 1)))
    res['bgm'] = dict(entries=len(offs), distinct=len(so), tracks=tracks)

    # SCENE.SDF: four tables in the executable (sector offset, sector count).
    sdf = {}
    for n, cnt in (('g_sdfTexInfo', 57), ('g_sdfModelInfo', 87), ('g_sdfMotionInfo', 318), ('g_sdfUserDataInfo', 22)):
        w = elf.words(n)[:cnt * 2]
        types = collections.Counter(entry_type(t, by['/DATA/SCENE.SDF']['lba'] + w[i]) for i in range(0, len(w), 2))
        sdf[n] = dict(entries=cnt, sectors=sum(w[1::2]), types=dict(types))
    res['scene_sdf'] = sdf

    # PSS: walk MPEG-2 packs in the first 128 sectors and list PES stream ids.
    for f in files:
        if f['path'].endswith('.PSS'):
            b = t.read(f['lba'], 128)
            ids = collections.Counter()
            o = 0
            while o + 6 <= len(b) and b[o:o + 3] == b'\0\0\1':
                sid = b[o + 3]
                if sid == 0xba:
                    o += 14 + (b[o + 13] & 7)
                    continue
                if sid == 0xb9:
                    break
                ln = struct.unpack_from('>H', b, o + 4)[0]
                ids[hex(sid)] += 1
                o += 6 + ln
            f['pss_streams'] = dict(ids)
            f['pss_audio_sshd'] = b'SShd' in b
    # IOPRP images: ROMDIR entries {name[10], extinfo u16, size u32}.
    for f in files:
        if f['path'].endswith('.IMG'):
            b = t.read(f['lba'], 2)
            ents = []
            for i in range(0, len(b), 16):
                nm = b[i:i + 10].rstrip(b'\0')
                if not nm:
                    break
                ents.append((nm.decode('latin1'), struct.unpack_from('<I', b, i + 12)[0]))
            f['romdir'] = ents
    Path(a.out).write_text(json.dumps(res, indent=1), encoding='utf-8', newline='\n')


if __name__ == '__main__':
    main()
