"""migrate.py: copy a legacy unit (config/units.json, src/legacy/) to a src/ wave unit so it can take region guards.

  python -B docs/wf/migrate.py ADDR|SYMBOL [--dry]

Writes src/<group>/<tu>/<symbol>.c (or .cpp) with the legacy source unchanged, <symbol>.unit.json with the legacy
compile and check arguments and every function of the legacy unit, and a copy of its bindings file. The legacy unit
stays as it is; verify_all takes the best result per function, so Japan is unchanged as long as the copy is MATCH
(rtry.py checks it; the gate allows the already-exact functions as a region migration). Then add the
`#include "region.h"` guards for the region's code and test with docs/wf/rtry.py.
"""
import argparse
import json
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('what')
    ap.add_argument('--dry', action='store_true')
    a = ap.parse_args()
    doc = json.loads((C.ROOT / 'config/units.json').read_text(encoding='utf-8'))
    trees = C.ROOT / doc['worktrees']
    want = a.what.lower()
    hits = [u for u in doc['units'] for f in u['functions']
            if f['symbol'] == a.what or (want.startswith('0x') and C.norm(f['address']) == C.norm(want))]
    if not hits:
        raise SystemExit(f'{a.what}: no legacy unit claims it')
    u = hits[0]
    for side in sorted((C.ROOT / 'src').rglob('*.unit.json')):
        try:
            if json.loads(side.read_text(encoding='utf-8')).get('migrated_from') == 'legacy:' + u['id']:
                raise SystemExit(f"legacy:{u['id']} is already migrated: {side.relative_to(C.ROOT).as_posix()} "
                                 f"(edit that copy; it holds {len(u['functions'])} functions)")
        except ValueError:
            continue
    f0 = next(f for f in u['functions'] if f['symbol'] == a.what or (want.startswith('0x') and C.norm(f['address']) == C.norm(want)))
    tu = {}
    for t in json.loads((C.ROOT / 'config/tu_map.json').read_text())['units']:
        for f in t['functions']:
            tu[C.norm(f['address'])] = (t['tu'], t['group'])
    tname, group = tu.get(C.norm(f0['address']), (None, None))
    if not tname:
        raise SystemExit(f'{a.what}: not in config/tu_map.json')
    src = trees / ('slot-' + u['slot']) / u['source']
    ext = '.cpp' if u.get('language') == 'c++' else '.c'
    gdir = {'game_c': 'game_c', 'game_cpp': 'game_cpp', 'library': 'library'}.get(group, group)
    d = C.ROOT / 'src' / gdir / Path(tname).stem
    stem = f0['symbol'].replace(':', '_')
    n = 1
    while (d / (stem + ext)).exists() or (d / (stem + '.unit.json')).exists():
        n += 1
        stem = f"{f0['symbol']}_{n}"
    side = dict(compile=list(u['compile_args']), check=list(u.get('check_args') or (['--relocate'] if u['check'].get('relocate') else [])),
                functions=[C.norm(f['address']) for f in u['functions']], tier='exact', state='exact',
                migrated_from='legacy:' + u['id'])
    b = u['check'].get('bindings')
    if b:
        side['bindings'] = (Path('src') / gdir / Path(tname).stem / (stem + '.bindings.json')).as_posix()
    print(f"legacy:{u['id']} -> {(d / (stem + ext)).relative_to(C.ROOT).as_posix()} ({len(u['functions'])} functions"
          f"{', bindings' if b else ''})")
    if a.dry:
        return 0
    d.mkdir(parents=True, exist_ok=True)
    (d / (stem + ext)).write_bytes(src.read_bytes())
    if b:
        shutil.copyfile(trees / ('slot-' + b['slot']) / b['path'], C.ROOT / side['bindings'])
    (d / (stem + '.unit.json')).write_bytes((json.dumps(side, indent=1) + '\n').encode())
    return 0


if __name__ == '__main__':
    sys.exit(main())
