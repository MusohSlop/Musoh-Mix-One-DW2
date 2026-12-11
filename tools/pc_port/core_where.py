#!/usr/bin/env python3
"""Where an x86-64 program crashed, from its core file (build guest: it has no gdb).

    ulimit -c unlimited; ./dw2-us ...; python3 tools/pc_port/core_where.py core.PID ./dw2-us

Prints the faulting thread's registers, the function and line of its rip (addr2line on the program), the frame
chain from rbp (game code keeps frame pointers), and the program's return addresses found on the stack (for a
broken chain). Used for the 64-bit program (pc_link.py --m64), whose crash report runs only once the port's
constructors have run."""
import struct, sys, subprocess
core, exe = sys.argv[1], sys.argv[2]
b = open(core, 'rb').read()
phoff, = struct.unpack_from('<Q', b, 0x20)
phnum, = struct.unpack_from('<H', b, 0x38)
notes, loads = [], []
for i in range(phnum):
    t, fl, off, va, pa, fs, ms, al = struct.unpack_from('<IIQQQQQQ', b, phoff + 56 * i)
    if t == 4:
        notes.append((off, fs))
    elif t == 1:
        loads.append((va, ms, off, fs))
regs, files = None, []
for off, size in notes:
    p = off
    while p < off + size:
        nsz, dsz, typ = struct.unpack_from('<III', b, p)
        name = b[p + 12:p + 12 + nsz]
        d = p + 12 + ((nsz + 3) & ~3)
        if typ == 1 and regs is None:
            regs = struct.unpack_from('<27Q', b, d + 112)
        if typ == 0x46494c45:          # NT_FILE
            cnt, page = struct.unpack_from('<QQ', b, d)
            ents = [struct.unpack_from('<QQQ', b, d + 16 + 24 * k) for k in range(cnt)]
            names = b[d + 16 + 24 * cnt:d + dsz].split(b'\0')
            files = [(s, e, po * page, names[k].decode()) for k, (s, e, po) in enumerate(ents)]
        p = d + ((dsz + 3) & ~3)
names = ['r15', 'r14', 'r13', 'r12', 'rbp', 'rbx', 'r11', 'r10', 'r9', 'r8', 'rax', 'rcx', 'rdx', 'rsi', 'rdi',
         'orig_rax', 'rip', 'cs', 'eflags', 'rsp', 'ss']
r = dict(zip(names, regs))
print(' '.join('%s=%x' % (n, r[n]) for n in names if n not in ('cs', 'ss', 'orig_rax')))
base = min(s - po for s, e, po, n in files if n.endswith(exe.split('/')[-1]))
def mem(a):
    for va, ms, off, fs in loads:
        if va <= a < va + fs:
            return struct.unpack_from('<Q', b, off + a - va)[0]
    return None
def where(a):
    for s, e, po, n in files:
        if s <= a < e:
            if n.endswith(exe.split('/')[-1]):
                out = subprocess.run(['addr2line', '-f', '-C', '-e', exe, hex(a - base)], capture_output=True, text=True).stdout.split('\n')
                return '%s %s' % (out[0], out[1].split('/')[-1])
            return '%s+%x' % (n.split('/')[-1], a - s + po)
    return '?'
print('rip', where(r['rip']))
fp = r['rbp']
for k in range(12):
    ret = mem(fp + 8) if fp else None
    if not ret:
        break
    print('  from', hex(ret), where(ret))
    fp = mem(fp)
# return addresses on the stack (if frames are broken)
sp = r['rsp']
seen = 0
for k in range(400):
    v = mem(sp + 8 * k)
    if v and any(s <= v < e and n.endswith(exe.split('/')[-1]) for s, e, po, n in files):
        w = where(v)
        if '??' not in w:
            print('  stack', hex(v), w)
            seen += 1
            if seen > 12:
                break
