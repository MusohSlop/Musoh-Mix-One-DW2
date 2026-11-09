#!/usr/bin/env python3
"""Run preserved EE GCC cc1 and assembler under user-local qemu; no source rewriting."""
import argparse, pathlib, subprocess, os
p=argparse.ArgumentParser();p.add_argument('source');p.add_argument('-o',required=True);p.add_argument('--opt',default='-O2');p.add_argument('--flag',action='append',default=[]);p.add_argument('--keep-asm',action='store_true');a=p.parse_args()
r=pathlib.Path(os.environ.get('DW2_EE_TOOLCHAIN', pathlib.Path(__file__).resolve().parent)).resolve()
run=[str(r/'qemu-i386'),str(r/'runtime/usr/lib32/ld-linux.so.2'),'--library-path',str(r/'runtime/usr/lib32')]
source=pathlib.Path(a.source).resolve();out=pathlib.Path(a.o).resolve();out.parent.mkdir(parents=True,exist_ok=True)
asm=out.with_suffix('.s')
subprocess.run(run+[str(r/'lib/gcc-lib/ee/2.9-ee-991111/cc1'),'-quiet',a.opt,'-G','0',*a.flag,str(source),'-o',str(asm)],check=True)
subprocess.run(run+[str(r/'ee/bin/as'),'-G','0','-o',str(out),str(asm)],check=True)
if not a.keep_asm:asm.unlink()
