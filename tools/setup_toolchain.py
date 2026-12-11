#!/usr/bin/env python3
"""Restore the pinned EE compiler runtime from public artifacts; run without root."""
import argparse,hashlib,json,pathlib,shutil,subprocess,tarfile,tempfile,urllib.request
p=argparse.ArgumentParser();p.add_argument('--destination',default=str(pathlib.Path(__file__).parent/'ee-gcc'));a=p.parse_args()
r=pathlib.Path(a.destination).resolve();r.mkdir(parents=True,exist_ok=True)
manifest=json.loads((pathlib.Path(__file__).parent/'ee-gcc/PROVENANCE.json').read_text())
with tempfile.TemporaryDirectory(prefix='dw2-toolchain-') as tmp:
 tmp=pathlib.Path(tmp)
 for artifact in manifest['artifacts']:
  path=tmp/artifact['name']
  urllib.request.urlretrieve(artifact['url'],path)
  with path.open('rb') as f:digest=hashlib.file_digest(f,'sha256').hexdigest()
  if digest!=artifact['sha256']:raise RuntimeError('SHA256 mismatch: '+path.name)
  if path.name.startswith('ee-gcc'):
   with tarfile.open(path) as tar:tar.extractall(r,filter='data')
   shutil.copy2(path,r/path.name)
  elif path.name.startswith('libc'):
   subprocess.run(['dpkg-deb','-x',str(path),str(r/'runtime')],check=True)
   shutil.copy2(path,r/path.name)
  else:
   unpack=tmp/'qemu'
   subprocess.run(['dpkg-deb','-x',str(path),str(unpack)],check=True)
   shutil.copy2(unpack/'usr/bin/qemu-i386',r/'qemu-i386')
   (r/'licenses').mkdir(exist_ok=True)
   shutil.copy2(unpack/'usr/share/doc/qemu-user/copyright',r/'licenses/qemu-copyright')
print('Toolchain restored at',r)
