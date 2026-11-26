import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'wf'))
import vm
for a in sys.argv[1:]:
    src, dst = a.split('=>')
    vm.put(src, dst)
    print('put', dst)
