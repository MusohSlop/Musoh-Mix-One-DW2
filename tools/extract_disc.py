#!/usr/bin/env python3
"""Inventory a raw Mode 2/Form 1 CD ISO9660 track and extract small files.
Uses Python's standard library; does not execute any extracted content.
"""
import argparse
import hashlib
import json
from pathlib import Path, PurePosixPath
import re
import struct

SECTOR = 2352
PAYLOAD_OFFSET = 24
BLOCK = 2048
SYNC = b'\x00' + b'\xff' * 10 + b'\x00'

def digest(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()

class Disc:
    def __init__(self, path):
        self.path = path
        self.f = path.open('rb')
        if path.stat().st_size % SECTOR:
            raise ValueError('Track length is not a multiple of 2352')
        self.sectors = path.stat().st_size // SECTOR

    def block(self, lba):
        if not 0 <= lba < self.sectors:
            raise ValueError(f'Out of range LBA: {lba}')
        self.f.seek(lba * SECTOR)
        s = self.f.read(SECTOR)
        if len(s) != SECTOR or s[:12] != SYNC or s[15] != 2:
            raise ValueError(f'Not a raw Mode 2 sector: {lba}')
        if s[16:20] != s[20:24]:
            raise ValueError(f'Inconsistent Mode 2 subheaders: {lba}')
        if s[18] & 0x20:
            raise ValueError(f'Form 2 sector cannot be interpreted as ISO block: {lba}')
        return s[PAYLOAD_OFFSET:PAYLOAD_OFFSET + BLOCK]

    def chunks(self, extent, size):
        remaining = size
        while remaining:
            b = self.block(extent)[:min(remaining, BLOCK)]
            yield b
            remaining -= len(b)
            extent += 1

    def read(self, extent, size):
        return b''.join(self.chunks(extent, size))


def both32(b, off):
    le = struct.unpack_from('<I', b, off)[0]
    be = struct.unpack_from('>I', b, off + 4)[0]
    if le != be:
        raise ValueError('Inconsistent ISO9660 dual-endian integer')
    return le


def record(b):
    if len(b) < 34 or b[0] != len(b):
        raise ValueError('Malformed ISO directory record')
    name = b[33:33+b[32]]
    return dict(extent=both32(b, 2), size=both32(b, 10), flags=b[25],
                name=name, timestamp_raw=list(b[18:25]),
                file_unit_size=b[26], interleave_gap=b[27])


def safe_name(raw):
    text = raw.decode('ascii')
    text = re.sub(r';\d+$', '', text)
    if not text or text in ('.', '..') or '/' in text or '\\' in text or '\x00' in text:
        raise ValueError('Unsafe ISO filename')
    return text


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--track', type=Path, required=True)
    ap.add_argument('--cue', type=Path)
    ap.add_argument('--output', type=Path, default=Path('inputs/extracted'))
    ap.add_argument('--report', type=Path, default=Path('reports/disc_inventory.json'))
    ap.add_argument('--max-extract-bytes', type=int, default=1024 * 1024)
    ap.add_argument('--force-extract', action='append', default=['SLPM_620.05'],
                    help='ISO path to extract regardless of size; game boot ELF is default')
    args = ap.parse_args()
    d = Disc(args.track)
    pvd = d.block(16)
    if pvd[:7] != b'\x01CD001\x01':
        raise ValueError('Primary volume descriptor not found at LBA 16')
    if struct.unpack_from('<H', pvd, 128)[0] != BLOCK:
        raise ValueError('Unsupported logical block size')
    args.output.mkdir(parents=True, exist_ok=True)
    files = []
    directories = []
    visited = set()

    def walk(r, parent):
        key = (r['extent'], r['size'])
        if key in visited:
            raise ValueError('Directory loop or alias')
        visited.add(key)
        directories.append(dict(path=parent or '/', extent=r['extent'], size=r['size']))
        data = d.read(r['extent'], r['size'])
        pos = 0
        while pos < len(data):
            n = data[pos]
            if not n:
                pos = ((pos // BLOCK) + 1) * BLOCK
                continue
            if pos + n > len(data) or pos // BLOCK != (pos+n-1)//BLOCK:
                raise ValueError('Directory record crosses block boundary')
            x = record(data[pos:pos+n]); pos += n
            if x['name'] in (b'\x00', b'\x01'):
                continue
            name = safe_name(x.pop('name'))
            path = str(PurePosixPath(parent) / name)
            if x['file_unit_size'] or x['interleave_gap'] or x['flags'] & 0x80:
                raise ValueError(f'Unsupported interleaved or multi-extent file: {path}')
            if x['flags'] & 2:
                walk(x, path)
            else:
                x['path'] = path
                x['first_payload_raw_offset'] = x['extent'] * SECTOR + PAYLOAD_OFFSET
                x['extracted'] = x['size'] <= args.max_extract_bytes or path in args.force_extract
                x['within_source_track'] = x['extent'] + (x['size'] + BLOCK - 1) // BLOCK <= d.sectors
                if not x['within_source_track']:
                    x['extracted'] = False
                    x['sha256'] = None
                    x['status'] = 'extent exceeds supplied Track 1; not read'
                    files.append(x)
                    continue
                h = hashlib.sha256()
                output = args.output / path
                if x['extracted']:
                    output.parent.mkdir(parents=True, exist_ok=True)
                    f = output.open('wb')
                else:
                    f = None
                try:
                    for b in d.chunks(x['extent'], x['size']):
                        h.update(b)
                        if f: f.write(b)
                finally:
                    if f: f.close()
                x['sha256'] = h.hexdigest()
                files.append(x)

    walk(record(pvd[156:156+pvd[156]]), '')
    cnf = next((x for x in files if x['path'].upper() == 'SYSTEM.CNF'), None)
    system_text = d.read(cnf['extent'], cnf['size']).decode('ascii') if cnf else None
    boot = re.search(r'BOOT2\s*=\s*cdrom0:\\([^;\r\n]+)', system_text or '', re.I)
    boot_name = boot.group(1).replace('\\', '/') if boot else None
    result = dict(schema_version=1, source_track=str(args.track.resolve()),
        source_track_size=args.track.stat().st_size, source_track_sha256=digest(args.track),
        source_cue=str(args.cue.resolve()) if args.cue else None,
        source_cue_sha256=digest(args.cue) if args.cue else None,
        layout=dict(raw_sector_bytes=SECTOR, user_payload_offset=PAYLOAD_OFFSET,
                    logical_block_bytes=BLOCK, mode='MODE2/2352, Form 1', sector_count=d.sectors),
        volume=dict(system_identifier=pvd[8:40].decode('ascii').rstrip(),
                    volume_identifier=pvd[40:72].decode('ascii').rstrip(),
                    logical_blocks=both32(pvd,80)),
        system_cnf=system_text, boot_executable=boot_name,
        extracted_root=str(args.output.resolve()), max_extract_bytes=args.max_extract_bytes,
        directories=directories, files=sorted(files,key=lambda x:x['path']))
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(json.dumps(result, indent=2)+'\n')
    rows = ['path\textent_lba\tsize_bytes\textracted\tsha256\tstatus']
    rows += ['\t'.join([x['path'], str(x['extent']), str(x['size']),
              str(x['extracted']), x['sha256'] or '',
              x.get('status', 'verified readable Mode2 Form1 payload')])
             for x in result['files']]
    args.report.with_suffix('.tsv').write_text('\n'.join(rows)+'\n')
    print(json.dumps(dict(files=len(files), extracted=sum(x['extracted'] for x in files),
                         boot_executable=boot_name, output=str(args.output), report=str(args.report))))

if __name__ == '__main__':
    main()
