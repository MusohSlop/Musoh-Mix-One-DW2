import sys,json,base64,gzip
sys.path.insert(0,r'F:\Claude Decomps\DW2\worktrees\s3\docs\wf'); import vm
S=r'C:/Users/grays/AppData/Local/Temp/claude/d0106eca2cdaa095/92ab98cf-fddc-473a-8b49-a830809566ca/scratchpad/wfb'
def up(path,data):
    e=base64.b64encode(gzip.compress(data.encode())).decode()
    for i in range(0,len(e),20000):
        vm.run(f"echo -n {e[i:i+20000]} {'>' if i==0 else '>>'} {path}.b64")
    vm.run(f"base64 -d {path}.b64 | gunzip > {path}")
def run(V,J=4,tag='v'):
    d='/home/dw2/dw2-cache/s3/wfbd'
    up(d+'/g.py',open(S+'/g.py').read()); up(f'{d}/{tag}.json',json.dumps(V))
    return vm.run(f'cd {d}; timeout 560 python3 g.py {tag}.json {J}',check=False).stdout
