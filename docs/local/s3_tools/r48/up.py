import sys,base64,gzip
sys.path.insert(0,r'F:\Claude Decomps\DW2\worktrees\s3\docs\wf'); import vm
def up(local,path):
    e=base64.b64encode(gzip.compress(open(local,'rb').read())).decode()
    for i in range(0,len(e),20000):
        vm.run(f"echo -n {e[i:i+20000]} {'>' if i==0 else '>>'} {path}.b64")
    vm.run(f"base64 -d {path}.b64 | gunzip > {path}")
if __name__=='__main__':
    for a in sys.argv[1:]:
        l,r=a.split('=',1); up(l,r); print('up',r)
