"""tbp.py UNIT DIR [show NAME]: like tb.py but uploads the variants with scp (no command-line size limit; any batch size)."""
import sys, base64, os, glob, io, tarfile
sys.path.insert(0, r'F:\Claude Decomps\DW2\worktrees\s3\docs\wf'); import vm
unit, d = sys.argv[1], sys.argv[2]
show = sys.argv[4] if len(sys.argv) > 4 and sys.argv[3] == 'show' else None
files = sorted(glob.glob(os.path.join(d, '*.c')) + glob.glob(os.path.join(d, '*.cpp')))
if show: files = [f for f in files if os.path.splitext(os.path.basename(f))[0] == show]
buf = io.BytesIO()
with tarfile.open(fileobj=buf, mode='w:gz') as t:
    for f in files: t.add(f, arcname=os.path.basename(f))
import tempfile
tf = tempfile.NamedTemporaryFile(suffix='.tgz', delete=False); tf.write(buf.getvalue()); tf.close()
rem = '/home/dw2/dw2-cache/s3/up_%d.tgz' % os.getpid(); vm.put(tf.name, rem); os.unlink(tf.name)
sh = 'show' if show else ''
import json as _j
prof = os.environ.get('T_COMPILE')
pre = ("export T_COMPILE='" + prof + "'; ") if prof else ''
if os.environ.get('T_SYM'): pre += "export T_SYM='" + os.environ['T_SYM'] + "'; "
cmd = (pre + "set -e; mkdir -p /home/dw2/dw2-cache/s3/in; D=$(mktemp -d /home/dw2/dw2-cache/s3/in/XXXXXX); cd $D; "
       f"tar xzf {rem} --warning=no-timestamp; rm -f {rem}\n"
       f"export D U={unit} SH={sh}; cd /home/dw2/wt/s3; ls $D/*.c* | xargs -P 4 -I@ sh -c 'f=@; n=$(basename $f); n=${{n%.*}}; nice python3 /home/dw2/dw2-cache/s3/t.py $U $f $n $SH > $D/$n.out 2>&1'; cat $D/*.out; cd /; rm -rf $D")
p = vm.run(cmd, check=False)
out = p.stdout
if not show:
    def k(l):
        try: return int(l.split('score ')[1].split()[0])
        except Exception: return 10**9
    out = '\n'.join(sorted(out.splitlines(), key=k))
print(out[:30000] if not show else out[-30000:]); print(p.stderr[-2000:])
