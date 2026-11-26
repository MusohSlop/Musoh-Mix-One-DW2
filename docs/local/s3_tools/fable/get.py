import sys, os, subprocess
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'wf'))
import vm
for a in sys.argv[1:]:
    src, dst = a.split('=>')
    r = vm.run('cat ' + src, capture=True) if 'capture' in vm.run.__code__.co_varnames else None
    if r is None:
        out = subprocess.run([sys.executable, '-B', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'wf', 'vm.py'), 'run', 'cat ' + src], capture_output=True)
        open(dst, 'wb').write(out.stdout.replace(b'\r\n', b'\n'))
    else:
        open(dst, 'w', newline='\n').write(r if isinstance(r, str) else r.stdout)
    print('got', dst)
