import sys, base64, os
sys.path.insert(0, r'F:\Claude Decomps\DW2\worktrees\s3\docs\wf'); import vm
unit, local, name = sys.argv[1], sys.argv[2], sys.argv[3]
rest = ' '.join(sys.argv[4:])
if local != '-':
    e = base64.b64encode(open(local, 'rb').read()).decode()
    import uuid
    remote = f'/home/dw2/dw2-cache/s3/in_{name}_{uuid.uuid4().hex[:8]}.src'
    vm.run(f'echo {e} | base64 -d > {remote}')
else:
    remote = '-'
pre = ("export T_SYM='" + os.environ['T_SYM'] + "'; ") if os.environ.get('T_SYM') else ''
if os.environ.get('T_COMPILE'): pre += "export T_COMPILE='" + os.environ['T_COMPILE'] + "'; "
p = vm.run(pre + f'cd /home/dw2/wt/s3 && python3 /home/dw2/dw2-cache/s3/t.py {unit} {remote} {name} {rest}', check=False)
print(p.stdout[-25000:], p.stderr[-2000:])
