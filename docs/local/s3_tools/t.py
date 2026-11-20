"""t.py UNIT(path without ext, relative to repo) SRCFILE NAME [show] [extra cc flags...]"""
from pathlib import Path
from subprocess import run
import json, sys
repo = Path('/home/dw2/wt/s3')
lane = Path('/home/dw2/dw2-cache/s3')
unit, srcf, name = sys.argv[1], sys.argv[2], sys.argv[3]
show = len(sys.argv) > 4 and sys.argv[4] == 'show'
extra = sys.argv[5:] if show else sys.argv[4:]
sym = Path(unit).name
d = (repo / unit).parent
src_path = (list(d.glob(sym + '.c')) + list(d.glob(sym + '.cpp')))[0]
meta = json.loads((repo / (unit + '.unit.json')).read_text())
import os
if os.environ.get('T_COMPILE'): meta['compile'] = json.loads(os.environ['T_COMPILE'])
# per-call work dir: NAME, or NAME.<pid> when T_UNIQ is set (parallel helpers sharing a NAME)
work = lane / sym / (name + ('.%d' % os.getpid() if os.environ.get('T_UNIQ') else ''))
work.mkdir(parents=True, exist_ok=True)
sf = work / (sym + src_path.suffix)
sf.write_text(Path(srcf).read_text() if srcf != '-' else src_path.read_text())
obj = work / 'trial.o'
cc = run(['python3', str(repo / 'tools/cc.py'), str(sf), '-o', str(obj), *meta['compile'], '-I', str(d), *extra],
         cwd=str(d), capture_output=True, text=True)
if cc.returncode:
    print(name, 'COMPILE FAIL', (cc.stdout + cc.stderr)[-1500:]); sys.exit(1)
symbol = os.environ.get('T_SYM') or meta.get('symbol', sym)
opts = ['--symbol', symbol, '--original-address', meta['functions'][0]] + meta.get('check', [])
if meta.get('bindings'):
    opts += ['--bindings', str(repo / meta['bindings'])]
r = run(['python3', str(repo / 'tools/diff.py'), str(obj), *opts, '--context', '2', '--width', '70'],
        cwd=repo, capture_output=True, text=True)
(work / 'diff.log').write_text(r.stdout + r.stderr)
line = next((l for l in r.stdout.splitlines() if l.startswith('score')), 'score 99999 ' + r.stderr[-500:])
print(name, line, flush=True)
if show:
    print(r.stdout[-20000:])
