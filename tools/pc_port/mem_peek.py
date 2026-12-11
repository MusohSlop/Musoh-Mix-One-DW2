#!/usr/bin/env python3
"""mem_peek.py: read game variables out of a running Linux build at given lockstep ticks (read-only; for checking
what a structure's field holds while the game runs: docs/pc_port/native/layouts/).

    python3 tools/pc_port/mem_peek.py --exe $OUT/lin/dw2-us --digest RUN/digest.txt --ticks 5000,6000 \
        SPEC [SPEC...]

Run it beside a game started with DW2_DIGEST=RUN/digest.txt (tools/pc_port/census_run.sh or tick_ab.sh). When the
digest has reached a tick, the game is stopped (SIGSTOP), every SPEC is read from /proc/PID/mem, and the game goes
on (SIGCONT). A SPEC is SYMBOL[+HEX][@HEX][:N]: the symbol's address from `nm` of the program, plus an offset;
`@HEX` first follows the 32-bit pointer stored there (its low 25 bits: the game's addresses) and adds HEX; N words
(default 4) are printed as 32-bit hex. The game's scratchpad word 0x70003ffc (the frame being built) is printed too.
Nothing is written to the game's memory."""
import argparse, os, re, signal, struct, subprocess, sys, time


def symbols(exe):
    out = {}
    for line in subprocess.run(['nm', exe], capture_output=True, text=True).stdout.splitlines():
        w = line.split()
        if len(w) == 3:
            out.setdefault(w[2], int(w[0], 16))
    return out


def find_pid(exe):
    name = os.path.basename(exe)
    for d in os.listdir('/proc'):
        if d.isdigit():
            try:
                if os.path.basename(os.readlink('/proc/%s/exe' % d)) == name:
                    return int(d)
            except OSError:
                pass
    return None


def read(mem, addr, n):
    mem.seek(addr)
    return mem.read(n)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--exe', required=True)
    ap.add_argument('--digest', required=True)
    ap.add_argument('--ticks', required=True)
    ap.add_argument('--wait', type=float, default=600)
    ap.add_argument('spec', nargs='+')
    a = ap.parse_args()
    syms = symbols(a.exe)
    ticks = [int(t) for t in a.ticks.split(',')]
    end = time.time() + a.wait
    pid = None
    while pid is None and time.time() < end:
        pid = find_pid(a.exe)
        time.sleep(0.2)
    if pid is None:
        sys.exit('no %s running' % a.exe)
    for t in ticks:
        while time.time() < end:
            try:
                with open(a.digest) as f:
                    if sum(1 for _ in f) >= t:
                        break
            except OSError:
                pass
            time.sleep(0.05)
        else:
            sys.exit('tick %d not reached' % t)
        os.kill(pid, signal.SIGSTOP)
        time.sleep(0.05)
        try:
            with open('/proc/%d/mem' % pid, 'rb') as mem:
                frame = struct.unpack('<I', read(mem, 0x70003ffc, 4))[0]
                print('tick %d (frame being built: %d)' % (t, frame))
                for s in a.spec:
                    m = re.match(r'([^+@:]+)(?:\+([0-9a-fA-F]+))?(?:@([0-9a-fA-F]+))?(?::(\d+))?$', s)
                    name, off, deref, n = m.group(1), int(m.group(2) or '0', 16), m.group(3), int(m.group(4) or 4)
                    if name not in syms:
                        print('  %s: no such symbol' % s)
                        continue
                    addr = syms[name] + off
                    if deref is not None:
                        addr = (struct.unpack('<I', read(mem, addr, 4))[0] & 0x1ffffff) + int(deref, 16)
                    words = struct.unpack('<%dI' % n, read(mem, addr, 4 * n))
                    print('  %-28s %08x: %s' % (s, addr, ' '.join('%08x' % w for w in words)))
        finally:
            os.kill(pid, signal.SIGCONT)
        sys.stdout.flush()


if __name__ == '__main__':
    main()
