#!/usr/bin/env python3
"""Build a compact source-only checkpoint: git bundle of every branch, plus every untracked
source/bindings/profile/doc file from main and the slot worktrees, plus progress. Objects,
listings and checker JSON (rebuildable) are excluded. Output: artifacts/compact-NNN/."""
import argparse, hashlib, json, subprocess, zipfile
from pathlib import Path
KEEP = {'.c', '.cpp', '.h', '.hpp', '.inc', '.md', '.txt', '.py', '.sh', '.patch'}
SKIP_DIRS = {'__pycache__', '.git', 'checkpoint', 'compact', 'build', 'sdk_rebuild', 'verify'}
def git(root, *a): return subprocess.check_output(['git', '-C', str(root), *a], text=True)
def wanted(p, full):
    if str(p).startswith(('slots/', 'artifacts/sdk_assisted/', 'artifacts/checkpoint')): return False  # 074 export copy / Drive-held archives
    if p.suffix == '.txt' and full.stat().st_size > 50_000: return False  # large diagnostic dumps
    if any(part in SKIP_DIRS or part.startswith(('checkpoint-', 'compact-')) for part in p.parts): return False
    if p.suffix in KEEP: return True
    if p.suffix == '.json': return ('bindings' in str(p) or 'profile' in p.name or 'address' in p.name or 'manifest' in p.name) and full.stat().st_size < 2_000_000
    return False
def main():
    ap = argparse.ArgumentParser(); ap.add_argument('number'); ap.add_argument('--part-size', type=int, default=3_000_000)
    a = ap.parse_args(); root = Path(__file__).resolve().parents[1]
    trees = []
    for block in git(root, 'worktree', 'list', '--porcelain').strip().split('\n\n'):
        fields = dict(line.split(' ', 1) for line in block.splitlines() if ' ' in line)
        base = Path(fields['worktree'])
        if base.resolve() != root.resolve():
            trees.append((base, fields['HEAD'], fields.get('branch')))
    names = [base.name for base, _, _ in trees]
    if len(names) != len(set(names)):
        raise SystemExit('worktree names must be unique for checkpoint restoration')
    out = root / 'artifacts' / ('compact-' + a.number); out.mkdir(parents=True, exist_ok=False)
    bundle = out / 'all-branches.bundle'; subprocess.run(['git', '-C', str(root), 'bundle', 'create', str(bundle), '--all'], check=True, capture_output=True)
    name = 'dw2-japan-compact-%s.zip' % a.number; archive = out / name; count = 0
    with zipfile.ZipFile(archive, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        z.write(bundle, 'all-branches.bundle')
        for base, prefix in [(root, 'main')] + [(w, 'worktrees/' + w.name) for w, _, _ in trees]:
            for line in git(base, 'ls-files', '--others', '--exclude-standard', '-z').split('\0') + git(base, 'ls-files', '--others', '--ignored', '--exclude-standard', '-z').split('\0'):
                if not line: continue
                p = base / line
                if p.is_file() and not p.is_symlink() and wanted(Path(line), p):
                    arc = prefix + '/' + line
                    if arc not in z.NameToInfo: z.write(p, arc); count += 1
        z.write(root / 'status/progress.json', 'main/progress.json')
        z.writestr('WORKTREES.json', json.dumps([
            dict(name=w.name, commit=head, branch=branch) for w, head, branch in trees
        ], indent=2) + '\n')
        z.writestr('RESTORE.txt', 'Restore: unpack the full toolchain/reference archives as in README.md, then\n'
                   '  git clone all-branches.bundle dw2-decomp && cd dw2-decomp && git fetch ../all-branches.bundle "refs/heads/*:refs/heads/*"\n'
                   '  recreate each WORKTREES.json entry: git worktree add --detach ../dw2-worktrees/NAME COMMIT\n'
                   '  copy worktrees/<slot>/... and main/... from this zip over them (untracked sources, bindings, docs).\n'
                   'Objects and checker outputs are not included; rebuild with tools/verify_all.py.\n'
                   'Not included (already in Drive): slots/ export of checkpoint 074, artifacts/sdk_assisted (dw2-sdk-assisted-008.zip).\n')
    data = archive.read_bytes(); digest = hashlib.sha256(data).hexdigest()
    parts = []
    for i in range(0, len(data), a.part_size):
        pn = out / ('%s.part%02d' % (name, i // a.part_size)); pn.write_bytes(data[i:i + a.part_size])
        parts.append((pn.name, hashlib.sha256(data[i:i + a.part_size]).hexdigest(), len(data[i:i + a.part_size])))
    (out / (name + '.sha256')).write_text('%s  %s\n' % (digest, name))
    manifest = ['# %s (%d bytes, %d untracked files + bundle)' % (name, len(data), count), '%s  %s' % (digest, name)]
    if len(parts) > 1:
        manifest += ['# Reassemble: cat %s.part?? > %s && sha256sum -c %s.sha256' % (name, name, name)] + ['%s  %s  %d' % (h, n, s) for n, h, s in parts]
    (out / ('dw2-japan-compact-%s.MANIFEST.txt' % a.number)).write_text('\n'.join(manifest) + '\n')
    print(json.dumps({'archive': str(archive), 'bytes': len(data), 'files': count, 'sha256': digest, 'parts': [p[0] for p in parts]}))
if __name__ == '__main__': main()
