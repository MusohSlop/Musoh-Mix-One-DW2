#!/usr/bin/env python3
"""PC port: find calls whose declaration differs from the callee's definition (build guest).

    python3 tools/pc_port/proto_audit.py --out DIR [--region us] [--jobs 12]

On the EE every integer or pointer argument travels in one 64-bit register, so a caller that declares
`f(int, int)` for a definition `f(short, u64)` still passes the right values, and many matched units do that
(their prototypes were written to reproduce the original code, not to agree with each other). On the 32-bit PC
the arguments are on the stack and a 64-bit one takes two slots: the callee then reads the wrong words.

Every code unit the PC link builds (pc_link.link_items, data units aside) is compiled to GCC LTO bytecode and the objects are merged
with `gcc -flto -r`. LTO compares each declaration with the definition of the same name and warns
(-Wlto-type-mismatch); the report lists every pair. DIR/proto_audit.json holds
{symbol: {"definition": "file:line", "declarations": ["file:line", ...], "text": [...]}}.

Fix each pair in the declaring source, inside a PC branch where the EE spelling must stay for the PS2 match.
"""
import argparse, collections, concurrent.futures as cf, json, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import pc_link  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', required=True)
    ap.add_argument('--region', default='us')
    ap.add_argument('--jobs', type=int, default=12)
    ap.add_argument('--cc', default='gcc')
    ap.add_argument('--cxx', default='g++')
    a = ap.parse_args()
    a.model = True
    a.more_flags = ['-flto', '-fno-fat-lto-objects']
    out = Path(a.out)
    objdir = out / 'lto'
    objdir.mkdir(parents=True, exist_ok=True)
    # data units hold vtables and the like, which name functions as objects: LTO rejects that, so they stay out
    items = [i for i in pc_link.link_items(a.region) if i['group'] != 'data']
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        built = list(ex.map(lambda i: pc_link.compile_unit(i, a, objdir), items))
    objs = [b['object'] for b in built if b['object']]
    print('compiled', len(objs), 'of', len(built), 'units')
    (out / 'lto.txt').write_text('\n'.join(objs) + '\n')
    r = subprocess.run(['g++', '-m32', '-flto', '-flto-partition=none', '-r', '-nostdlib', '-o', str(out / 'lto_all.o'),
                        '-Wlto-type-mismatch', '-Wno-odr', '-Wl,--allow-multiple-definition', '@' + str(out / 'lto.txt')],
                       capture_output=True, text=True, env=dict(__import__('os').environ, LC_ALL='C'))
    (out / 'lto_link.log').write_text(r.stderr)
    found = collections.OrderedDict()
    cur = None
    for line in r.stderr.splitlines():
        m = re.match(r"(.*?):(\d+):\d+: warning: type of '([^']+)' does not match original declaration", line) or \
            re.match(r"(.*?):(\d+):\d+: warning: '([^']+)' violates the C\+\+ One Definition Rule", line)
        if m:
            cur = found.setdefault(m.group(3), dict(definition=None, declarations=[], text=[]))
            cur['declarations'].append('%s:%s' % (m.group(1), m.group(2)))
            cur['text'].append(line.split(': warning: ', 1)[1])
            continue
        m = re.match(r"(.*?):(\d+):\d+: note: '([^']+)' was previously declared here", line)
        if m and m.group(3) in found:
            found[m.group(3)]['definition'] = '%s:%s' % (m.group(1), m.group(2))
            cur = None
            continue
        if cur is not None and ': note: ' in line:
            cur['text'].append(line.split(': note: ', 1)[1])
    (out / 'proto_audit.json').write_text(json.dumps(found, indent=1) + '\n')
    print('link exit', r.returncode, ';', len(found), 'mismatched symbols')
    for k, v in list(found.items())[:40]:
        print(' ', k, '| def', v['definition'], '| decl', ', '.join(v['declarations'][:2]))


if __name__ == '__main__':
    main()
