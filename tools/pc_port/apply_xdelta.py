#!/usr/bin/env python3
"""Apply an xdelta3 patch (a disc mod such as the UNDUB) to the user's own disc image.

    python tools/pc_port/apply_xdelta.py PATCH SOURCE OUT [--map]

PATCH is an xdelta3 file (VCDIFF, RFC 3284, with xdelta3's LZMA secondary compression and its Adler-32 of every
window), SOURCE the file the patch was made against (for the UNDUB: the US disc's data track, the .bin), OUT the
patched image. For the PC port: OUT = gamefiles/us/undub.iso beside the program (port/host_windows/README.md,
"Voices and movies of the UNDUB").

Nothing of the game is in this tool or in the repository: it reads the user's own files. The patch is untrusted
input: every length is checked against the file and the window it belongs to, and every window's checksum is
verified before it is written. With --map, OUT.map lists for each run of the result where its bytes came from:
S the source's offset, T the result's own offset, N new data."""
import sys, lzma, struct, zlib

args = [a for a in sys.argv[1:] if a != '--map']
want_map = '--map' in sys.argv
if len(args) != 3:
    sys.exit(__doc__)
patch_path, src_path, out_path = args
P = open(patch_path, 'rb')
SRC = open(src_path, 'rb')
SRC.seek(0, 2)
src_size = SRC.tell()


def src_read(off, n):
    if off < 0 or off + n > src_size:
        raise ValueError('source read outside the file')
    SRC.seek(off)
    return SRC.read(n)


class Buf:
    def __init__(self, b):
        self.b = b
        self.p = 0

    def byte(self):
        v = self.b[self.p]
        self.p += 1
        return v

    def varint(self):
        v = 0
        while True:
            c = self.b[self.p]
            self.p += 1
            v = (v << 7) | (c & 127)
            if not c & 128:
                return v
            if v > 1 << 40:
                raise ValueError('number too large')

    def take(self, n):
        if n < 0 or self.p + n > len(self.b):
            raise ValueError('section outside its window')
        v = self.b[self.p:self.p + n]
        self.p += n
        return v

    def left(self):
        return len(self.b) - self.p


def file_varint(f):
    v = 0
    while True:
        c = f.read(1)
        if not c:
            raise EOFError
        c = c[0]
        v = (v << 7) | (c & 127)
        if not c & 128:
            return v
        if v > 1 << 40:
            raise ValueError('number too large')


# the default code table of RFC 3284: (type, size, mode) twice; type 1 ADD, 2 RUN, 3 COPY
table = [(2, 0, 0, 0, 0, 0)]
for size in range(0, 18):
    table.append((1, size, 0, 0, 0, 0))
for mode in range(9):
    table.append((3, 0, mode, 0, 0, 0))
    for size in range(4, 19):
        table.append((3, size, mode, 0, 0, 0))
for mode in range(6):
    for add in range(1, 5):
        for copy in range(4, 7):
            table.append((1, add, 0, 3, copy, mode))
for mode in range(6, 9):
    for add in range(1, 5):
        table.append((1, add, 0, 3, 4, mode))
for mode in range(9):
    table.append((3, 4, mode, 1, 1, 0))
assert len(table) == 256

magic = P.read(4)
if magic[:3] != bytes([0xd6, 0xc3, 0xc4]):
    sys.exit('not a VCDIFF (xdelta3) file')
hdr = P.read(1)[0]
sec_id = P.read(1)[0] if hdr & 1 else 0
if hdr & 2:
    sys.exit('custom code tables are not supported')
if hdr & 4:
    n = file_varint(P)
    print('patch made for:', P.read(n).decode('latin-1'))
if sec_id not in (0, 2):
    sys.exit('secondary compressor %d is not supported (only LZMA)' % sec_id)
# xdelta3 keeps one LZMA stream for each kind of section over the whole file, flushed at every window
dec = [lzma.LZMADecompressor(format=lzma.FORMAT_XZ) for _ in range(3)] if sec_id == 2 else None

