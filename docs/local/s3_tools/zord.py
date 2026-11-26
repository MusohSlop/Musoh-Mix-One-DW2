# zord.py NAME...: OMakeMsgVifgt trial (right column of diff.py) key insns 0xfc-0x15c: dli, z stores, mult, lui a1
import re, subprocess, sys
for n in sys.argv[1:]:
    r = subprocess.run(['python3', 'tools/diff.py', '/home/dw2/dw2-cache/s3/OMakeMsgVifgt/%s/trial.o' % n, '--symbol', 'OMakeMsgVifgt',
                        '--original-address', '0x276560', '--relocate', '--context', '300', '--width', '60'], cwd='/home/dw2/wt/s3', capture_output=True, text=True).stdout
    out = []
    for l in r.splitlines():
        for m in re.finditer(r'([0-9a-f]+) ([0-9a-f]{8}) (\S+) ?(\S*)', l):
            if m.start() < 60: continue
            a = int(m.group(1), 16); s = m.group(3) + ' ' + m.group(4)
            if 0xfc <= a <= 0x15c and ('0xffff' in s or s.startswith('sw a2') or s.startswith('mult') or s.startswith('lui a1')):
                out.append('%x:%s' % (a, m.group(4) if s.startswith('sw') else m.group(3)))
    print(n, ' '.join(out))
