#!/usr/bin/env python3
"""Run pinned Debian MIPS binutils with user-local shared libraries."""
import os,pathlib,subprocess,sys
root=pathlib.Path(__file__).resolve().parent/'runtime'
if len(sys.argv)<2 or sys.argv[1] not in ('ld','objdump','objcopy','readelf','as','nm'):
 raise SystemExit('usage: run.py {ld,objdump,objcopy,readelf,as,nm} [arguments]')
env=os.environ.copy();env['LD_LIBRARY_PATH']=str(root/'usr/lib/x86_64-linux-gnu')+((':'+env['LD_LIBRARY_PATH']) if env.get('LD_LIBRARY_PATH') else '')
raise SystemExit(subprocess.call([str(root/'usr/bin'/('mipsel-linux-gnu-'+sys.argv[1])),*sys.argv[2:]],env=env))
