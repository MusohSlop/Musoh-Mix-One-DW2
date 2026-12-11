#!/usr/bin/env python3
"""Prove cross-function MIPS HI/LO pairing against GNU ld; synthetic inputs only."""
from pathlib import Path
import json
import struct
import subprocess
import sys
import tempfile
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from check import Elf
from mips_reloc import relocate_function,RelocationError
ASM='''.set noreorder
.text
.globl high_only
.ent high_only
high_only:
 lui $2,%hi(global)
 jr $31
 nop
.end high_only
.globl low_only
.ent low_only
low_only:
 addiu $2,$2,%lo(global)
 jr $31
 nop
.end low_only
'''
LINK='SECTIONS { . = 0x200000; .text : { *(.text) } global = 0x3bc100; }\n'
passed=[]
with tempfile.TemporaryDirectory(prefix='dw2-cross-hi-') as folder:
 p=Path(folder);(p/'test.s').write_text(ASM);(p/'test.ld').write_text(LINK)
 tool=['python',str(ROOT/'tools/mips-binutils/run.py')]
 subprocess.run(tool+['as','-march=r5900','-mabi=eabi','-G0',str(p/'test.s'),'-o',str(p/'test.o')],check=True)
 subprocess.run(tool+['ld','-T',str(p/'test.ld'),str(p/'test.o'),'-o',str(p/'test.elf')],check=True)
 ref=Elf(p/'test.elf');obj=Elf(p/'test.o')
 for name in ['high_only','low_only']:
  target,candidate=ref.symbol(name),obj.symbol(name)
  actual,details=relocate_function(ref,obj,target,candidate,name)
  assert actual==target['data'] and len(actual)==candidate['size']
  passed.append(name+' equals genuine linker output')
 high=obj.symbol('high_only'); rel=next(s for s in obj.sections if s[1]==9 and s[7]==high['section'])
 entries=list(struct.iter_unpack('<II',obj.section_bytes(obj.sections.index(rel))))
 lowrow=next(i for i,(_,info) in enumerate(entries) if info&255==6)
 highrow=next(i for i,(_,info) in enumerate(entries) if info&255==5)
 def reject(label,modify):
  raw=bytearray(obj.data);modify(raw);(p/'bad.o').write_bytes(raw);bad=Elf(p/'bad.o')
  try:relocate_function(ref,bad,ref.symbol('high_only'),bad.symbol('high_only'),'high_only')
  except RelocationError:passed.append(label+' rejected')
  else:raise AssertionError(label+' unexpectedly accepted')
 reject('true orphan',lambda b:struct.pack_into('<I',b,rel[4]+lowrow*8+4,0))
 reject('unaligned LO context',lambda b:struct.pack_into('<I',b,rel[4]+lowrow*8,entries[lowrow][0]+1))
 reject('out of bounds LO context',lambda b:struct.pack_into('<I',b,rel[4]+lowrow*8,obj.sections[high['section']][5]+4))
 def reverse(b):
  a=bytes(b[rel[4]+highrow*8:rel[4]+highrow*8+8]);z=bytes(b[rel[4]+lowrow*8:rel[4]+lowrow*8+8])
  b[rel[4]+highrow*8:rel[4]+highrow*8+8]=z;b[rel[4]+lowrow*8:rel[4]+lowrow*8+8]=a
 reject('LO preceding HI in table order',reverse)
 # Context comes from the candidate object, never from reference instructions.
 raw=bytearray(obj.data);wordpos=obj.sections[high['section']][4]+entries[lowrow][0]
 old=struct.unpack_from('<I',raw,wordpos)[0];struct.pack_into('<I',raw,wordpos,(old&0xffff0000)|0x8000)
 (p/'different.o').write_bytes(raw);different=Elf(p/'different.o')
 actual,_=relocate_function(ref,different,ref.symbol('high_only'),different.symbol('high_only'),'high_only')
 assert actual!=ref.symbol('high_only')['data'];passed.append('changed candidate LO context produces mismatch')
print(json.dumps({'passed':len(passed),'tests':passed}))