OUT = open(out_path, 'w+b')
MAP = open(out_path + '.map', 'w') if want_map else None
tpos = 0
windows = 0
stats = {'S': 0, 'T': 0, 'N': 0}
while True:
    b = P.read(1)
    if not b:
        break
    win = b[0]
    seg_len = seg_pos = 0
    if win & 3:
        seg_len = file_varint(P)
        seg_pos = file_varint(P)
    dlen = file_varint(P)
    if dlen > 1 << 31:
        raise ValueError('window too large')
    d = Buf(P.read(dlen))
    if len(d.b) != dlen:
        raise ValueError('patch ends inside a window')
    tlen = d.varint()
    if tlen > 1 << 31:
        raise ValueError('target window too large')
    ind = d.byte()
    ldata, linst, laddr = d.varint(), d.varint(), d.varint()
    adler = struct.unpack('>I', d.take(4))[0] if win & 4 else None      # xdelta3's Adler-32 of the window
    sect = [d.take(ldata), d.take(linst), d.take(laddr)]
    for i in range(3):
        if ind & (1 << i):
            s = Buf(sect[i])
            size = s.varint()
            if size > 1 << 31:
                raise ValueError('section too large')
            sect[i] = dec[i].decompress(s.b[s.p:], size) if size else b''
            if len(sect[i]) != size:
                raise ValueError('secondary section came out short')
    data, inst, addr = Buf(sect[0]), Buf(sect[1]), Buf(sect[2])
    if win & 1:
        if seg_pos + seg_len > src_size:
            raise ValueError('source segment outside the file: is SOURCE the file the patch was made for?')
        origin = 'S'
    elif win & 2:
        if seg_pos + seg_len > tpos:
            raise ValueError('target segment outside what is written')
        origin = 'T'
    else:
        origin = '-'

    def seg_read(a, k):             # the window's segment is read where a copy needs it, not as a whole
        if origin == 'S':
            return src_read(seg_pos + a, k)
        OUT.seek(seg_pos + a)
        return OUT.read(k)

    target = bytearray()
    near = [0] * 4
    same = [0] * (3 * 256)
    nearp = 0

    def note(kind, at, n):
        stats[kind] += n
        if MAP:
            MAP.write('%s %d %d %d\n' % (kind, tpos + len(target), at, n))

    while inst.left():
        op = table[inst.byte()]
        for t, size, mode in ((op[0], op[1], op[2]), (op[3], op[4], op[5])):
            if t == 0:
                continue
            if size == 0:
                size = inst.varint()
            if len(target) + size > tlen:
                raise ValueError('instruction past the window')
            if t == 1:
                note('N', 0, size)
                target += data.take(size)
            elif t == 2:
                note('N', 0, size)
                target += bytes([data.byte()]) * size
            else:
                here = seg_len + len(target)
                if mode == 0:
                    a = addr.varint()
                elif mode == 1:
                    a = here - addr.varint()
                elif mode < 6:
                    a = near[mode - 2] + addr.varint()
                else:
                    a = same[(mode - 6) * 256 + addr.byte()]
                near[nearp] = a
                nearp = (nearp + 1) % 4
                same[a % (3 * 256)] = a
                if a < 0 or a >= here:
                    raise ValueError('copy address outside')
                if a < seg_len:
                    k = min(size, seg_len - a)
                    note(origin, seg_pos + a, k)
                    target += seg_read(a, k)
                    a += k
                    size -= k
                if size:
                    ta = a - seg_len
                    note('T', tpos + ta, size)
                    if ta + size <= len(target):
                        target += target[ta:ta + size]
                    else:
                        for _ in range(size):           # an overlapping copy repeats what it writes
                            target.append(target[ta])
                            ta += 1
    if len(target) != tlen:
        raise ValueError('window came out %d of %d bytes' % (len(target), tlen))
    if adler is not None and zlib.adler32(bytes(target)) & 0xffffffff != adler:
        raise ValueError('window %d: checksum mismatch (is SOURCE the file the patch was made for?)' % windows)
    OUT.seek(tpos)
    OUT.write(target)
    tpos += tlen
    windows += 1
    if windows % 10 == 0:
        print('  %d MB written' % (tpos >> 20), flush=True)
OUT.close()
if MAP:
    MAP.close()
print('done: %d windows, %d bytes; %d from the source, %d repeated from the result, %d new' %
      (windows, tpos, stats['S'], stats['T'], stats['N']))
