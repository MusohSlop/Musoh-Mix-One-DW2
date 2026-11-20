import sys
sys.path.insert(0, r'F:\Claude Decomps\DW2\worktrees\s2\docs\wf')
import vm
vm.put(sys.argv[1], sys.argv[2])
print('put', sys.argv[2])
