import subprocess, sys
sys.path.insert(0, r'F:\Claude Decomps\DW2\worktrees\s2\docs\wf')
import vm
remote, local = sys.argv[1], sys.argv[2]
p = subprocess.run([vm.SCP, *vm.SSH_OPTS, '-P', vm.PORT, f'dw2@127.0.0.1:{remote}', local], capture_output=True, text=True, cwd=vm.RUNTIME)
if p.returncode:
    raise SystemExit(p.stderr)
print('got', local)
