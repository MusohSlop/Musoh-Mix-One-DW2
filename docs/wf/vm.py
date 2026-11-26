"""vm.py: run commands in the DW2 build VM and keep one VM checkout per session.

  python docs/wf/vm.py run 'CMD'            run a bash command in the guest
  python docs/wf/vm.py sync [--session S]   push this checkout's HEAD to the guest checkout ~/wt/<session>
  python docs/wf/vm.py setup [--session S]  create ~/wt/<session> (a git worktree of the proof checkout,
                                             runtime directories symlinked from it)

The guest is reached over SSH at 127.0.0.1:22647 with the key in local-runtime/. Commits travel as a git
bundle of everything since the anchor commit the guest already has (ANCHOR below).
"""
import argparse
import base64
import os
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402

RUNTIME = C.main_root().parent / 'local-runtime'      # F:\Claude Decomps\DW2\local-runtime
KEY = RUNTIME / 'dw2-vm-ssh'
HOSTS = RUNTIME / 'known_hosts'
PORT = '22647'
GUEST_REPO = '/home/dw2/dw2-cache/full158/checkout'  # proof checkout with the restored runtime
ANCHOR = '4337ab23614f46d38835a686e1228ec18db8fbd5'  # commit the guest repo is known to have
RUNTIME_LINKS = [
    'artifacts', 'inputs', 'tools/ee-gcc/ee', 'tools/ee-gcc/lib', 'tools/ee-gcc/qemu-i386',
    'tools/ee-gcc/runtime', 'tools/mips-binutils/runtime',
]
_WIN_SSH = Path(os.environ.get('SystemRoot', r'C:\Windows')) / 'System32' / 'OpenSSH'
SSH = str(_WIN_SSH / 'ssh.exe') if (_WIN_SSH / 'ssh.exe').exists() else 'ssh'
SCP = str(_WIN_SSH / 'scp.exe') if (_WIN_SSH / 'scp.exe').exists() else 'scp'
SSH_OPTS = ['-F', 'NUL' if SSH.endswith('.exe') else '/dev/null', '-i', KEY.name, '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10',
            '-o', f'UserKnownHostsFile={HOSTS.name}', '-o', 'StrictHostKeyChecking=yes']


def run(cmd, check=True, capture=True, timeout=None):
    enc = base64.b64encode(cmd.encode()).decode()
    p = subprocess.run([SSH, *SSH_OPTS, '-p', PORT, 'dw2@127.0.0.1', f'printf %s {enc} | base64 -d | bash'],
                       capture_output=capture, text=True, timeout=timeout, cwd=RUNTIME)
    if check and p.returncode:
        raise SystemExit(f'guest command failed ({p.returncode}): {cmd}\n{p.stdout}\n{p.stderr}')
    return p


def put(local, remote, timeout=None):
    p = subprocess.run([SCP, *SSH_OPTS, '-P', PORT, str(local), f'dw2@127.0.0.1:{remote}'],
                       capture_output=True, text=True, cwd=RUNTIME, timeout=timeout)
    if p.returncode:
        raise SystemExit(f'scp failed: {p.stderr}')


def wt(session):
    return f'/home/dw2/wt/{session}'


def setup(session):
    links = ' '.join(RUNTIME_LINKS)
    cmd = f'''set -e
W={wt(session)}; R={GUEST_REPO}
if [ ! -d "$W" ]; then mkdir -p /home/dw2/wt; git -C "$R" worktree add --detach "$W" {ANCHOR} >/dev/null; fi
cd "$W"
X="$(git rev-parse --git-common-dir)/info/exclude"; mkdir -p "$(dirname "$X")"; touch "$X"
for p in {links} 'tools/ee-gcc-variants/ee-gcc*'; do grep -qxF "/$p" "$X" || echo "/$p" >> "$X"; done
for p in {links}; do
  if [ ! -e "$p" ]; then mkdir -p "$(dirname "$p")"; ln -s "$R/$p" "$p"; fi
done
for d in "$R"/tools/ee-gcc-variants/*/; do n=$(basename "$d"); [ -e tools/ee-gcc-variants/$n ] || ln -s "$d" tools/ee-gcc-variants/$n; done
echo "ready $W"'''
    print(run(cmd).stdout.strip())


def sync(session, rev='HEAD'):
    """Bundle rev (minus the anchor) into the guest and check it out in ~/wt/<session>."""
    head = C.git('rev-parse', rev)
    if head != ANCHOR:
        tmpref = f'refs/wf-sync/{session}'
        with tempfile.TemporaryDirectory() as d:
            b = Path(d) / f'{session}.bundle'
            C.git('update-ref', tmpref, head)        # a bundle carries refs, so name the commit
            try:
                p = subprocess.run(['git', '-C', str(C.ROOT), 'bundle', 'create', str(b), tmpref,
                                    f'^{ANCHOR}'], capture_output=True, text=True)
                if p.returncode:
                    raise SystemExit(f'git bundle failed: {p.stderr}')
            finally:
                C.git('update-ref', '-d', tmpref)
            run('mkdir -p /home/dw2/archives/wf')
            put(b, f'/home/dw2/archives/wf/{session}.bundle')
        run(f'git -C {GUEST_REPO} fetch -q /home/dw2/archives/wf/{session}.bundle +{tmpref}:refs/wf/{session}')
    setup(session)
    run(f'cd {wt(session)} && git checkout -q --detach {head} && git status --short | head -3')
    return head


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=['run', 'sync', 'setup'])
    ap.add_argument('arg', nargs='?')
    ap.add_argument('--session')
    a = ap.parse_args()
    if a.cmd == 'run':
        p = run(a.arg or 'true', check=False, capture=False)
        return p.returncode
    sess = C.session_info(a.session)[0]
    if a.cmd == 'setup':
        setup(sess)
    else:
        print(f'{sess}: guest {wt(sess)} at {sync(sess, a.arg or "HEAD")[:12]}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
