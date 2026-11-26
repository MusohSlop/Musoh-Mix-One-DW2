import sys; sys.path.insert(0, r'F:\Claude Decomps\DW2\worktrees\s2\docs\wf'); import vm
vm.run('mkdir -p /home/dw2/dw2-cache/s2/r127')
for f in sys.argv[1:]: vm.put(f, '/home/dw2/dw2-cache/s2/r127/')
